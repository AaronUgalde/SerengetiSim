#pragma once
// Controlador intercambiable: el mundo calcula la percepción y el controlador decide la acción.
// "boids" (pesos genéticos de reglas de manada), "neural" (red recurrente) o "retina" (Olson 2013).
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
    unsigned retina = 0;      // bit k = hay enemigo visible en el sector k (12 sectores sobre el campo visual)
    unsigned retina_kin = 0;  // ídem para congéneres
    // presa "rays": distancia al congénere y al depredador más cercanos de cada sector (> alcance = nada).
    // Solo se llenan con el controlador "rays".
    static constexpr int RAYMAX = 64;
    float ray_kin[RAYMAX], ray_pred[RAYMAX];
    float ray_kin_hc[RAYMAX], ray_kin_hs[RAYMAX];
    float ray_kin_dh[RAYMAX];  // giro del último paso del congénere del sector (prueba de invasión)
    float ray_kin_sp[RAYMAX];  // velocidad relativa (velocidad/máxima) del congénere del sector
    float ray_pred_d = 1e9f, ray_pred_ang = 0;  // depredador visible más cercano (tras oclusión y alcance): distancia y ángulo  // rumbo del congénere del sector relativo al propio (cos, sin)
    float pred_true_d = 1e9f;  // presa "rays": distancia al depredador más cercano dentro del alcance, lo vea o no
};

struct Action {
    float turn = 0;      // -1..1 (fracción de max_turn)
    float throttle = 0;  // 0..1
    bool attack = false;
    bool burst = false;  // presa "rays" con prey_burst: pide un arranque rápido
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

std::unique_ptr<Controller> make_controller(const std::string& name, const Params& P);
