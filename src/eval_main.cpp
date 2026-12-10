// Evalúa un par de genomas guardados (best_prey.txt, best_pred.txt) en varias partidas y da la densidad media (vecinos a
// menos de 30), los supervivientes y la velocidad de la presa. Los parámetros van como pares clave valor tras los archivos.
//   build/eval prey.txt pred.txt [--reps 20] [--ataques archivo.csv] [clave valor ...]
// --ataques escribe una fila por partida con el registro de ataques del primer depredador (acercamientos, pasadas de
// largo, cambios de blanco, clase de las víctimas); no cambia nada de lo demás.
#include <algorithm>
#include <cmath>
#include <vector>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

#include "params.hpp"
#include "world.hpp"

static bool load(const char* f, Genome& g) {
    std::ifstream in(f);
    if (!in) return false;
    std::string l1, l2, l3;
    std::getline(in, l1); std::getline(in, l2); std::getline(in, l3);
    std::istringstream s1(l1), s2(l2), s3(l3);
    for (int i = 0; i < NG; i++) s1 >> g.b[i];
    float w; int o;
    while (s2 >> w) g.w.push_back(w);
    while (s3 >> o) g.on.push_back((uint8_t)o);
    return g.w.size() == g.on.size();
}

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "uso: eval prey.txt pred.txt [--reps N] [clave valor ...]\n"); return 2; }
    Params P;
    std::string err;
    if (!load_params(P, "configs/olson.cfg", &err)) { std::fprintf(stderr, "%s\n", err.c_str()); return 2; }
    int R = 20;
    const char* fat = nullptr;  // --ataques archivo.csv: registro de ataques por partida (solo agrega salida)
    for (int i = 3; i + 1 < argc; i += 2) {
        if (!std::strcmp(argv[i], "--reps")) { R = std::atoi(argv[i + 1]); continue; }
        if (!std::strcmp(argv[i], "--ataques")) { fat = argv[i + 1]; continue; }
        if (!set_param(P, argv[i], argv[i + 1])) { std::fprintf(stderr, "parámetro inválido: %s\n", argv[i]); return 2; }
    }
    Genome prey, pred;
    if (!load(argv[1], prey) || !load(argv[2], pred)) { std::fprintf(stderr, "no se pudo leer un genoma\n"); return 2; }
    double D = 0, Sv = 0, V = 0, Q = 0, Smut = 0;
    long NV = 0;
    // Reacción al depredador cercano (< 60), separada según si la presa lo ve en ese paso (a.retina: sectores con
    // depredador tras la oclusión) y comparada con la presa lejana (> 150). Dos medidas que no dependen de dónde esté:
    //   giro de huida = cuánto se acerca el rumbo a la dirección de escape en el paso (grados; 0 = no reacciona)
    //   Δvelocidad    = cambio de velocidad en el paso (u/paso)
    // bins: 0 = cerca y lo ve, 1 = cerca sin verlo, 2 = lejos
    const float NEAR = 60, FAR = 150;
    double eg[3] = {0, 0, 0}, ev[3] = {0, 0, 0};
    long en[3] = {0, 0, 0};
    FILE* fa = nullptr;
    if (fat) {
        fa = std::fopen(fat, "w");
        if (!fa) { std::fprintf(stderr, "no se pudo abrir %s\n", fat); return 2; }
        std::fprintf(fa, "partida,supervivientes,capturas,ataques,acercamientos,acerc_captura,acerc_grupo,acerc_grupo_captura,"
                         "cambios,cambios_grupo,pasos_con_blanco,pasos_blanco_grupo,persecucion_media,"
                         "victima_sola,victima_borde,victima_centro,victima_vecinos,poblacion_vecinos,dist_blanco_media\n");
    }
    for (int r = 0; r < R; r++) {
        P.seed = 1000 + r;
        World w(P);
        w.set_genomes(prey, pred);
        double d = 0;
        int n = 0;
        std::unordered_map<int, std::pair<float, float>> prev;  // id -> (rumbo, velocidad) del paso anterior
        // Registro de ataques (del primer depredador). El blanco se reconstruye igual que en World::perceive: la presa
        // más cercana dentro del alcance que esté en el campo visual o a distancia de contacto. Es la presa sobre la que
        // World::step intenta la captura, y la que ve el depredador "exacto".
        //   acercamiento = el depredador llega a menos de A_IN de su blanco; termina en captura de ese blanco, o en
        //                  fallo (pasada de largo) si el blanco cambia o se aleja a más de A_OUT sin ser capturado.
        //   cambio       = el blanco cambia de presa sin que la anterior haya sido capturada.
        //   grupo        = el blanco tiene al menos un congénere a menos de 30.
        //   víctima      = sola (sin vecinos a < 30), de borde (sus vecinos caben en un semiplano) o de centro.
        const float A_IN = 10, A_OUT = 30, NB = 30;
        long k_cap = 0, k_att = 0, k_enc = 0, k_enc_cap = 0, k_enc_g = 0, k_enc_g_cap = 0, k_sw = 0, k_sw_g = 0;
        long k_tgt = 0, k_tgt_g = 0, k_sola = 0, k_borde = 0, k_centro = 0;
        double s_chase = 0, s_vnb = 0, s_pnb = 0, s_dist = 0;
        int tgt = -1, enc = -1;  // id del blanco y del blanco del acercamiento en curso
        bool enc_g = false;
        long chase0 = 0;
        int cls = 0;  // clase del blanco antes del paso: 1 sola, 2 borde, 3 centro
        auto pdx = [&](float a, float b) { float v = b - a; if (!P.walls) { if (v > w.L / 2) v -= w.L; else if (v < -w.L / 2) v += w.L; } return v; };
        auto blanco = [&](const Agent& q, float& bd) {
            float R2 = q.g.b[G_VRANGE] * q.g.b[G_VRANGE], ch = std::cos(q.g.b[G_VANGLE]);
            float touch = (float)(P.prey_radius + P.pred_radius) + 1.f;
            int best = -1; bd = 1e9f;
            for (auto& o : w.agents) {
                if (o.kind != PREY) continue;
                float ex = pdx(q.x, o.x), ey = pdx(q.y, o.y), d2 = ex * ex + ey * ey;
                if (d2 > R2) continue;
                float dd = std::sqrt(d2);
                bool vis = dd < 1e-6f || (ex * q.hx + ey * q.hy) >= ch * dd;
                if (!vis && dd > touch) continue;
                if (dd < bd) { bd = dd; best = o.id; }
            }
            return best;
        };
        auto vecinos = [&](int id, int& clase) {  // vecinos a < NB y clase (sola, borde, centro)
            const Agent* v = nullptr;
            for (auto& o : w.agents) if (o.id == id) { v = &o; break; }
            clase = 0;
            if (!v) return 0;
            std::vector<float> ang;
            for (auto& o : w.agents) {
                if (o.kind != PREY || o.id == id) continue;
                float ex = pdx(v->x, o.x), ey = pdx(v->y, o.y);
                if (ex * ex + ey * ey < NB * NB) ang.push_back(std::atan2(ey, ex));
            }
            if (ang.empty()) { clase = 1; return 0; }
            std::sort(ang.begin(), ang.end());
            float gap = ang.front() + 2 * 3.14159265f - ang.back();
            for (size_t k = 1; k < ang.size(); k++) gap = std::max(gap, ang[k] - ang[k - 1]);
            clase = gap > 3.14159265f ? 2 : 3;
            return (int)ang.size();
        };
        const Agent* q0 = nullptr;
        for (auto& o : w.agents) if (o.kind == PRED) { q0 = &o; break; }
        int qid = q0 ? q0->id : -1;
        float bd0;
        if (fa && q0) tgt = blanco(*q0, bd0);
        for (int t = 0; t < 2000; t++) {
            long kills0 = w.cnt.kills, att0 = w.cnt.attacks;
            double vnb0 = w.cnt.victim_nb, pnb0 = w.cnt.pop_nb;
            if (fa && tgt >= 0) vecinos(tgt, cls);
            w.step();
            if (fa) {
                const Agent* q = nullptr;
                for (auto& o : w.agents) if (o.id == qid) { q = &o; break; }
                long dk = w.cnt.kills - kills0;
                k_att += w.cnt.attacks - att0;
                bool cap = false;  // ¿murió el blanco del paso?
                if (dk > 0 && tgt >= 0) {
                    cap = true;
                    for (auto& o : w.agents) if (o.id == tgt) { cap = false; break; }
                }
                if (cap) {
                    k_cap++;
                    s_chase += t + 1 - chase0;
                    s_vnb += w.cnt.victim_nb - vnb0; s_pnb += w.cnt.pop_nb - pnb0;
                    if (cls == 1) k_sola++; else if (cls == 2) k_borde++; else if (cls == 3) k_centro++;
                }
                if (enc >= 0 && cap && tgt == enc) { k_enc_cap++; k_enc_g_cap += enc_g; enc = -1; }
                float bd = 1e9f;
                int nt = q ? blanco(*q, bd) : -1;
                if (nt != tgt) {
                    if (tgt >= 0 && !cap && nt >= 0) {
                        k_sw++;
                        int c2; if (vecinos(tgt, c2) > 0) k_sw_g++;
                    }
                    chase0 = t + 1;
                    tgt = nt;
                }
                if (enc >= 0 && (tgt != enc || bd > A_OUT)) enc = -1;  // pasada de largo
                if (tgt >= 0) {
                    int c2;
                    bool g = vecinos(tgt, c2) > 0;
                    k_tgt++; k_tgt_g += g; s_dist += bd;
                    if (enc < 0 && bd < A_IN) { enc = tgt; enc_g = g; k_enc++; k_enc_g += g; }
                }
            }
            for (auto& a : w.agents)
                if (a.kind == PREY) { double v = a.speed / a.g.b[G_SPEED]; V += v; Q += v == 0; NV++; }
            for (auto& q : w.agents) {
                if (q.kind != PRED) continue;
                for (auto& a : w.agents) {
                    if (a.kind != PREY) continue;
                    auto it = prev.find(a.id);
                    if (it == prev.end()) continue;
                    float dx = a.x - q.x, dy = a.y - q.y;
                    if (!P.walls) {
                        if (dx > w.L / 2) dx -= w.L; else if (dx < -w.L / 2) dx += w.L;
                        if (dy > w.L / 2) dy -= w.L; else if (dy < -w.L / 2) dy += w.L;
                    }
                    float d = std::sqrt(dx * dx + dy * dy);
                    if (d < 1e-6f) continue;
                    int bin = d < NEAR ? (a.retina ? 0 : 1) : d > FAR ? 2 : -1;
                    if (bin < 0) continue;
                    float ux = dx / d, uy = dy / d;  // dirección de escape
                    auto off = [&](float h) { return std::fabs(std::atan2(std::cos(h) * uy - std::sin(h) * ux, std::cos(h) * ux + std::sin(h) * uy)); };
                    eg[bin] += (off(it->second.first) - off(a.h)) * 180.0 / 3.14159265358979;
                    ev[bin] += a.speed - it->second.second;
                    en[bin]++;
                }
                break;  // el primer depredador
            }
            prev.clear();
            for (auto& a : w.agents) if (a.kind == PREY) prev[a.id] = {a.h, a.speed};
            if (t % 20) continue;
            std::vector<const Agent*> p;
            for (auto& a : w.agents) if (a.kind == PREY) p.push_back(&a);
            double c = 0;
            for (auto* a : p)
                for (auto* b : p) {
                    if (a == b) continue;
                    float dx = std::fabs(a->x - b->x), dy = std::fabs(a->y - b->y);
                    if (!P.walls) { dx = std::min(dx, w.L - dx); dy = std::min(dy, w.L - dy); }
                    c += dx * dx + dy * dy < 900;
                }
            if (p.size() > 1) { d += c / p.size(); n++; }
        }
        if (n) D += d / n;
        int s = 0;
        for (auto& a : w.agents) { s += a.kind == PREY; if (a.kind == PREY && a.mutant) Smut++; }
        Sv += s;
        if (fa)
            std::fprintf(fa, "%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f,%ld,%ld,%ld,%.3f,%.3f,%.2f\n", r, s, k_cap,
                         k_att, k_enc, k_enc_cap, k_enc_g, k_enc_g_cap, k_sw, k_sw_g, k_tgt, k_tgt_g,
                         k_cap ? s_chase / k_cap : 0.0, k_sola, k_borde, k_centro, s_vnb, s_pnb, k_tgt ? s_dist / k_tgt : 0.0);
    }
    if (fa) std::fclose(fa);
    std::printf("densidad %.2f  supervivientes %.1f  velocidad %.2f  parada %.0f%%  (%d partidas)\n", D / R, Sv / R,
                NV ? V / NV : 0, NV ? 100 * Q / NV : 0, R);
    if (P.inv_frac > 0) {
        const int nm = (int)std::lround(P.inv_frac * P.init_prey), nr = P.init_prey - nm;
        std::printf("invasión · mutantes %.3f · residentes %.3f (fracción superviviente; %d mutantes, %d residentes)\n",
                    Smut / R / std::max(1, nm), (Sv - Smut) / R / std::max(1, nr), nm, nr);
    }
    auto pr = [&](int k) { std::printf("giro de huida %+.3f° · Δvelocidad %+.4f (n=%ld)", en[k] ? eg[k] / en[k] : 0, en[k] ? ev[k] / en[k] : 0, en[k]); };
    std::printf("reacción · cerca y lo ve: "); pr(0);
    std::printf("\nreacción · cerca sin verlo: "); pr(1);
    std::printf("\nreacción · lejos: "); pr(2);
    std::printf("\n");
}
