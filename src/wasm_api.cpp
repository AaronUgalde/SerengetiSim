// API mínima para el visor en vivo (WebAssembly). Mismo motor que el binario nativo, sin registro a disco.
#include <cmath>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "world.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define API extern "C" EMSCRIPTEN_KEEPALIVE
#else
#define API extern "C"
#endif

static Params g_params;
static std::unique_ptr<World> g_world;
static std::vector<float> g_agents, g_stats;

// Vuelve todos los parámetros a sus valores por defecto.
API void sim_reset_params() { g_params = Params{}; }

// Ajusta un parámetro antes de sim_init (p. ej. "confusion", "1"). Devuelve 1 si existe.
API int sim_set(const char* key, const char* val) { return set_param(g_params, key, val) ? 1 : 0; }

API int sim_init(int seed) {
    g_params.seed = seed;
    g_params.snapshot_every = 0;
    g_params.frames_every = 0;
    g_params.neural_log_every = 0;
    try {
        g_world = std::make_unique<World>(g_params);
    } catch (...) {
        return 0;
    }
    return 1;
}

// Fija un gen en todos los agentes vivos de un tipo (modo Olson: presas clonadas).
API void sim_set_gene(int kind, int gene, float value) {
    if (!g_world || gene < 0 || gene >= NG) return;
    for (auto& a : g_world->agents)
        if (a.kind == kind) a.g.b[gene] = value;
}

// Carga un genoma completo (formato de olson_main: genes, pesos, conexiones) en todos los agentes de un tipo.
API int sim_load_genome(int kind, const char* txt) {
    if (!g_world) return 0;
    std::istringstream in(txt);
    std::string l1, l2, l3;
    std::getline(in, l1); std::getline(in, l2); std::getline(in, l3);
    Genome g;
    std::istringstream s1(l1), s2(l2), s3(l3);
    for (int i = 0; i < NG; i++) s1 >> g.b[i];
    float w; int o;
    while (s2 >> w) g.w.push_back(w);
    while (s3 >> o) g.on.push_back((uint8_t)o);
    if (g.w.size() != g.on.size()) return 0;
    for (auto& a : g_world->agents)
        if (a.kind == kind) { a.g = g; a.hstate.clear(); }
    return 1;
}

API void sim_step(int n) {
    if (!g_world) return;
    for (int i = 0; i < n; i++) g_world->step();
}

API int sim_count() { return g_world ? (int)g_world->agents.size() : 0; }

// [x, y, rumbo, tipo, tamaño, semiángulo de visión, sectores de retina (bits)] por agente
API float* sim_agents() {
    g_agents.clear();
    if (!g_world) return nullptr;
    for (auto& a : g_world->agents) {
        g_agents.insert(g_agents.end(), {a.x, a.y, a.h, (float)a.kind, a.size, a.g.b[G_VANGLE], (float)a.retina});
    }
    return g_agents.data();
}

API int sim_grass_n() { return g_world ? g_world->gn : 0; }
API float* sim_grass() { return g_world ? g_world->grass.data() : nullptr; }

// [t, temporada, presas, depredadores, L, pasto_max, vangle_dep, armor_presa, coh_presa, align_presa,
//  speed_dep, reinyectados_dep]
API float* sim_stats() {
    g_stats.assign(12, 0.f);
    if (!g_world) return g_stats.data();
    World& w = *g_world;
    int n[2] = {0, 0};
    double va = 0, ar = 0, co = 0, al = 0, sp = 0;
    for (auto& a : w.agents) {
        n[a.kind]++;
        if (a.kind == PRED) { va += a.g.b[G_VANGLE]; sp += a.g.b[G_SPEED]; }
        else { ar += a.g.b[G_ARMOR]; co += a.g.b[G_COH]; al += a.g.b[G_ALIGN]; }
    }
    g_stats = {(float)w.t, (float)w.season(), (float)n[0], (float)n[1], w.L, (float)w.P.grass_max,
               n[1] ? (float)(va / n[1]) : 0.f, n[0] ? (float)(ar / n[0]) : 0.f, n[0] ? (float)(co / n[0]) : 0.f,
               n[0] ? (float)(al / n[0]) : 0.f, n[1] ? (float)(sp / n[1]) : 0.f, (float)w.total_reinjected[PRED]};
    return g_stats.data();
}
