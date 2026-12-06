#include "world.hpp"

#include <algorithm>
#include <cmath>

#include "logger.hpp"

const char* REGION_NAMES[NREG] = {"N", "E", "S", "W", "oasis", "plain"};

namespace {
constexpr float PI = 3.14159265358979f;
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

World::World(const Params& p) : P(p), rng((uint64_t)p.seed) {
    L = (float)P.world;
    ctrl[PREY] = make_controller(P.controller);
    ctrl[PRED] = make_controller(P.pred_controller.empty() ? P.controller : P.pred_controller);

    // pasto
    gn = std::max(1, (int)std::ceil(L / P.grass_cell));
    gcell = L / gn;
    grass.assign(gn * gn, (float)P.grass_max * 0.5f);
    region.resize(gn * gn);
    double avg = 0;
    for (int cy = 0; cy < gn; cy++)
        for (int cx = 0; cx < gn; cx++) {
            int r = region_at((cx + 0.5f) * gcell, (cy + 0.5f) * gcell);
            region[cy * gn + cx] = (uint8_t)r;
            // fertilidad media en el tiempo (un pastizal está húmedo 1 de cada 4 temporadas)
            if (r < 4) avg += (P.fert_wet + 3 * P.fert_dry) / 4;
            else if (r == R_OASIS) avg += P.fert_oasis;
            else avg += P.fert_plain;
        }
    fert_uniform = (float)(avg / (gn * gn));
    for (int c = 0; c < gn * gn; c++) grass[c] = P.olson ? 0.f : (float)P.grass_max * std::min(1.f, fert(region[c], 0));

    // cuadrícula de agentes: celda >= alcance de visión típico
    an = std::max(3, (int)(L / 50.f));
    acell = L / an;

    for (int k = 0; k < 2; k++) {
        tmpl[k] = template_genome(k);
        if (k == PREY) { tmpl[k].b[G_COH] = (float)P.prey_init_coh; tmpl[k].b[G_ALIGN] = (float)P.prey_init_align; }
        ctrl[k]->init_brain(tmpl[k], k, rng);
    }
    for (int i = 0; i < P.init_prey; i++)
        spawn(PREY, tmpl[PREY], rng.uni() * L, rng.uni() * L, -1, 0, -1,
              (float)(P.prey_emax * 0.6), false, "init");
    for (int i = 0; i < P.init_pred; i++)
        spawn(PRED, tmpl[PRED], rng.uni() * L, rng.uni() * L, -1, 0, -1,
              (float)(P.pred_emax * 0.6), false, "init");
    for (auto& nb : newborns) agents.push_back(std::move(nb));
    newborns.clear();
    // la población inicial arranca adulta y con edades mezcladas
    for (auto& a : agents) {
        a.size = 1;
        a.age = (int)(rng.uni() * (a.kind == PREY ? P.prey_maturity : P.pred_maturity) * 2);
        a.born = -a.age;
        a.fed = true;
    }
}

void World::set_genomes(const Genome& prey, const Genome& pred) {
    for (auto& a : agents) {
        a.g = a.kind == PREY ? prey : pred;
        a.size = 1;
        ctrl[a.kind]->reset(a);
    }
}

int World::region_at(float x, float y) const {
    float c = L * 0.5f, d = (float)P.patch_dist * L, r = (float)P.patch_radius * L;
    const float cx[4] = {c, c + d, c, c - d};
    const float cy[4] = {c - d, c, c + d, c};  // N arriba (y crece hacia abajo en pantalla)
    for (int i = 0; i < 4; i++) {
        float dx = x - cx[i], dy = y - cy[i];
        if (dx * dx + dy * dy <= r * r) return i;
    }
    float ro = (float)P.oasis_radius * L, dx = x - c, dy = y - c;
    if (dx * dx + dy * dy <= ro * ro) return R_OASIS;
    return R_PLAIN;
}

float World::fert(int reg, int s) const {
    if (!P.patchy) return fert_uniform;
    if (reg < 4) return (float)(reg == s ? P.fert_wet : P.fert_dry);
    if (reg == R_OASIS) return (float)P.fert_oasis;
    return (float)P.fert_plain;
}

int World::grass_index(float x, float y) const {
    int cx = std::min(gn - 1, std::max(0, (int)(wrap_pos(x, L) / gcell)));
    int cy = std::min(gn - 1, std::max(0, (int)(wrap_pos(y, L) / gcell)));
    return cy * gn + cx;
}
float World::grass_at(float x, float y) const { return grass[grass_index(x, y)]; }

float World::vmax(const Agent& a) const {
    return a.g.b[G_SPEED] * (1.f - 0.4f * a.g.b[G_ARMOR]) * (0.5f + 0.5f * a.size);
}

int World::count(int kind) const {
    int n = 0;
    for (auto& a : agents) n += (a.alive && a.kind == kind);
    return n;
}

void World::spawn(int kind, Genome g, float x, float y, int parent, int gen, int founder, float E,
                  bool immigrant, const char* why) {
    Agent a;
    a.id = next_id++;
    a.kind = kind;
    a.parent = parent;
    a.gen = gen;
    a.founder = founder < 0 ? a.id : founder;
    a.x = wrap_pos(x, L);
    a.y = wrap_pos(y, L);
    a.h = (float)rng.uni(-PI, PI);
    a.hx = std::cos(a.h);
    a.hy = std::sin(a.h);
    a.g = std::move(g);
    a.size = a.g.b[G_BIRTH];
    a.E = E;
    a.born = t;
    a.immigrant = immigrant;
    ctrl[kind]->reset(a);
    if (log) { log->event(*this, why, a, ""); log->genome(*this, a); }
    newborns.push_back(std::move(a));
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
    float R = b[G_VRANGE], R2 = R * R, cos_half = std::cos(b[G_VANGLE]);
    float touch = (float)(P.prey_radius + P.pred_radius) + 1.f;  // contacto: se siente aunque no se vea
    float sepd = b[G_SEPDIST];
    int span = std::min((an - 1) / 2, (int)std::ceil(R / acell));
    const bool lock = P.pred_lock && a.kind == PRED;
    float lk_d = 0, lk_x = 0, lk_y = 0;
    int lk_j = -1;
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
                if (!vis && d > touch) continue;
                int sector = -1;
                if (vis && d > 1e-6f) {
                    float ang = std::atan2(ey * a.hx - ex * a.hy, ex * a.hx + ey * a.hy);  // relativo al rumbo
                    sector = std::clamp((int)((ang + b[G_VANGLE]) / (2 * b[G_VANGLE]) * 12), 0, 11);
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
                    if (lock && o.id == a.target_id && vis) { lk_d = d; lk_x = ex; lk_y = ey; lk_j = j; }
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
    // pasto: tres muestras dentro del cono y la celda propia
    float ds = std::min(R * 0.6f, 40.f), sa = std::min(b[G_VANGLE], 0.7f);
    float al = a.h + sa, ar = a.h - sa;
    p.food_l = grass_at(a.x + std::cos(al) * ds, a.y + std::sin(al) * ds);
    p.food_c = grass_at(a.x + a.hx * ds, a.y + a.hy * ds);
    p.food_r = grass_at(a.x + std::cos(ar) * ds, a.y + std::sin(ar) * ds);
    p.food_here = grass_at(a.x, a.y);
    float fmin = std::min({p.food_l, p.food_c, p.food_r});
    float gm = (float)P.grass_max;
    p.food_vx = (std::cos(al) * (p.food_l - fmin) + a.hx * (p.food_c - fmin) + std::cos(ar) * (p.food_r - fmin)) / gm;
    p.food_vy = (std::sin(al) * (p.food_l - fmin) + a.hy * (p.food_c - fmin) + std::sin(ar) * (p.food_r - fmin)) / gm;
    float emax = (float)(a.kind == PREY ? P.prey_emax : P.pred_emax);
    p.energy_frac = a.E / emax;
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
                n++;
            }
        }
    }
    return std::max(n, 1);
}

void World::kill(Agent& a, int cause) {
    if (!a.alive) return;
    a.alive = false;
    a.dead_cause = cause;
    cnt.deaths[a.kind][cause]++;
    static const char* causes[4] = {"", "starvation", "predation", "old_age"};
    if (log) log->event(*this, "death", a, causes[cause]);
}

void World::reinject() {
    if (P.reinject == "none") return;
    int minv[2] = {P.min_prey, P.min_pred};
    for (int k = 0; k < 2; k++) {
        int n = count(k);
        while (n < minv[k]) {
            float emax = (float)(k == PREY ? P.prey_emax : P.pred_emax);
            Genome g;
            int founder = -1, gen = 0;
            const char* why = "reinject_template";
            if (P.reinject == "evolved" && !archive[k].empty()) {
                const auto& e = archive[k][rng.below((int)archive[k].size())];
                g = e.g;
                mutate(g, P, rng);
                founder = e.founder;
                gen = e.gen + 1;
                why = "reinject_evolved";
            } else {
                g = tmpl[k];
            }
            spawn(k, std::move(g), rng.uni() * L, rng.uni() * L, -1, gen, founder, emax * 0.6f, true, why);
            Agent& a = newborns.back();
            a.size = 1;  // el inmigrante llega adulto
            a.fed = true;
            cnt.reinjected[k]++;
            total_reinjected[k]++;
            n++;
        }
    }
}

void World::step() {
    const int N = (int)agents.size();
    build_grid();

    // 1) percepción y decisión (todos ven el mismo estado)
    actions.assign(N, Action{});
    targets.assign(N, -1);
    bool nlog = log && P.neural_log_every > 0 && t % P.neural_log_every == 0;
    int logged[2] = {0, 0};
    for (int i = 0; i < N; i++) {
        Agent& a = agents[i];
        Perception p;
        perceive(i, p);
        a.sum_kin += p.n_kin;
        a.sum_enemy += p.n_enemy > 0;
        a.obs++;
        targets[i] = p.enemy_idx;
        a.retina = p.retina;
        const Controller& c = *ctrl[a.kind];
        float* tr = nullptr;
        if (nlog && c.trace_size() > 0 && logged[a.kind] < P.neural_log_sample) {
            trace_buf.resize(c.trace_size());
            tr = trace_buf.data();
        }
        actions[i] = c.decide(p, a, P, rng, tr);
        if (tr) { log->neural(*this, a, tr, c.trace_size()); logged[a.kind]++; }
    }

    // 2) movimiento
    for (int i = 0; i < N; i++) {
        Agent& a = agents[i];
        const Action& act = actions[i];
        float mt = (float)(a.kind == PRED && P.pred_max_turn > 0 ? P.pred_max_turn : P.max_turn);
        a.h = wrap_angle(a.h + std::clamp(act.turn, -1.f, 1.f) * mt);
        a.hx = std::cos(a.h);
        a.hy = std::sin(a.h);
        a.speed = std::clamp(act.throttle, 0.f, 1.f) * vmax(a);
        a.x = wrap_pos(a.x + a.hx * a.speed, L);
        a.y = wrap_pos(a.y + a.hy * a.speed, L);
    }
    build_grid();

    // orden aleatorio para pastoreo y ataques
    order.resize(N);
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = N - 1; i > 0; i--) std::swap(order[i], order[rng.below(i + 1)]);

    // 3) pastoreo y ataques
    for (int i : order) {
        Agent& a = agents[i];
        if (!a.alive) continue;
        if (a.kind == PREY) {
            if (P.olson) continue;
            int c = grass_index(a.x, a.y);
            float vm = vmax(a);
            float eff = 1.f - 0.7f * (vm > 0 ? a.speed / vm : 0.f);
            float take = std::min(grass[c], (float)P.prey_graze * a.size * eff);
            float cap = (float)P.prey_emax * (0.3f + 0.7f * a.size);
            take = std::max(0.f, std::min(take, cap - a.E));
            grass[c] -= take;
            a.E += take;
            a.sum_intake += take;
            if (!a.fed && take > 0.01f) { a.fed = true; if (log) log->event(*this, "first_meal", a, "grass"); }
        } else if (actions[i].attack && t - a.last_attack >= P.attack_cooldown && t - a.last_kill >= P.digest_time) {
            int j = targets[i];
            if (j < 0 || !agents[j].alive) continue;
            Agent& prey = agents[j];
            float ex = delta(a.x, prey.x), ey = delta(a.y, prey.y);
            float reach = (float)(P.pred_radius + P.prey_radius) + 1.f;
            if (ex * ex + ey * ey > reach * reach) continue;
            cnt.attacks++;
            a.E -= (float)P.attack_cost;
            a.last_attack = t;
            double p_conf = 1.0;
            if (P.confusion) p_conf = 1.0 / (1.0 + P.confusion_k * (count_visible_prey_near(a, prey) - 1));
            double armor = prey.g.b[G_ARMOR] * prey.size * P.armor_scale;
            double p_over = 1.0 / (1.0 + std::exp(-P.bite_steepness * (a.size - armor)));
            if (rng.uni() > P.capture_prob) { cnt.fail_miss++; continue; }
            if (rng.uni() > p_conf) { cnt.fail_confused++; continue; }
            if (rng.uni() > p_over) { cnt.fail_armor++; continue; }
            float gain = (float)(P.pred_efficiency * (P.prey_body * prey.size + std::max(0.f, prey.E)));
            kill(prey, 2);
            cnt.kills++;
            float cap = (float)P.pred_emax * (0.3f + 0.7f * a.size);
            a.sum_intake += std::min(gain, cap - a.E);
            a.E = std::min(cap, a.E + gain);
            a.kills++;
            a.last_kill = t;
            if (!a.fed) { a.fed = true; if (log) log->event(*this, "first_meal", a, "prey"); }
        }
    }

    // 4) metabolismo, crecimiento, muerte y reproducción
    for (int i = 0; i < N; i++) {
        Agent& a = agents[i];
        if (!a.alive) continue;
        if (P.olson) { a.age++; continue; }  // modo Olson: sin energía, muerte solo por depredación
        const auto& b = a.g.b;
        bool prey = a.kind == PREY;
        float basal = (float)(prey ? P.prey_basal : P.pred_basal);
        float cost = basal * (0.3f + 0.7f * a.size) + (float)P.move_cost * a.speed * a.speed +
                     (float)P.vision_cost * b[G_VRANGE] * (b[G_VANGLE] / PI) +
                     (float)P.armor_cost * b[G_ARMOR] * a.size;
        a.E -= cost;
        a.age++;
        float maturity = (float)(prey ? P.prey_maturity : P.pred_maturity);
        float bf = b[G_BIRTH];
        a.size = std::min(1.f, std::max(a.size, bf + (1.f - bf) * a.age / maturity));
        if (a.E <= 0) { kill(a, 1); continue; }
        if (a.age > (prey ? P.prey_maxage : P.pred_maxage)) { kill(a, 3); continue; }

        float emax = (float)(prey ? P.prey_emax : P.pred_emax);
        float child_E = bf * emax;
        if (a.size >= 1.f && t - a.last_repro >= (prey ? P.brood_time : P.pred_brood_time) &&
            a.E >= child_E * 1.1f + P.repro_reserve * emax &&
            (int)(agents.size() + newborns.size()) < P.max_agents) {
            Genome cg = a.g;
            mutate(cg, P, rng);
            a.E -= child_E * 1.1f;
            a.children++;
            a.last_repro = t;
            auto& ar = archive[a.kind];
            if ((int)ar.size() < P.archive_size) ar.push_back({a.g, a.founder, a.gen});
            else { ar[archive_pos[a.kind]] = {a.g, a.founder, a.gen}; archive_pos[a.kind] = (archive_pos[a.kind] + 1) % ar.size(); }
            float ang = (float)rng.uni(-PI, PI);
            spawn(a.kind, std::move(cg), a.x + std::cos(ang) * 4, a.y + std::sin(ang) * 4, a.id, a.gen + 1,
                  a.founder, child_E, false, "birth");
            cnt.births[a.kind]++;
        }
    }

    // 5) compactar, añadir crías, reinyectar
    agents.erase(std::remove_if(agents.begin(), agents.end(), [](const Agent& a) { return !a.alive; }),
                 agents.end());
    for (auto& nb : newborns) agents.push_back(std::move(nb));
    newborns.clear();
    if (!P.olson) reinject();
    for (auto& nb : newborns) agents.push_back(std::move(nb));
    newborns.clear();

    // 6) rebrote del pasto
    if (P.olson) { t++; if (log) log->tick(*this); return; }
    int s = season();
    float ft[NREG];
    for (int r = 0; r < NREG; r++) ft[r] = fert(r, s);
    float gm = (float)P.grass_max, rg = (float)P.regrow;
    for (size_t c = 0; c < grass.size(); c++) grass[c] += rg * ft[region[c]] * (gm - grass[c]);

    t++;
    if (log) log->tick(*this);
}
