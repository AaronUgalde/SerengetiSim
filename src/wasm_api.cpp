// API mínima para el visor en vivo (WebAssembly). Mismo motor que el binario nativo.
#include <cmath>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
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
static std::vector<float> g_agents, g_stats, g_brain;

// Decorador de solo lectura: delega todo en el controlador real y guarda la traza (entradas, ocultas,
// salidas) de la última decisión de cada agente, para que el visor muestre activaciones en vivo.
// No toca world.cpp ni cambia ninguna decisión: la traza es una copia de lo que el controlador ya calcula.
class TracingController : public Controller {
public:
    explicit TracingController(std::unique_ptr<Controller> c) : inner(std::move(c)) {}
    const char* name() const override { return inner->name(); }
    void init_brain(Genome& g, int kind, Rng& rng, bool seeded) const override { inner->init_brain(g, kind, rng, seeded); }
    void reset(Agent& a) const override { inner->reset(a); }
    int trace_size() const override { return inner->trace_size(); }
    Action decide(const Perception& p, Agent& a, const Params& P, Rng& rng, float* trace) const override {
        int n = inner->trace_size();
        if (n <= 0) return inner->decide(p, a, P, rng, trace);
        pred_d[a.id] = p.ray_pred_d;  // depredador visible más cercano (presa "rays"), para mostrar el reflejo
        auto& buf = traces[a.id];
        buf.resize(n);
        Action act = inner->decide(p, a, P, rng, buf.data());
        if (trace) std::copy(buf.begin(), buf.end(), trace);
        return act;
    }
    std::unique_ptr<Controller> inner;
    mutable std::unordered_map<int, std::vector<float>> traces;  // id de agente -> última traza
    mutable std::unordered_map<int, float> pred_d;               // id de agente -> distancia al depredador visible
};
static TracingController* g_tracer[2] = {nullptr, nullptr};

static void install_tracers() {
    for (int k = 0; k < 2; k++) {
        auto t = std::make_unique<TracingController>(std::move(g_world->ctrl[k]));
        g_tracer[k] = t.get();
        g_world->ctrl[k] = std::move(t);
    }
}

// Vuelve todos los parámetros a sus valores por defecto.
API void sim_reset_params() { g_params = Params{}; }

// Ajusta un parámetro antes de sim_init (p. ej. "confusion", "1"). Devuelve 1 si existe.
API int sim_set(const char* key, const char* val) { return set_param(g_params, key, val) ? 1 : 0; }

API int sim_init(int seed) {
    g_params.seed = seed;
    try {
        g_world = std::make_unique<World>(g_params);
    } catch (...) {
        g_tracer[0] = g_tracer[1] = nullptr;
        return 0;
    }
    install_tracers();
    return 1;
}

// Fija un gen en todos los agentes vivos de un tipo (las presas son clones).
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
    for (int i = 0; i < n; i++) {
        // solo se conserva la traza del último paso (los agentes muertos no se acumulan)
        if (i == n - 1)
            for (auto* t : g_tracer) if (t) t->traces.clear();
        g_world->step();
    }
}

API int sim_count() { return g_world ? (int)g_world->agents.size() : 0; }

// [x, y, rumbo, tipo, tamaño (siempre 1), semiángulo de visión, sectores de retina con enemigos (bits), id,
//  radio de visión, sectores de retina con congéneres (bits)] por agente (10 floats)
API float* sim_agents() {
    g_agents.clear();
    if (!g_world) return nullptr;
    for (auto& a : g_world->agents) {
        g_agents.insert(g_agents.end(),
                        {a.x, a.y, a.h, (float)a.kind, 1.f, a.g.b[G_VANGLE], (float)a.retina, (float)a.id, a.g.b[G_VRANGE],
                         (float)a.retina_kin});
    }
    return g_agents.data();
}

// Traza de la última decisión del agente i (índice en sim_agents): NI entradas, NH ocultas y NO salidas.
// Controlador neural: 16 + 8 + 3 (girar = tanh, acelerar = sigmoide, atacar = suma cruda; >0 ataca).
// Controlador retina: 25 + 8 + 1 (girar = tanh). Nulo si su controlador no es de red.
// Presa "rays": (1 + 2·ray_n [+ 2·ray_n con ray_delta]) + ray_nh + (2 [+ 1 con prey_burst]). Las entradas son lo que ve
// la red tras ruido y lesiones: cercanía 1 − d/alcance por sector (congéneres, luego depredador; luego sus cambios).
// sim_trace_size da el tamaño del controlador neural; el visor calcula el de cada controlador a partir de los parámetros.
API int sim_trace_size() { return nn::NI + nn::NH + nn::NO; }
API float* sim_trace(int i) {
    if (!g_world || i < 0 || i >= (int)g_world->agents.size()) return nullptr;
    const Agent& a = g_world->agents[i];
    auto* t = g_tracer[a.kind];
    if (!t) return nullptr;
    auto it = t->traces.find(a.id);
    if (it == t->traces.end() || (int)it->second.size() != t->trace_size()) return nullptr;
    return it->second.data();
}

// Cerebro del agente i: [nw, NG genes, nw pesos, nw máscaras (0/1)]. nw = 0 si no tiene red.
API float* sim_brain(int i) {
    g_brain.clear();
    if (!g_world || i < 0 || i >= (int)g_world->agents.size()) return nullptr;
    const Genome& g = g_world->agents[i].g;
    size_t nw = g.w.size() == g.on.size() ? g.w.size() : 0;
    g_brain.push_back((float)nw);
    g_brain.insert(g_brain.end(), g.b.begin(), g.b.end());
    g_brain.insert(g_brain.end(), g.w.begin(), g.w.begin() + nw);
    for (size_t k = 0; k < nw; k++) g_brain.push_back((float)g.on[k]);
    return g_brain.data();
}

// Estado de movimiento del agente i: [rapidez real, velocidad de giro real (rad/paso, solo con masa),
// pasos de arranque restantes, pasos de periodo refractario, fracción de velocidad pedida (prey_accel),
// distancia al depredador visible más cercano en su última percepción (presa "rays"; 1e9 = no lo ve, -1 = sin dato)].
API float* sim_extra(int i) {
    static float buf[6];
    if (!g_world || i < 0 || i >= (int)g_world->agents.size()) return nullptr;
    const Agent& a = g_world->agents[i];
    buf[0] = a.speed; buf[1] = a.omega; buf[2] = (float)a.burst_t; buf[3] = (float)a.burst_cd; buf[4] = a.vfrac;
    buf[5] = -1;
    if (auto* t = g_tracer[a.kind]) { auto it = t->pred_d.find(a.id); if (it != t->pred_d.end()) buf[5] = it->second; }
    return buf;
}

// [t, presas, depredadores, L, semiángulo medio del depredador, ataques, capturas, fallos por confusión]
API float* sim_stats() {
    g_stats.assign(8, 0.f);
    if (!g_world) return g_stats.data();
    World& w = *g_world;
    int n[2] = {0, 0};
    double va = 0;
    for (auto& a : w.agents) {
        n[a.kind]++;
        if (a.kind == PRED) va += a.g.b[G_VANGLE];
    }
    g_stats = {(float)w.t, (float)n[0], (float)n[1], w.L, n[1] ? (float)(va / n[1]) : 0.f,
               (float)w.cnt.attacks, (float)w.cnt.kills, (float)w.cnt.fail_confused};
    return g_stats.data();
}
