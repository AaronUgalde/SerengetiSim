#pragma once
#include <memory>
#include <vector>

#include "agent.hpp"
#include "controller.hpp"
#include "params.hpp"
#include "rng.hpp"

// Contadores acumulados de ataques
struct Counters {
    long attacks = 0, kills = 0, fail_miss = 0, fail_confused = 0, fail_hold = 0;
    double victim_nb = 0, pop_nb = 0;  // Σ sobre capturas: vecinos (< 30) de la víctima y media de todas las presas
};

// Una evaluación del modelo de Olson: presas y depredadores en un toro, sin nacimientos.
// Las presas solo mueren por depredación.
class World {
public:
    explicit World(const Params& p);
    void step();
    // todas las presas = un genoma (clones), todos los depredadores = otro
    void set_genomes(const Genome& prey, const Genome& pred);
    int count(int kind) const;

    Params P;
    long t = 0;
    float L;
    Rng rng;
    std::unique_ptr<Controller> ctrl[2];
    std::vector<Agent> agents;
    Counters cnt;

private:
    void spawn(int kind, const Genome& g, float x, float y);
    void build_grid();
    void perceive(int i, Perception& p);
    int count_visible_prey_near(const Agent& pred, const Agent& target);
    bool occluded_from(const Agent& pred, const Agent& o) const;
    int prey_neighbors(const Agent& p) const;
    float delta(float a, float b) const {
        float d = b - a;
        if (walls) return d;
        if (d > L * 0.5f) d -= L;
        else if (d < -L * 0.5f) d += L;
        return d;
    }

    bool walls = false;
    bool rays = false;  // la presa usa el controlador "rays" (sectores con oclusión)
    float place(float v) const;  // envuelve (toro) o recorta (caja) una coordenada
    int next_id = 1;
    Genome tmpl[2];
    // cuadrícula espacial (counting sort)
    int an;
    float acell;
    std::vector<int> cell_start, cell_items, agent_cell;
    std::vector<int> order;
    std::vector<Action> actions;
    std::vector<int> targets;
};
