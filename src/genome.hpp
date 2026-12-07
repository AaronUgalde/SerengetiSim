#pragma once
// Genoma = 14 genes de cuerpo y de conducta tipo boids + pesos y máscara de una red pequeña
// (solo con los controladores "neural" y "retina"). Los genes libre1..3 no tienen efecto: se conservan
// para mantener el formato de los genomas guardados y la secuencia aleatoria de las corridas publicadas.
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
    G_FREE1,     // sin efecto
    G_FREE2,     // sin efecto
    // conducta (Couzin/boids)
    G_COH,       // atracción al centro de vecinos
    G_ALIGN,     // alineación con vecinos
    G_SEP,       // repulsión de vecinos muy cercanos
    G_SEPDIST,   // distancia de repulsión
    G_FREE3,     // sin efecto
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
// Con prey_stop=1 la presa tiene una segunda salida (moverse ≥ 0 / quedarse quieta < 0). Sus pesos van al
// final del genoma para no alterar los de siempre: NH desde las ocultas y NI desde las entradas.
constexpr int W_STOP_H = NW, W_STOP_I = W_STOP_H + NH, NW_STOP = W_STOP_I + NI;
}  // namespace rn

struct Genome {
    std::array<float, NG> b{};
    std::vector<float> w;     // pesos (vacío con boids)
    std::vector<uint8_t> on;  // conexión activa: la topología crece/decrece por mutación
};

enum Kind { PREY = 0, PRED = 1 };

Genome template_genome(int kind);
void mutate(Genome& g, const Params& P, Rng& rng);
