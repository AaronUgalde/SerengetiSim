#pragma once
#include <vector>

#include "genome.hpp"

struct Agent {
    int id = 0;
    int kind = PREY;
    float x = 0, y = 0, h = 0, hx = 1, hy = 0;  // posición, rumbo y su vector unitario
    float speed = 0;
    float vfrac = 1;      // fracción de la velocidad máxima (prey_accel); arranca a tope
    long last_attack = -1000000;
    int target_id = -1;   // presa fijada (pred_lock)
    unsigned retina = 0;  // sectores con enemigo visible en el último paso (para el visor)
    unsigned retina_kin = 0;  // ídem con congéneres (para medir cuándo frena la presa)
    bool alive = true;
    Genome g;
    std::vector<float> hstate;  // estado oculto de la red (recurrente)
    std::vector<float> rprev;   // presa "rays" con ray_delta: cercanías del paso anterior
    float omega = 0;  // prey_mass / pred_mass: velocidad de giro real (rad/paso)
    int burst_t = 0, burst_cd = 0;
    float dh = 0;         // giro real del último paso (visible para los vecinos en la prueba de invasión)
    bool mutant = false;  // prueba de invasión: presa con la regla social puesta a mano  // prey_burst: pasos de arranque restantes y periodo refractario
};
