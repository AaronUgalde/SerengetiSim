#pragma once
#include <vector>

#include "genome.hpp"

struct Agent {
    int id = 0, parent = -1, founder = 0, gen = 0;
    int kind = PREY;
    float x = 0, y = 0, h = 0, hx = 1, hy = 0;  // posición, rumbo y su vector unitario
    float speed = 0;
    float E = 0;          // energía
    float size = 0;       // fracción del tamaño adulto (0..1)
    int age = 0;
    long born = 0, last_repro = -1000000, last_attack = -1000000, last_kill = -1000000;
    int kills = 0, children = 0;
    int target_id = -1;   // presa fijada (pred_lock)
    unsigned retina = 0;  // sectores con enemigo visible en el último paso (para el visor)
    bool alive = true, fed = false, immigrant = false;
    // exposición acumulada (para análisis de selección): vecinos vistos, ticks viendo enemigo, ingesta
    double sum_kin = 0, sum_enemy = 0, sum_intake = 0;
    int obs = 0;
    int dead_cause = 0;   // 0 vivo, 1 hambre, 2 depredación, 3 vejez
    Genome g;
    std::vector<float> hstate;  // estado oculto de la red (recurrente)
};
