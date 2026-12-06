#pragma once
// Todos los parámetros del mundo. Se cargan de un .cfg (clave = valor) y se pueden
// sobrescribir con --set clave=valor. Unidades: distancia en "u", tiempo en ticks.
#include <string>

struct Params {
    // --- mundo y pasto ---
    double world = 2000;          // lado del toro
    double grass_cell = 20;       // lado de una celda de pasto
    double grass_max = 5;         // energía máxima por celda
    double regrow = 0.004;        // tasa de rebrote: dg = regrow*fert*(max-g)
    int patchy = 1;               // 1 = 4 pastizales + oasis + llanura; 0 = fertilidad uniforme (misma productividad media)
    double fert_plain = 0.06, fert_wet = 1.6, fert_dry = 0.24, fert_oasis = 0.8;
    double patch_dist = 0.3;      // distancia del centro a cada pastizal (fracción del mundo)
    double patch_radius = 0.15;   // radio de cada pastizal (fracción del mundo)
    double oasis_radius = 0.05;
    int season_len = 3000;        // ticks por temporada; la humedad rota N→E→S→O

    // --- corrida y registro ---
    long ticks = 200000;
    long seed = 1;
    int census_every = 200;
    int snapshot_every = 5000;    // posiciones + genes de todos (para tamaño de grupo y modelo nulo)
    int frames_every = 0;         // >0 graba frames.jsonl para el visor
    int neural_log_every = 0;     // >0 registra actividad neuronal de una muestra
    int neural_log_sample = 20;
    int olson = 0;                // 1 = modo réplica de Olson et al.: sin pasto, energía ni reproducción
    int log_genomes = 1;          // genomes.csv: genes de cada individuo al nacer
    int quiet = 0;

    // --- controlador: "boids" (fase 1) o "neural" (fase 2) ---
    std::string controller = "boids";
    std::string pred_controller = "";   // vacío = el mismo que controller
    std::string boids_mode = "sum";     // sum: todos los vectores se suman | priority: hambre > manada (presa)
    double prio_hunger = 0.6;           // fracción de emax bajo la cual la presa "tiene hambre"

    // --- depredación ---
    int confusion = 1;            // interruptor de la confusión del depredador (Olson 2013)
    double confusion_k = 1.0;     // p_enfoque = 1/(1 + k*(n-1)), n = presas visibles cerca del blanco
    double confusion_radius = 50;
    double armor_scale = 1.0;     // armadura efectiva = armor * tamaño_presa * armor_scale
    double bite_steepness = 8;    // p_vencer = sigmoide(steep*(tamaño_dep - armadura_efectiva))
    double attack_cooldown = 30;  // tiempo de manejo tras cada ataque
    double digest_time = 150;     // tras una presa el depredador no caza durante este tiempo (saciedad)
    int pred_retina = 0;          // 1 = depredador neural con retina binaria de 12 sectores (Olson), siempre a toda velocidad
    int pred_lock = 0;            // 1 = el depredador persigue a la misma presa mientras la vea
    double capture_prob = 0.3;    // probabilidad base de que un ataque conecte (la mayoría falla en la naturaleza)
    double attack_cost = 1.0;
    double pred_efficiency = 0.8;

    // --- poblaciones y reinyección ---
    int init_prey = 600, init_pred = 15;
    double prey_init_coh = 0.3, prey_init_align = 0.3;  // genes de manada de la plantilla de presa
    int min_prey = 30, min_pred = 6;
    std::string reinject = "evolved";   // none | template | evolved (rescate con genomas recientes)
    int archive_size = 256;
    int max_agents = 6000;

    // --- fisiología ---
    double prey_emax = 100, prey_basal = 0.025, prey_body = 40, prey_graze = 0.4;
    double prey_maturity = 1500, prey_maxage = 12000, prey_radius = 3;
    double pred_emax = 200, pred_basal = 0.08;
    double pred_maturity = 2500, pred_maxage = 20000, pred_radius = 4;
    double move_cost = 0.01, vision_cost = 0.0002, armor_cost = 0.02;
    double repro_reserve = 0.4;   // fracción de emax que el padre conserva al reproducirse
    double brood_time = 300;      // presa: ticks mínimos entre crías
    double pred_brood_time = 1000;
    double max_turn = 0.25;       // rad/tick
    double pred_max_turn = -1;    // >0: giro máximo propio del depredador

    // --- mutación ---
    double mut_rate = 0.15, mut_scale = 1.0;
    int nn_seed_brain = 1;        // 0 = la presa neural arranca con conexiones al azar (sin huida sembrada)
    double nn_mut_rate = 0.05, nn_mut_sigma = 0.3, nn_toggle_rate = 0.01;
};

bool set_param(Params& p, const std::string& key, const std::string& val);
bool load_params(Params& p, const std::string& path, std::string* err = nullptr);
std::string dump_params(const Params& p);
