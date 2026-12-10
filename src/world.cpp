#include "world.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr float PI = 3.14159265358979f;
// Probabilidad de sujetar a la presa tras el contacto: σ(8) ≈ 0.99966. Casi 1; se conserva tal cual
// (con su número aleatorio) para que las corridas publicadas se reproduzcan bit a bit.
const double P_HOLD = 1.0 / (1.0 + std::exp(-8.0));

inline float wrap_angle(float a) {
    while (a > PI) a -= 2 * PI;
    while (a < -PI) a += 2 * PI;
    return a;
}
inline float wrap_pos(float v, float L) {
    v = std::fmod(v, L);
    return v < 0 ? v + L : v;
}
}  // namespace

float World::place(float v) const {
    if (!walls) return wrap_pos(v, L);
    return std::clamp(v, 0.f, std::nextafter(L, 0.f));  // pegada a la pared, como applyBoundary de Olson
}

World::World(const Params& p) : P(p), rng((uint64_t)p.seed) {
    L = (float)P.world;
    walls = P.walls != 0;
    rays = P.controller == "rays";
    if ((P.pred_controller.empty() ? P.controller : P.pred_controller) == "rays")
        throw std::runtime_error("el controlador rays es solo para la presa: fija pred_controller");
    ctrl[PREY] = make_controller(P.controller, P);
    ctrl[PRED] = make_controller(P.pred_controller.empty() ? P.controller : P.pred_controller, P);

    // cuadrícula de agentes: celda >= alcance de visión típico
    an = std::max(3, (int)(L / 50.f));
    acell = L / an;

    for (int k = 0; k < 2; k++) {
        tmpl[k] = template_genome(k);
        ctrl[k]->init_brain(tmpl[k], k, rng);
    }
    for (int k = 0; k < 2; k++)
        for (int i = 0; i < (k == PREY ? P.init_prey : P.init_pred); i++) {
            float x = (float)(rng.uni() * L);
            float y = (float)(rng.uni() * L);
            if (k == PREY && P.spawn_frac < 1) {
                // cuadrado central de lado spawn_frac·L (mismos números aleatorios, otra escala)
                float s = (float)P.spawn_frac;
                x = L * 0.5f + (x - L * 0.5f) * s;
                y = L * 0.5f + (y - L * 0.5f) * s;
            } else if (k == PRED && P.pred_spawn_out) {
                // cuadrado de lado 0,1·L centrado en la esquina (0, 0): lo más lejos posible del centro en el toro
                x = (x - L * 0.5f) * 0.1f;
                y = (y - L * 0.5f) * 0.1f;
            }
            spawn(k, tmpl[k], x, y);
        }
    // un número aleatorio por agente que no se usa: conserva la secuencia de las corridas publicadas
    for (size_t i = 0; i < agents.size(); i++) rng.uni();
    // prueba de invasión: las primeras presas en nacer son mutantes (sin usar números aleatorios)
    if (P.inv_frac > 0) {
        int nm = (int)std::lround(P.inv_frac * P.init_prey), k = 0;
        for (auto& a : agents) if (a.kind == PREY && k < nm) { a.mutant = true; k++; }
    }
}

void World::set_genomes(const Genome& prey, const Genome& pred) {
    for (auto& a : agents) {
        a.g = a.kind == PREY ? prey : pred;
        ctrl[a.kind]->reset(a);
    }
}

int World::count(int kind) const {
    int n = 0;
    for (auto& a : agents) n += (a.alive && a.kind == kind);
    return n;
}

void World::spawn(int kind, const Genome& g, float x, float y) {
    Agent a;
    a.id = next_id++;
    a.kind = kind;
    a.x = place(x);
    a.y = place(y);
    a.h = (float)rng.uni(-PI, PI);
    a.hx = std::cos(a.h);
    a.hy = std::sin(a.h);
    a.g = g;
    ctrl[kind]->reset(a);
    agents.push_back(std::move(a));
}

void World::build_grid() {
    int nc = an * an;
    cell_start.assign(nc + 1, 0);
    agent_cell.resize(agents.size());
    for (size_t i = 0; i < agents.size(); i++) {
        int cx = std::min(an - 1, (int)(agents[i].x / acell));
        int cy = std::min(an - 1, (int)(agents[i].y / acell));
        agent_cell[i] = cy * an + cx;
        cell_start[agent_cell[i] + 1]++;
    }
    for (int c = 0; c < nc; c++) cell_start[c + 1] += cell_start[c];
    cell_items.resize(agents.size());
    std::vector<int> fill(cell_start.begin(), cell_start.end() - 1);
    for (size_t i = 0; i < agents.size(); i++) cell_items[fill[agent_cell[i]]++] = (int)i;
}

void World::perceive(int i, Perception& p) {
    Agent& a = agents[i];
    const auto& b = a.g.b;
    // presa "rays": por sector, el objeto más cercano (oclusión) o el más cercano de cada tipo (transparente)
    const bool ray = rays && a.kind == PREY;
    const float half = ray && P.ray_fov > 0 ? std::min(PI, (float)(P.ray_fov * PI / 360)) : b[G_VANGLE];
    const bool full = ray && P.ray_fov >= 360;  // panorámico: los sectores dan la vuelta
    float R = b[G_VRANGE], R2 = R * R, cos_half = std::cos(half);
    float touch = (float)(P.prey_radius + P.pred_radius) + 1.f;  // contacto: se siente aunque no se vea
    float sepd = b[G_SEPDIST];
    int span = std::min((an - 1) / 2, (int)std::ceil(R / acell));
    const bool lock = P.pred_lock && a.kind == PRED;
    float lk_d = 0, lk_x = 0, lk_y = 0;
    int lk_j = -1;
    const int RN = std::clamp(P.ray_n, 1, Perception::RAYMAX);
    const float ray_w = 2 * half / RN, far = 1e9f;
    const float pred_R = P.ray_pred_range > 0 ? (float)P.ray_pred_range : R;
    float near_d[Perception::RAYMAX];
    int near_k[Perception::RAYMAX], near_j[Perception::RAYMAX], kin_j[Perception::RAYMAX];
    if (ray)
        for (int s = 0; s < RN; s++) { near_d[s] = far; near_k[s] = -1; near_j[s] = kin_j[s] = -1; p.ray_kin[s] = far; p.ray_pred[s] = far; }
    int cx0 = agent_cell[i] % an, cy0 = agent_cell[i] / an;
    for (int dy = -span; dy <= span; dy++) {
        int cy = (cy0 + dy + an) % an;
        for (int dx = -span; dx <= span; dx++) {
            int cx = (cx0 + dx + an) % an, c = cy * an + cx;
            for (int k = cell_start[c]; k < cell_start[c + 1]; k++) {
                int j = cell_items[k];
                if (j == i) continue;
                const Agent& o = agents[j];
                float ex = delta(a.x, o.x), ey = delta(a.y, o.y), d2 = ex * ex + ey * ey;
                if (d2 > R2) continue;
                float d = std::sqrt(d2);
                bool vis = d < 1e-6f || (ex * a.hx + ey * a.hy) >= cos_half * d;
                if (ray && o.kind != a.kind && d < p.pred_true_d) p.pred_true_d = d;
                if (!vis && d > touch) continue;
                int sector = -1;
                if (vis && d > 1e-6f) {
                    float ang = std::atan2(ey * a.hx - ex * a.hy, ex * a.hx + ey * a.hy);  // relativo al rumbo
                    sector = std::clamp((int)((ang + half) / (2 * half) * 12), 0, 11);
                    if (ray && (o.kind == a.kind || d <= pred_R)) {
                        // sectores que cubre el cuerpo del otro (círculo de radio r visto a distancia d)
                        float r = (float)(o.kind == PREY ? (P.ray_body > 0 ? P.ray_body : P.prey_radius) : P.pred_radius);
                        float hw = d > r ? std::asin(r / d) : PI / 2;
                        int s0 = (int)std::floor((ang - hw + half) / ray_w);
                        int s1 = (int)std::floor((ang + hw + half) / ray_w);
                        if (full) s1 = std::min(s1, s0 + RN - 1);
                        else { s0 = std::max(0, s0); s1 = std::min(RN - 1, s1); }
                        for (int ss = s0; ss <= s1; ss++) {
                            const int s = full ? ((ss % RN) + RN) % RN : ss;
                            if (d < near_d[s]) { near_d[s] = d; near_k[s] = o.kind; near_j[s] = j; }
                            float& slot = o.kind == a.kind ? p.ray_kin[s] : p.ray_pred[s];
                            if (o.kind == a.kind && d < slot) kin_j[s] = j;
                            slot = std::min(slot, d);
                        }
                    }
                }
                if (o.kind == a.kind) {
                    if (sector >= 0) p.retina_kin |= 1u << sector;
                    p.n_kin++;
                    p.kin_cx += ex; p.kin_cy += ey;
                    p.kin_hx += o.hx; p.kin_hy += o.hy;
                    if (d < p.near_kin_d) { p.near_kin_d = d; p.near_kin_x = ex; p.near_kin_y = ey; }
                    if (d < sepd && d > 1e-6f) {
                        float w = 1.f - d / sepd;
                        p.sep_x -= ex / d * w;
                        p.sep_y -= ey / d * w;
                    }
                } else {
                    p.n_enemy++;
                    if (sector >= 0) p.retina |= 1u << sector;
                    if (d < p.enemy_d) { p.enemy_d = d; p.enemy_x = ex; p.enemy_y = ey; p.enemy_idx = j; }
                    if (lock && o.id == a.target_id && vis && !((P.pred_occlusion & 2) && occluded_from(a, o))) { lk_d = d; lk_x = ex; lk_y = ey; lk_j = j; }
                }
            }
        }
    }
    if (lock) {
        // fijación de blanco: sigue a la misma presa mientras la vea; si la pierde, toma la más cercana
        if (lk_j >= 0) { p.enemy_d = lk_d; p.enemy_x = lk_x; p.enemy_y = lk_y; p.enemy_idx = lk_j; }
        a.target_id = p.enemy_idx >= 0 ? agents[p.enemy_idx].id : -1;
    }
    if (p.n_kin > 0) { p.kin_cx /= p.n_kin; p.kin_cy /= p.n_kin; }
    if (ray) {
        if (P.ray_occlusion) {
            // los cuerpos tapan: cada sector solo informa del objeto más cercano que lo ocupa
            for (int s = 0; s < RN; s++) {
                p.ray_kin[s] = near_k[s] == a.kind ? near_d[s] : far;
                p.ray_pred[s] = near_k[s] >= 0 && near_k[s] != a.kind ? near_d[s] : far;
            }
        }
        // rumbo relativo del congénere que se ve en cada sector (el más cercano; con oclusión, solo si no lo tapa nada)
        for (int s = 0; s < RN; s++) {
            const int j = P.ray_occlusion ? (near_k[s] == a.kind ? near_j[s] : -1) : kin_j[s];
            if (j >= 0) {
                const Agent& o = agents[j];
                p.ray_kin_hc[s] = o.hx * a.hx + o.hy * a.hy;
                p.ray_kin_hs[s] = a.hx * o.hy - a.hy * o.hx;
                p.ray_kin_dh[s] = o.dh;
                p.ray_kin_sp[s] = o.speed / o.g.b[G_SPEED];
            } else p.ray_kin_hc[s] = p.ray_kin_hs[s] = p.ray_kin_dh[s] = p.ray_kin_sp[s] = 0;
            if (p.ray_pred[s] < pred_R && p.ray_pred[s] < p.ray_pred_d) {
                p.ray_pred_d = p.ray_pred[s];
                p.ray_pred_ang = -half + (s + 0.5f) * ray_w;
            }
        }
        // detección propia dependiente de la distancia: si falla, este paso la presa no ve al depredador
        if (P.ray_pred_d50 > 0 && p.ray_pred_d < far) {
            const double pd = 1.0 / (1.0 + std::pow(p.ray_pred_d / P.ray_pred_d50, P.ray_pred_dexp));
            if (rng.uni() >= pd) {
                for (int s = 0; s < RN; s++) p.ray_pred[s] = far;
                p.ray_pred_d = 1e9f;
            }
        }
        // bits para el visor y las métricas: sector con congénere / con depredador
        p.retina = p.retina_kin = 0;
        for (int s = 0; s < RN; s++) {
            const int bit = RN > 32 ? s * 32 / RN : s;  // con más de 32 sectores, varios comparten bit
            if (p.ray_kin[s] < far) p.retina_kin |= 1u << bit;
            if (p.ray_pred[s] < far) p.retina |= 1u << bit;
        }
    }
}

int World::count_visible_prey_near(const Agent& pred, const Agent& target) {
    float R = pred.g.b[G_VRANGE], cos_half = std::cos(pred.g.b[G_VANGLE]);
    float cr = (float)P.confusion_radius;
    int span = std::min((an - 1) / 2, (int)std::ceil(cr / acell));
    int cx0 = std::min(an - 1, (int)(target.x / acell)), cy0 = std::min(an - 1, (int)(target.y / acell));
    int n = 0;
    for (int dy = -span; dy <= span; dy++) {
        int cy = (cy0 + dy + an) % an;
        for (int dx = -span; dx <= span; dx++) {
            int c = cy * an + (cx0 + dx + an) % an;
            for (int k = cell_start[c]; k < cell_start[c + 1]; k++) {
                const Agent& o = agents[cell_items[k]];
                if (!o.alive || o.kind != PREY) continue;
                float tx = delta(target.x, o.x), ty = delta(target.y, o.y);
                if (tx * tx + ty * ty > cr * cr) continue;
                float ex = delta(pred.x, o.x), ey = delta(pred.y, o.y), d = std::sqrt(ex * ex + ey * ey);
                if (d > R) continue;
                if (d > 1e-6f && (ex * pred.hx + ey * pred.hy) < cos_half * d) continue;
                if ((P.pred_occlusion & 1) && &o != &target && occluded_from(pred, o)) continue;
                n++;
            }
        }
    }
    return std::max(n, 1);
}

// ¿otra presa más cercana al depredador tapa la línea de vista hacia el centro de o? (cuerpo de radio ray_body o prey_radius)
bool World::occluded_from(const Agent& pred, const Agent& o) const {
    const float r = (float)(P.ray_body > 0 ? P.ray_body : P.prey_radius);
    const float ex = delta(pred.x, o.x), ey = delta(pred.y, o.y), d = std::sqrt(ex * ex + ey * ey);
    if (d < 1e-6f) return false;
    for (const auto& k : agents) {
        if (&k == &o || !k.alive || k.kind != PREY) continue;
        const float fx = delta(pred.x, k.x), fy = delta(pred.y, k.y), dk2 = fx * fx + fy * fy;
        if (dk2 >= d * d) continue;
        const float t = (fx * ex + fy * ey) / d;  // proyección sobre la línea de vista
        if (t <= 0) continue;
        if (dk2 - t * t < r * r) return true;
    }
    return false;
}

int World::prey_neighbors(const Agent& p) const {
    const float r2 = 30.f * 30.f;
    int n = 0;
    for (auto& o : agents) {
        if (&o == &p || !o.alive || o.kind != PREY) continue;
        float dx = delta(p.x, o.x), dy = delta(p.y, o.y);
        n += dx * dx + dy * dy < r2;
    }
    return n;
}

void World::step() {
    const int N = (int)agents.size();
    build_grid();

    // 1) percepción y decisión (todos ven el mismo estado)
    actions.assign(N, Action{});
    targets.assign(N, -1);
    for (int i = 0; i < N; i++) {
        Agent& a = agents[i];
        Perception p;
        perceive(i, p);
        targets[i] = p.enemy_idx;
        a.retina = p.retina;
        a.retina_kin = p.retina_kin;
        actions[i] = ctrl[a.kind]->decide(p, a, P, rng, nullptr);
        if (a.mutant && P.inv_rule > 0 && rays && (P.inv_rule == 1 || p.retina == 0)) {
            // regla social: copiar el giro del vecino visible que más giró en el paso anterior
            const int RN = std::clamp(P.ray_n, 1, Perception::RAYMAX);
            float best = 0;
            for (int s = 0; s < RN; s++) if (std::fabs(p.ray_kin_dh[s]) > std::fabs(best)) best = p.ray_kin_dh[s];
            if (P.inv_rule <= 2 && std::fabs(best) > P.inv_thresh)
                actions[i].turn = std::clamp(best / (float)P.max_turn, -1.f, 1.f);
            if (P.inv_rule == 3) {
                // sobresalto del vecino: arrancar y girar hacia su rumbo
                int bs = -1;
                for (int s = 0; s < RN; s++)
                    if (p.ray_kin_sp[s] > P.inv_speed && (bs < 0 || p.ray_kin_sp[s] > p.ray_kin_sp[bs])) bs = s;
                if (bs >= 0) {
                    actions[i].turn = std::clamp(std::atan2(p.ray_kin_hs[bs], p.ray_kin_hc[bs]) / (float)P.max_turn, -1.f, 1.f);
                    actions[i].throttle = 1.f;
                    a.vfrac = 1.f;
                    actions[i].burst = true;
                }
            }
        }
        if (P.prey_reflex > 0 && rays && a.kind == PREY && p.ray_pred_d < P.prey_reflex) {
            // reflejo fijo de huida: girar alejándose del depredador visible, a tope y con arranque
            actions[i].turn = p.ray_pred_ang > 0 ? -1.f : 1.f;
            actions[i].throttle = 1.f;
            a.vfrac = 1.f;
            actions[i].burst = true;
        }
        if (P.pred_const && a.kind == PRED) { actions[i].throttle = 1.f; actions[i].attack = true; }
    }

    // 2) movimiento
    for (int i = 0; i < N; i++) {
        Agent& a = agents[i];
        const Action& act = actions[i];
        float mt = (float)(a.kind == PRED && P.pred_max_turn > 0 ? P.pred_max_turn : P.max_turn);
        const float mass = (float)(a.kind == PREY ? P.prey_mass : P.pred_mass), v0 = a.speed, h0 = a.h;
        if (mass > 0) {
            a.omega += (std::clamp(act.turn, -1.f, 1.f) * mt - a.omega) / std::max(1.f, mass);
            a.h = wrap_angle(a.h + a.omega);
        } else
            a.h = wrap_angle(a.h + std::clamp(act.turn, -1.f, 1.f) * mt);
        a.hx = std::cos(a.h);
        a.hy = std::sin(a.h);
        a.dh = wrap_angle(a.h - h0);
        a.speed = std::clamp(act.throttle, 0.f, 1.f) * a.g.b[G_SPEED];
        if (P.prey_burst > 0 && a.kind == PREY) {
            if (a.burst_cd > 0) a.burst_cd--;
            if (act.burst && a.burst_t == 0 && a.burst_cd == 0) { a.burst_t = P.prey_burst_len; a.burst_cd = P.prey_burst_cd; }
            if (a.burst_t > 0) { a.speed *= (float)P.prey_burst; a.burst_t--; }
        }
        if (mass > 0) a.speed = v0 + (a.speed - v0) / std::max(1.f, mass);
        a.x = place(a.x + a.hx * a.speed);
        a.y = place(a.y + a.hy * a.speed);
    }
    build_grid();

    // 3) ataques, en orden aleatorio
    order.resize(N);
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = N - 1; i > 0; i--) std::swap(order[i], order[rng.below(i + 1)]);
    for (int i : order) {
        Agent& a = agents[i];
        if (!a.alive || a.kind != PRED) continue;
        if (!actions[i].attack || t - a.last_attack < P.attack_cooldown) continue;
        int j = targets[i];
        if (j < 0 || !agents[j].alive) continue;
        Agent& prey = agents[j];
        float ex = delta(a.x, prey.x), ey = delta(a.y, prey.y);
        float reach = (float)(P.pred_radius + P.prey_radius) + 1.f;
        if (ex * ex + ey * ey > reach * reach) continue;
        cnt.attacks++;
        a.last_attack = t;
        double p_conf = 1.0;
        if (P.confusion) p_conf = 1.0 / (1.0 + P.confusion_k * (count_visible_prey_near(a, prey) - 1));
        if (rng.uni() > P.capture_prob) { cnt.fail_miss++; continue; }
        if (rng.uni() > p_conf) { cnt.fail_confused++; continue; }
        if (rng.uni() > P_HOLD) { cnt.fail_hold++; continue; }
        // dónde caen las capturas: vecinos de la víctima a < 30 frente a la media de todas las presas vivas
        cnt.victim_nb += prey_neighbors(prey);
        double s = 0;
        int np = 0;
        for (auto& o : agents) if (o.alive && o.kind == PREY) { s += prey_neighbors(o); np++; }
        cnt.pop_nb += np ? s / np : 0;
        prey.alive = false;
        cnt.kills++;
    }

    // 4) retirar a las presas capturadas
    agents.erase(std::remove_if(agents.begin(), agents.end(), [](const Agent& a) { return !a.alive; }),
                 agents.end());
    t++;
}
