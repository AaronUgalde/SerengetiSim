// Evalúa un par de genomas guardados (best_prey.txt, best_pred.txt) en varias partidas y da la densidad media (vecinos a
// menos de 30), los supervivientes y la velocidad de la presa. Los parámetros van como pares clave valor tras los archivos.
//   build/eval prey.txt pred.txt [--reps 20] [clave valor ...]
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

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
    for (int i = 3; i + 1 < argc; i += 2) {
        if (!std::strcmp(argv[i], "--reps")) { R = std::atoi(argv[i + 1]); continue; }
        if (!set_param(P, argv[i], argv[i + 1])) { std::fprintf(stderr, "parámetro inválido: %s\n", argv[i]); return 2; }
    }
    Genome prey, pred;
    if (!load(argv[1], prey) || !load(argv[2], pred)) { std::fprintf(stderr, "no se pudo leer un genoma\n"); return 2; }
    double D = 0, Sv = 0, V = 0, Q = 0;
    long NV = 0;
    for (int r = 0; r < R; r++) {
        P.seed = 1000 + r;
        World w(P);
        w.set_genomes(prey, pred);
        double d = 0;
        int n = 0;
        for (int t = 0; t < 2000; t++) {
            w.step();
            for (auto& a : w.agents)
                if (a.kind == PREY) { double v = a.speed / a.g.b[G_SPEED]; V += v; Q += v == 0; NV++; }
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
        for (auto& a : w.agents) s += a.kind == PREY;
        Sv += s;
    }
    std::printf("densidad %.2f  supervivientes %.1f  velocidad %.2f  parada %.0f%%  (%d partidas)\n", D / R, Sv / R,
                NV ? V / NV : 0, NV ? 100 * Q / NV : 0, R);
}
