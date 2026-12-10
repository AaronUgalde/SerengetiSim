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
//      [--set confusion=0] [--evolve-pred-angle 1] [--max-minutes 320]
// Punto de control: al terminar cada generación se guarda <out>/checkpoint.bin (poblaciones + estado del
// generador aleatorio). Si existe al arrancar, la corrida se retoma y el resultado es idéntico bit a bit al de
// una corrida sin cortes. Con --max-minutes M se detiene tras la primera generación que pase de M minutos y
// sale con código 3 (incompleta); volver a lanzar el mismo comando la continúa.
#include <algorithm>
#include <chrono>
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
    double speed = 0;                  // fracción media de la velocidad máxima
    double wall = 0;                   // fracción de pasos-presa a menos de 10 de una pared (solo con walls)
    double sp_alone = 0, n_alone = 0;  // Σ fracción de velocidad y pasos-presa sin congéneres en la retina
    double sp_group = 0, n_group = 0;  // ídem viendo al menos un congénere
    double victim_nb = 0, pop_nb = 0;  // Σ sobre capturas (ver Counters)
    int survivors = 0, kills = 0;
};

void fix_prey_body(Genome& g) {
    g.b[G_VRANGE] = 100; g.b[G_VANGLE] = PI / 2;  // 180°, 100 m (Olson 2016)
    g.b[G_SPEED] = 1; g.b[G_FREE2] = 0; g.b[G_FREE1] = 0.5f; g.b[G_FREE3] = 0; g.b[G_CHASE] = 0;
}
void fix_pred_body(Genome& g, bool keep_angle, float speed) {
    float a = g.b[G_VANGLE];
    g.b[G_VRANGE] = 200; g.b[G_SPEED] = speed; g.b[G_FREE2] = 0; g.b[G_FREE1] = 0.5f;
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
        int A = 0, still = 0, nw = 0;
        double sp = 0, sp2 = 0;
        for (auto& a : w.agents) {
            if (a.kind != PREY) continue;
            A++;
            still += a.speed == 0;
            if (P.walls) nw += std::min(std::min(a.x, L - a.x), std::min(a.y, L - a.y)) < 10.f;
            double v = a.speed / a.g.b[G_SPEED];
            sp += v;
            sp2 += v * v;
            if (a.retina_kin) { e.sp_group += v; e.n_group++; } else { e.sp_alone += v; e.n_alone++; }
        }
        if (A) { e.still += (double)still / A; e.speed += sp / A; e.wall += (double)nw / A; }
        e.prey_fit += P.prey_speed_cost > 0 ? std::max(0.0, A - P.prey_speed_cost * sp2) : A;  // la ruleta no admite negativos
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
                    if (!P.walls) { dx = std::min(dx, L - dx); dy = std::min(dy, L - dy); }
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
    e.speed /= ticks;
    e.wall /= ticks;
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

// --- punto de control (binario: los floats y el estado del generador deben volver exactos) ---
constexpr uint32_t CK_MAGIC = 0x4B434353;  // "SCCK"
constexpr uint32_t CK_VERSION = 1;
template <class T> void put(std::ofstream& o, const T& v) { o.write(reinterpret_cast<const char*>(&v), sizeof v); }
template <class T> bool get(std::ifstream& in, T& v) { return (bool)in.read(reinterpret_cast<char*>(&v), sizeof v); }

void put_genome(std::ofstream& o, const Genome& g) {
    for (float b : g.b) put(o, b);
    uint32_t n = (uint32_t)g.w.size();
    put(o, n);
    o.write(reinterpret_cast<const char*>(g.w.data()), n * sizeof(float));
    o.write(reinterpret_cast<const char*>(g.on.data()), n);
}
bool get_genome(std::ifstream& in, Genome& g) {
    for (float& b : g.b) if (!get(in, b)) return false;
    uint32_t n;
    if (!get(in, n) || n > 100000) return false;
    g.w.resize(n);
    g.on.resize(n);
    in.read(reinterpret_cast<char*>(g.w.data()), n * sizeof(float));
    in.read(reinterpret_cast<char*>(g.on.data()), n);
    return (bool)in;
}

// Guarda el estado al empezar la generación `gen`. Escribe a un temporal y lo renombra: un corte a medio
// escribir deja intacto el punto de control anterior.
void save_checkpoint(const std::string& path, int gen, const Rng& rng, const std::vector<Genome>& prey,
                     const std::vector<Genome>& pred) {
    std::string tmp = path + ".tmp";
    {
        std::ofstream o(tmp, std::ios::binary);
        put(o, CK_MAGIC); put(o, CK_VERSION); put(o, (int32_t)gen); put(o, (int32_t)prey.size());
        for (uint64_t x : rng.s) put(o, x);
        put(o, (uint8_t)rng.has_spare); put(o, rng.spare);
        for (auto& g : prey) put_genome(o, g);
        for (auto& g : pred) put_genome(o, g);
    }
    std::filesystem::rename(tmp, path);
}
bool load_checkpoint(const std::string& path, int pop, int& gen, Rng& rng, std::vector<Genome>& prey,
                     std::vector<Genome>& pred) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    uint32_t magic, version; int32_t g, n; uint8_t spare_flag;
    if (!get(in, magic) || magic != CK_MAGIC || !get(in, version) || version != CK_VERSION || !get(in, g) ||
        !get(in, n) || n != pop) {
        std::fprintf(stderr, "punto de control inválido o de otra población: %s\n", path.c_str());
        std::exit(2);
    }
    for (uint64_t& x : rng.s) get(in, x);
    get(in, spare_flag); get(in, rng.spare);
    rng.has_spare = spare_flag != 0;
    for (auto& x : prey) if (!get_genome(in, x)) std::exit(2);
    for (auto& x : pred) if (!get_genome(in, x)) std::exit(2);
    gen = g;
    return true;
}

// Al retomar: conserva el encabezado y las filas de generaciones anteriores a `gen` (las posteriores al último
// punto de control se volverán a calcular, idénticas).
void truncate_csv(const std::string& path, int gen) {
    std::ifstream in(path);
    std::string line, keep;
    bool header = true;
    while (std::getline(in, line)) {
        if (header || std::stoi(line.substr(0, line.find(','))) < gen) keep += line + "\n";
        header = false;
    }
    in.close();
    std::ofstream(path) << keep;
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
    double max_minutes = 0;  // 0 = sin límite
    const auto t_start = std::chrono::steady_clock::now();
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
        else if (a == "--max-minutes") max_minutes = std::stod(need());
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
        pctrl->init_brain(pred[i], PRED, rng, P.pred_retina == 0 && P.pred_seed_brain != 0);
        fix_pred_body(pred[i], false, (float)P.pred_speed);
    }

    const std::string ck = out + "/checkpoint.bin", csv = out + "/olson.csv";
    int gen0 = 0;
    FILE* f;
    if (load_checkpoint(ck, pop, gen0, rng, prey, pred)) {
        std::fprintf(stderr, "[%s] retomando en la generación %d\n", out.c_str(), gen0);
        truncate_csv(csv, gen0);
        f = std::fopen(csv.c_str(), "a");
    } else {
    f = std::fopen(csv.c_str(), "w");
    std::fprintf(f, "gen,prey_fit_mean,prey_fit_max,pred_fit_mean,survivors_mean,density_mean,density_best,nn_mean,"
                    "pred_vangle_deg");
    for (int g : BEHAV) std::fprintf(f, ",prey_%s", GENES[g].name);
    // cap_victim_nb / cap_pop_nb: vecinos (< 30) de cada víctima al capturarla y media de todas las presas en
    // ese momento (promedios sobre las capturas). Cociente < 1: se capturan presas más aisladas que la media.
    // prey_speed: fracción media de la velocidad máxima; speed_alone / speed_group: la misma fracción cuando la
    // presa no ve congéneres en su retina y cuando ve alguno (-1 si no hubo pasos de ese tipo)
    // prey_wall: fracción del tiempo que la presa pasa a menos de 10 de una pared (0 en el toro)
    std::fprintf(f, ",prey_still,cap_victim_nb,cap_pop_nb,prey_speed,speed_alone,speed_group,prey_wall\n");
    }

    for (int gen = gen0; gen <= gens; gen++) {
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
        double still = 0, vnb = 0, pnb = 0, spd = 0, sa = 0, na = 0, sg = 0, ng = 0, wl = 0;
        long kills = 0;
        for (auto& x : ev) {
            still += x.still; vnb += x.victim_nb; pnb += x.pop_nb; kills += x.kills;
            spd += x.speed; wl += x.wall; sa += x.sp_alone; na += x.n_alone; sg += x.sp_group; ng += x.n_group;
        }
        std::fprintf(f, ",%.4f,%.3f,%.3f,%.4f,%.4f,%.4f,%.4f\n", still / pop, kills ? vnb / kills : 0.0,
                     kills ? pnb / kills : 0.0, spd / pop, na ? sa / na : -1.0, ng ? sg / ng : -1.0, wl / pop);
        std::fflush(f);
        if (gen % 25 == 0)
            std::fprintf(stderr, "[%s] gen %d  supervivientes %.1f/%d  densidad %.2f  visión dep %.0f°\n", out.c_str(),
                         gen, surv / pop, P.init_prey, dens / pop, ang / pop);
        if (gen % 100 == 0 || gen == gens) {
            // La aptitud de una sola partida tiene mucho ruido: se reevalúa a las TOP presas y TOP depredadores
            // con más aptitud en un torneo de todos contra todos (REP partidas por pareja) y se guarda a la mejor
            // de cada lado. Usa semillas propias y no toca rng, así que la evolución no cambia.
            const int TOP = std::min(5, pop), REP = 2;
            std::vector<int> iq(pop), id(pop);
            for (int i = 0; i < pop; i++) iq[i] = id[i] = i;
            std::partial_sort(iq.begin(), iq.begin() + TOP, iq.end(), [&](int a, int b) { return fq[a] > fq[b]; });
            std::partial_sort(id.begin(), id.begin() + TOP, id.end(), [&](int a, int b) { return fd[a] > fd[b]; });
            std::vector<double> sq_(TOP, 0), sd_(TOP, 0), dq(TOP, 0), vq(TOP, 0);
            for (int a = 0; a < TOP; a++)
                for (int b = 0; b < TOP; b++)
                    for (int r = 0; r < REP; r++) {
                        long s = seed * 100000000L + gen * 1000L + 900 + (a * TOP + b) * REP + r;
                        Eval e = evaluate(P, prey[iq[a]], pred[id[b]], s, ticks);
                        sq_[a] += e.prey_fit; sd_[b] += e.pred_fit; dq[a] += e.density; vq[a] += e.survivors;
                    }
            int bq = (int)(std::max_element(sq_.begin(), sq_.end()) - sq_.begin());
            int bd = (int)(std::max_element(sd_.begin(), sd_.end()) - sd_.begin());
            save_genome(out + "/best_prey.txt", prey[iq[bq]]);
            save_genome(out + "/best_pred.txt", pred[id[bd]]);
            if (FILE* fb = std::fopen((out + "/best_info.txt").c_str(), "w")) {
                const double n = TOP * REP;
                std::fprintf(fb, "gen %d\npartidas %d\nprey_density %.3f\nprey_survivors %.2f\n", gen, (int)n,
                             dq[bq] / n, vq[bq] / n);
                std::fclose(fb);
            }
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
            fix_pred_body(nd[i], true, (float)P.pred_speed);
        }
        prey.swap(np);
        pred.swap(nd);
        save_checkpoint(ck, gen + 1, rng, prey, pred);
        double mins = std::chrono::duration<double>(std::chrono::steady_clock::now() - t_start).count() / 60;
        if (max_minutes > 0 && mins >= max_minutes) {
            std::fprintf(stderr, "[%s] pausa en la generación %d tras %.1f min (se retoma con el mismo comando)\n",
                         out.c_str(), gen + 1, mins);
            std::fclose(f);
            return 3;
        }
    }
    std::fclose(f);
    std::filesystem::remove(ck);
    std::ofstream(out + "/done") << "ok\n";
    return 0;
}
