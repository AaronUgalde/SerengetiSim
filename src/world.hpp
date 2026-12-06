#pragma once
#include <array>
#include <memory>
#include <vector>

#include "agent.hpp"
#include "controller.hpp"
#include "params.hpp"
#include "rng.hpp"

class Logger;

// Regiones del mapa de pasto
enum Region { R_N = 0, R_E = 1, R_S = 2, R_W = 3, R_OASIS = 4, R_PLAIN = 5, NREG = 6 };
extern const char* REGION_NAMES[NREG];

// Contadores que se reinician en cada censo
struct Counters {
    long attacks = 0, kills = 0, fail_miss = 0, fail_confused = 0, fail_armor = 0;
    long births[2] = {0, 0};
    long deaths[2][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}};  // [kind][causa]
    long reinjected[2] = {0, 0};
};

struct ArchiveEntry {
    Genome g;
    int founder, gen;
};

class World {
public:
    explicit World(const Params& p);
    void step();
    // modo Olson: todas las presas = un genoma (clones), todos los depredadores = otro
    void set_genomes(const Genome& prey, const Genome& pred);

    int season() const { return (int)((t / P.season_len) % 4); }
    int region_at(float x, float y) const;
    float grass_at(float x, float y) const;
    int grass_index(float x, float y) const;
    float vmax(const Agent& a) const;
    int count(int kind) const;

    Params P;
    long t = 0;
    float L;
    Rng rng;
    std::unique_ptr<Controller> ctrl[2];
    std::vector<Agent> agents;
    int gn;           // celdas de pasto por lado
    float gcell;
    std::vector<float> grass;
    std::vector<uint8_t> region;
    float fert_uniform = 0;
    Counters cnt;
    Logger* log = nullptr;
    long total_reinjected[2] = {0, 0};

private:
    void spawn(int kind, Genome g, float x, float y, int parent, int gen, int founder, float E,
               bool immigrant, const char* why);
    void build_grid();
    void perceive(int i, Perception& p);
    int count_visible_prey_near(const Agent& pred, const Agent& target);
    void kill(Agent& a, int cause);
    void reinject();
    float fert(int reg, int s) const;
    float delta(float a, float b) const {
        float d = b - a;
        if (d > L * 0.5f) d -= L;
        else if (d < -L * 0.5f) d += L;
        return d;
    }

    int next_id = 1;
    Genome tmpl[2];
    std::vector<ArchiveEntry> archive[2];
    size_t archive_pos[2] = {0, 0};
    // cuadrícula espacial (counting sort)
    int an;
    float acell;
    std::vector<int> cell_start, cell_items, agent_cell;
    std::vector<int> order;
    std::vector<Action> actions;
    std::vector<int> targets;
    std::vector<Agent> newborns;
    std::vector<float> trace_buf;
};
