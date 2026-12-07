// Réplica de Olson et al. 2013/2016 ("Predator confusion is sufficient to evolve swarming behaviour";
// "Exploring the coevolution of predator and prey morphology and behavior").
//
// Algoritmo genético generacional:
//   - cada evaluación: S presas clonadas de UN genoma + 1 depredador, `ticks` pasos, mundo de 512
//   - aptitud presa = Σ_t A_t (presas vivas); aptitud depredador = Σ_t (S − A_t)       (Eq. 1–2)
//   - selección proporcional a la aptitud, reproducción asexual con mutación
//   - captura con confusión = 1/A_NV, A_NV = presas visibles a < 30 del blanco        (Eq. 3)
//   - densidad del enjambre = media de presas a < 30 de cada presa (métrica del paper)
// uso: ./build/olson --config configs/olson.cfg --gens 400 --pop 60 --seed 1 --out runs/olson/x
//      [--set confusion=0] [--evolve-pred-angle 1]
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "params.hpp"
#include "world.hpp"

namespace {
constexpr float PI = 3.14159265358979f;
const int BEHAV[] = {G_COH, G_ALIGN, G_SEP, G_SEPDIST, G_FLEEDIST, G_FLEE, G_CRUISE};

struct Eval {
    double prey_fit = 0, pred_fit = 0, density = 0, nn = 0;
    double still = 0;                  // fracción de pasos-presa quieta
    double victim_nb = 0, pop_nb = 0;  // Σ sobre capturas (ver Counters)
    int survivors = 0, kills = 0;
};

void fix_prey_body(Genome& g) {
    g.b[G_VRANGE] = 100; g.b[G_VANGLE] = PI / 2;  // 180°, 100 m (Olson 2016)
    g.b[G_SPEED] = 1; g.b[G_FREE2] = 0; g.b[G_FREE1] = 0.5f; g.b[G_FREE3] = 0; g.b[G_CHASE] = 0;
}
void fix_pred_body(Genome& g, bool keep_angle) {
    float a = g.b[G_VANGLE];
    g.b[G_VRANGE] = 200; g.b[G_SPEED] = 3; g.b[G_FREE2] = 0; g.b[G_FREE1] = 0.5f;
    g.b[G_CHASE] = 3; g.b[G_CRUISE] = 1; g.b[G_COH] = 0; g.b[G_ALIGN] = 0; g.b[G_SEP] = 0;
    g.b[G_VANGLE] = keep_angle ? a : PI / 2;
}

Eval evaluate(const Params& base, const Genome& prey, const Genome& pred, long seed, int ticks) {
    Params P = base;
    P.seed = seed;
    World w(P);
    w.set_genomes(prey, pred);
    const int S = P.init_prey;
    const float L = w.L, R = 30.f;
    Eval e;
    int samples = 0;
    for (int t = 0; t < ticks; t++) {
        w.step();
        int A = 0, still = 0;
        for (auto& a : w.agents) if (a.kind == PREY) { A++; still += a.speed == 0; }
        if (A) e.still += (double)still / A;
        e.prey_fit += A;
        e.pred_fit += S - A;
        if (t % 20 == 0 && A > 1) {
            std::vector<const Agent*> pr;
            for (auto& a : w.agents) if (a.kind == PREY) pr.push_back(&a);
            double dens = 0, nn = 0;
            for (size_t i = 0; i < pr.size(); i++) {
                float best = 1e9f;
                int c = 0;
                for (size_t j = 0; j < pr.size(); j++) {
                    if (i == j) continue;
                    float dx = std::fabs(pr[i]->x - pr[j]->x), dy = std::fabs(pr[i]->y - pr[j]->y);
                    dx = std::min(dx, L - dx); dy = std::min(dy, L - dy);
                    float d = std::sqrt(dx * dx + dy * dy);
                    c += d < R;
                    best = std::min(best, d);
                }
                dens += c; nn += best;
            }
            e.density += dens / pr.size();
            e.nn += nn / pr.size();
            samples++;
        }
    }
    if (samples) { e.density /= samples; e.nn /= samples; }
    e.still /= ticks;
    e.victim_nb = w.cnt.victim_nb; e.pop_nb = w.cnt.pop_nb; e.kills = (int)w.cnt.kills;
    for (auto& a : w.agents) e.survivors += a.kind == PREY;
    return e;
}

void save_genome(const std::string& path, const Genome& g) {
    // texto: genes del cuerpo/conducta, pesos y conexiones activas (una línea cada uno)
    std::ofstream o(path);
    for (int i = 0; i < NG; i++) o << g.b[i] << (i + 1 < NG ? ' ' : '\n');
    for (size_t k = 0; k < g.w.size(); k++) o << g.w[k] << ' ';
    o << '\n';
    for (size_t k = 0; k < g.on.size(); k++) o << (int)g.on[k] << ' ';
    o << '\n';
}

int roulette(const std::vector<double>& f, double total, Rng& rng) {
    if (total <= 0) return rng.below((int)f.size());  // todos con aptitud 0: al azar
    double r = rng.uni() * total;
    for (size_t i = 0; i < f.size(); i++) { r -= f[i]; if (r <= 0) return (int)i; }
    return (int)f.size() - 1;
}
}  // namespace

int main(int argc, char** argv) {
    Params P;
    std::string out = "runs/olson/default", err;
    int gens = 400, pop = 60, ticks = 2000;
    long seed = 1;
    bool evolve_angle = false;
    std::string fix_prey;  // "coh=2.5,flee=0": fija genes de todas las presas (diagnóstico con gens=0)
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto need = [&]() -> std::string { if (i + 1 >= argc) std::exit(2); return argv[++i]; };
        if (a == "--config") { if (!load_params(P, need(), &err)) { std::fprintf(stderr, "%s\n", err.c_str()); return 2; } }
        else if (a == "--set") {
            std::string kv = need(); auto eq = kv.find('=');
            if (eq == std::string::npos || !set_param(P, kv.substr(0, eq), kv.substr(eq + 1))) {
                std::fprintf(stderr, "parámetro inválido: %s\n", kv.c_str()); return 2;
            }
        }
        else if (a == "--gens") gens = std::stoi(need());
        else if (a == "--pop") pop = std::stoi(need());
        else if (a == "--ticks") ticks = std::stoi(need());
        else if (a == "--seed") seed = std::stol(need());
        else if (a == "--out") out = need();
        else if (a == "--fix-prey") fix_prey = need();
        else if (a == "--evolve-pred-angle") evolve_angle = std::stoi(need()) != 0;
        else { std::fprintf(stderr, "argumento desconocido: %s\n", a.c_str()); return 2; }
    }
    std::filesystem::create_directories(out);
    std::ofstream(out + "/params.cfg") << dump_params(P) << "# gens=" << gens << " pop=" << pop
                                       << " ticks=" << ticks << " evolve_pred_angle=" << evolve_angle << "\n";

    Rng rng((uint64_t)seed * 7919 + 17);
    // población inicial: genes de conducta al azar dentro de sus límites (como los cerebros al azar del paper)
    auto ctrl = make_controller(P.controller, P);
    std::vector<Genome> prey(pop), pred(pop);
    for (int i = 0; i < pop; i++) {
        prey[i] = template_genome(PREY);
        ctrl->init_brain(prey[i], PREY, rng, P.nn_seed_brain != 0);
        for (int g : BEHAV) prey[i].b[g] = (float)rng.uni(GENES[g].lo, GENES[g].hi);
        fix_prey_body(prey[i]);
        for (size_t p0 = 0; p0 < fix_prey.size();) {
            size_t p1 = fix_prey.find(',', p0);
            std::string kv = fix_prey.substr(p0, p1 == std::string::npos ? std::string::npos : p1 - p0);
            auto eq = kv.find('=');
            for (int g = 0; g < NG; g++)
                if (eq != std::string::npos && kv.substr(0, eq) == GENES[g].name) prey[i].b[g] = std::stof(kv.substr(eq + 1));
            if (p1 == std::string::npos) break;
            p0 = p1 + 1;
        }
        pred[i] = template_genome(PRED);
        auto pctrl = make_controller(P.pred_controller.empty() ? P.controller : P.pred_controller, P);
        pctrl->init_brain(pred[i], PRED, rng, P.pred_retina == 0);
        fix_pred_body(pred[i], false);
    }

    FILE* f = std::fopen((out + "/olson.csv").c_str(), "w");
    std::fprintf(f, "gen,prey_fit_mean,prey_fit_max,pred_fit_mean,survivors_mean,density_mean,density_best,nn_mean,"
                    "pred_vangle_deg");
    for (int g : BEHAV) std::fprintf(f, ",prey_%s", GENES[g].name);
    // cap_victim_nb / cap_pop_nb: vecinos (< 30) de cada víctima al capturarla y media de todas las presas en
    // ese momento (promedios sobre las capturas). Cociente < 1: se capturan presas más aisladas que la media.
    std::fprintf(f, ",prey_still,cap_victim_nb,cap_pop_nb\n");

    for (int gen = 0; gen <= gens; gen++) {
        std::vector<int> perm(pop);
        for (int i = 0; i < pop; i++) perm[i] = i;
        for (int i = pop - 1; i > 0; i--) std::swap(perm[i], perm[rng.below(i + 1)]);
        std::vector<double> fq(pop), fd(pop);
        std::vector<Eval> ev(pop);
        for (int i = 0; i < pop; i++) {
            ev[i] = evaluate(P, prey[i], pred[perm[i]], seed * 100000000L + gen * 1000L + i, ticks);
            fq[i] = ev[i].prey_fit;
            fd[perm[i]] = ev[i].pred_fit;
        }
        double sq = 0, sd = 0, dens = 0, nn = 0, surv = 0, maxq = 0, ang = 0;
        int best = 0;
        for (int i = 0; i < pop; i++) {
            sq += fq[i]; sd += fd[i]; dens += ev[i].density; nn += ev[i].nn; surv += ev[i].survivors;
            if (fq[i] > maxq) { maxq = fq[i]; best = i; }
            ang += pred[i].b[G_VANGLE] * 2 * 180 / PI;
        }
        std::fprintf(f, "%d,%.1f,%.1f,%.1f,%.2f,%.3f,%.3f,%.2f,%.1f", gen, sq / pop, maxq, sd / pop, surv / pop,
                     dens / pop, ev[best].density, nn / pop, ang / pop);
        for (int g : BEHAV) {
            double m = 0;
            for (auto& x : prey) m += x.b[g];
            std::fprintf(f, ",%.4f", m / pop);
        }
        double still = 0, vnb = 0, pnb = 0;
        long kills = 0;
        for (auto& x : ev) { still += x.still; vnb += x.victim_nb; pnb += x.pop_nb; kills += x.kills; }
        std::fprintf(f, ",%.4f,%.3f,%.3f\n", still / pop, kills ? vnb / kills : 0.0, kills ? pnb / kills : 0.0);
        std::fflush(f);
        if (gen % 25 == 0)
            std::fprintf(stderr, "[%s] gen %d  supervivientes %.1f/%d  densidad %.2f  visión dep %.0f°\n", out.c_str(),
                         gen, surv / pop, P.init_prey, dens / pop, ang / pop);
        if (gen % 100 == 0 || gen == gens) {
            int bd = 0;
            for (int i = 0; i < pop; i++) if (fd[i] > fd[bd]) bd = i;
            save_genome(out + "/best_prey.txt", prey[best]);
            save_genome(out + "/best_pred.txt", pred[bd]);
        }
        if (gen == gens) break;

        // siguiente generación: selección proporcional a la aptitud + mutación
        std::vector<Genome> np(pop), nd(pop);
        for (int i = 0; i < pop; i++) {
            np[i] = prey[roulette(fq, sq, rng)];
            mutate(np[i], P, rng);
            fix_prey_body(np[i]);
            nd[i] = pred[roulette(fd, sd, rng)];
            float a = nd[i].b[G_VANGLE];
            mutate(nd[i], P, rng);
            if (evolve_angle) {
                // Olson 2016: 5% de probabilidad de cambiar el ángulo en [-50°, 50°], acotado a [1°, 360°]
                if (rng.uni() < 0.05) a += (float)rng.uni(-25, 25) * PI / 180;  // semiángulo: ±25° = ±50° total
                a = std::clamp(a, 0.5f * PI / 180, PI);
            }
            nd[i].b[G_VANGLE] = a;
            fix_pred_body(nd[i], true);
        }
        prey.swap(np);
        pred.swap(nd);
    }
    std::fclose(f);
    std::ofstream(out + "/done") << "ok\n";
    return 0;
}
