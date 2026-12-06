#include "genome.hpp"

#include <algorithm>

#include "params.hpp"

const GeneInfo GENES[NG] = {
    {"vrange", 10, 150, 6},     {"vangle", 0.2f, 3.14159f, 0.12f}, {"speed", 0.3f, 4, 0.1f},
    {"birth", 0.05f, 0.8f, 0.03f}, {"armor", 0, 1, 0.04f},      {"coh", -2, 3, 0.15f},
    {"align", -2, 3, 0.15f},    {"sep", 0, 4, 0.15f},              {"sepdist", 1, 30, 1.5f},
    {"food", 0, 3, 0.15f},      {"fleedist", 0, 150, 6},           {"flee", 0, 5, 0.25f},
    {"chase", 0, 5, 0.25f},     {"cruise", 0.05f, 1, 0.04f},
};

namespace nn {
const char* INPUT_NAMES[NI] = {"bias",     "n_kin",      "kin_sin",   "kin_cos",
                               "kin_dist", "kin_align",  "near_dist", "near_sin",
                               "enemy",    "enemy_sin",  "enemy_cos", "enemy_dist",
                               "food_lr",  "food_here",  "energy",    "n_enemy"};
}

Genome template_genome(int kind) {
    Genome g;
    auto& b = g.b;
    if (kind == PREY) {
        b[G_VRANGE] = 50; b[G_VANGLE] = 2.0f; b[G_SPEED] = 1.6f; b[G_BIRTH] = 0.25f; b[G_ARMOR] = 0.3f;
        b[G_COH] = 0.3f; b[G_ALIGN] = 0.3f; b[G_SEP] = 1.0f; b[G_SEPDIST] = 6;
        b[G_FOOD] = 1.0f; b[G_FLEEDIST] = 30; b[G_FLEE] = 2.0f; b[G_CHASE] = 0; b[G_CRUISE] = 0.4f;
    } else {
        b[G_VRANGE] = 80; b[G_VANGLE] = 1.2f; b[G_SPEED] = 2.0f; b[G_BIRTH] = 0.3f; b[G_ARMOR] = 0.1f;
        b[G_COH] = 0.1f; b[G_ALIGN] = 0.1f; b[G_SEP] = 0.5f; b[G_SEPDIST] = 10;
        b[G_FOOD] = 0; b[G_FLEEDIST] = 0; b[G_FLEE] = 0; b[G_CHASE] = 2.0f; b[G_CRUISE] = 0.5f;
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
