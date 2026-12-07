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
};
