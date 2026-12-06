#pragma once
// Controlador intercambiable: el mundo calcula la percepción y el controlador decide la acción.
// El mismo mundo puede correr con "boids" (genes simples) o "neural" (red evolutiva).
#include <memory>
#include <string>

#include "agent.hpp"
#include "params.hpp"
#include "rng.hpp"

struct Perception {
    // congéneres visibles (vectores relativos en el marco del mundo)
    int n_kin = 0;
    float kin_cx = 0, kin_cy = 0;   // centroide relativo
    float kin_hx = 0, kin_hy = 0;   // rumbo medio
    float near_kin_d = 1e9f, near_kin_x = 0, near_kin_y = 0;
    float sep_x = 0, sep_y = 0;     // repulsión acumulada (ya ponderada por cercanía)
    // enemigos: depredadores para la presa, presas para el depredador
    int n_enemy = 0, enemy_idx = -1;
    float enemy_d = 1e9f, enemy_x = 0, enemy_y = 0;
    // pasto: muestras a la izquierda, al frente, a la derecha y aquí
    float food_l = 0, food_c = 0, food_r = 0, food_here = 0;
    float food_vx = 0, food_vy = 0;  // gradiente aproximado
    float energy_frac = 0;
    unsigned retina = 0;      // bit k = hay enemigo visible en el sector k (12 sectores sobre el campo visual)
    unsigned retina_kin = 0;  // ídem para congéneres

};

struct Action {
    float turn = 0;      // -1..1 (fracción de max_turn)
    float throttle = 0;  // 0..1
    bool attack = false;
};

class Controller {
public:
    virtual ~Controller() = default;
    virtual const char* name() const = 0;
    virtual void init_brain(Genome&, int /*kind*/, Rng&, bool /*seeded*/ = true) const {}
    virtual void reset(Agent&) const {}
    // trace (opcional): recibe entradas, ocultas y salidas para el registro neuronal
    virtual Action decide(const Perception& p, Agent& a, const Params& P, Rng& rng,
                          float* trace) const = 0;
    virtual int trace_size() const { return 0; }
};

std::unique_ptr<Controller> make_controller(const std::string& name);
