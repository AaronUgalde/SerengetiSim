#pragma once
// Genoma = genes de cuerpo y de conducta tipo boids (siempre presentes, evolucionan en ambas fases)
// + pesos y máscara de una red neuronal pequeña (solo cuando el controlador es "neural").
#include <array>
#include <cstdint>
#include <vector>

#include "rng.hpp"

struct Params;

enum Gene {
    // cuerpo
    G_VRANGE,    // radio de visión
    G_VANGLE,    // semiángulo de visión (rad); π = visión panorámica completa
    G_SPEED,     // velocidad máxima
    G_BIRTH,     // energía de la cría como fracción de emax (tamaño al nacer)
    G_ARMOR,     // armadura 0..1 (cuesta energía y velocidad)
    // conducta fase 1 (Couzin/boids)
    G_COH,       // atracción al centro de vecinos
    G_ALIGN,     // alineación con vecinos
    G_SEP,       // repulsión de vecinos muy cercanos
    G_SEPDIST,   // distancia de repulsión
    G_FOOD,      // atracción al pasto (presa)
    G_FLEEDIST,  // distancia de huida (presa)
    G_FLEE,      // fuerza de huida (presa)
    G_CHASE,     // fuerza de persecución (depredador)
    G_CRUISE,    // fracción de velocidad máxima en crucero
    NG
};

struct GeneInfo {
    const char* name;
    float lo, hi, step;  // límites y desviación de la mutación
};
extern const GeneInfo GENES[NG];

namespace nn {
// Entradas, ocultas (recurrentes) y salidas: girar, acelerar, atacar.
constexpr int NI = 16, NH = 8, NO = 3;
constexpr int W_IH = 0;
constexpr int W_HH = W_IH + NI * NH;
constexpr int W_HO = W_HH + NH * NH;
constexpr int W_IO = W_HO + NH * NO;
constexpr int NW = W_IO + NI * NO;
extern const char* INPUT_NAMES[NI];
}  // namespace nn

namespace rn {
// Controlador "retina" (Olson et al. 2013): solo ve sectores binarios, velocidad constante, una salida (girar).
// Entradas: sesgo + 12 sectores con congéneres + 12 sectores con enemigos.
constexpr int NS = 12, NI = 1 + 2 * NS, NH = 8, NO = 1;
constexpr int W_IH = 0;
constexpr int W_HH = W_IH + NI * NH;
constexpr int W_HO = W_HH + NH * NH;
constexpr int W_IO = W_HO + NH * NO;
constexpr int NW = W_IO + NI * NO;
}  // namespace rn

struct Genome {
    std::array<float, NG> b{};
    std::vector<float> w;     // pesos (vacío con boids)
    std::vector<uint8_t> on;  // conexión activa: la topología crece/decrece por mutación
};

enum Kind { PREY = 0, PRED = 1 };

Genome template_genome(int kind);
void mutate(Genome& g, const Params& P, Rng& rng);
