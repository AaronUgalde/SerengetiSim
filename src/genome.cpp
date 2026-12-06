#include "genome.hpp"

#include <algorithm>

#include "params.hpp"

const GeneInfo GENES[NG] = {
    {"vrange", 10, 150, 6},     {"vangle", 0.2f, 3.14159f, 0.12f}, {"speed", 0.3f, 4, 0.1f},
    {"libre1", 0.05f, 0.8f, 0.03f}, {"libre2", 0, 1, 0.04f},      {"coh", -2, 3, 0.15f},
    {"align", -2, 3, 0.15f},    {"sep", 0, 4, 0.15f},              {"sepdist", 1, 30, 1.5f},
    {"libre3", 0, 3, 0.15f},      {"fleedist", 0, 150, 6},           {"flee", 0, 5, 0.25f},
    {"chase", 0, 5, 0.25f},     {"cruise", 0.05f, 1, 0.04f},
};

namespace nn {
const char* INPUT_NAMES[NI] = {"bias",     "n_kin",      "kin_sin",   "kin_cos",
                               "kin_dist", "kin_align",  "near_dist", "near_sin",
                               "enemy",    "enemy_sin",  "enemy_cos", "enemy_dist",
                               "nulo1",    "nulo2",      "const",     "n_enemy"};
}

// Cuerpos de Olson et al.: presa con visión de 180° y alcance 100, velocidad 1; depredador 3 veces
// más rápido, alcance 200. La conducta de partida da igual: olson_main la sortea o la carga de un genoma.
Genome template_genome(int kind) {
    Genome g;
    auto& b = g.b;
    if (kind == PREY) {
        b[G_VRANGE] = 100; b[G_VANGLE] = 1.5707963f; b[G_SPEED] = 1; b[G_FREE1] = 0.5f; b[G_FREE2] = 0;
        b[G_COH] = 0.3f; b[G_ALIGN] = 0.3f; b[G_SEP] = 1.0f; b[G_SEPDIST] = 6;
        b[G_FREE3] = 0; b[G_FLEEDIST] = 30; b[G_FLEE] = 2.0f; b[G_CHASE] = 0; b[G_CRUISE] = 0.4f;
    } else {
        b[G_VRANGE] = 200; b[G_VANGLE] = 1.5707963f; b[G_SPEED] = 3; b[G_FREE1] = 0.5f; b[G_FREE2] = 0;
        b[G_COH] = 0; b[G_ALIGN] = 0; b[G_SEP] = 0; b[G_SEPDIST] = 10;
        b[G_FREE3] = 0; b[G_FLEEDIST] = 0; b[G_FLEE] = 0; b[G_CHASE] = 3; b[G_CRUISE] = 1;
    }
    return g;
}

void mutate(Genome& g, const Params& P, Rng& rng) {
    for (int i = 0; i < NG; i++) {
        if (rng.uni() < P.mut_rate) {
            g.b[i] += (float)(rng.normal() * GENES[i].step * P.mut_scale);
            g.b[i] = std::clamp(g.b[i], GENES[i].lo, GENES[i].hi);
        }
    }
    for (size_t k = 0; k < g.w.size(); k++) {
        if (rng.uni() < P.nn_mut_rate) g.w[k] += (float)(rng.normal() * P.nn_mut_sigma);
        g.w[k] = std::clamp(g.w[k], -8.f, 8.f);
        if (rng.uni() < P.nn_toggle_rate) g.on[k] ^= 1;
    }
}
