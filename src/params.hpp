#pragma once
// Parámetros del modelo de Olson et al. 2013/2016. Se cargan de un .cfg (clave = valor) y se pueden
// sobrescribir con --set clave=valor. Unidades: distancia en "u", tiempo en pasos.
#include <string>

struct Params {
    // --- mundo ---
    double world = 512;           // lado del toro (o de la caja, con walls)
    int walls = 0;                // 1 = caja cerrada en vez de toro: la posición se recorta al borde (Olson 2013)
    double spawn_frac = 1;        // las presas arrancan en un cuadrado central de lado spawn_frac·world (Olson: 0.6 de 512)
    long seed = 1;
    int init_prey = 50, init_pred = 1;
    double prey_radius = 2, pred_radius = 2;  // alcance de captura = prey_radius + pred_radius + 1
    double max_turn = 0.1396;     // giro máximo por paso (rad); presa: 8°
    double pred_max_turn = 0.1047; // >0: giro máximo propio del depredador (6°); si no, usa max_turn

    // --- controladores: "boids", "neural" o "retina" ---
    std::string controller = "boids";
    std::string pred_controller = "";   // vacío = el mismo que controller
    double pred_speed = 3;        // velocidad del depredador en build/olson (la presa va a 1); Li et al. 2023 usan 1:1
    int pred_seed_brain = 1;      // 0 = el depredador neural con información exacta arranca con cerebro al azar, como el de retina
    int pred_const = 0;           // 1 = el depredador va siempre a toda velocidad e intenta capturar al contacto, sea cual
                                  // sea su controlador: así solo cambia la información (barrido giro × información)
    int pred_retina = 0;          // 1 = depredador neural con retina binaria de 12 sectores, siempre a toda velocidad
    int pred_lock = 0;            // 1 = el depredador persigue a la misma presa mientras la vea
    int prey_stop = 0;            // 1 = la presa "retina" tiene una 2.ª salida: moverse o quedarse quieta (Olson 2013)
    double prey_accel = 0;        // > 0: la 2.ª salida de la presa "retina" acelera o frena; es el cambio máximo de la
                                  // fracción de velocidad por paso (0.05 = 20 pasos de tope a parada). No con prey_stop.
    // --- presa "rays" (paper 2, oclusión visual): el campo visual se parte en ray_n sectores; cada sector da la cercanía
    //     del congénere y del depredador más próximos que lo ocupan (por su tamaño angular). Solo para la presa.
    int ray_n = 24;               // sectores (máximo 32)
    int ray_nh = 8;               // neuronas ocultas (recurrentes)
    int ray_occlusion = 1;        // 1 = en cada sector solo se ve el objeto más cercano (los cuerpos tapan); 0 = transparente
    double ray_pred_range = 0;    // > 0: la presa ve al depredador solo hasta esta distancia (a los congéneres, hasta su alcance)
    int ray_lesion = 0;           // lesión al evaluar: 1 = entradas de congéneres a 0, 2 = entradas de depredador a 0
    int ray_lesion_near = 0;      // lesión fina: entradas de congéneres a 0 solo con el depredador a < ray_lesion_dist y
                                  // 1 = sin verlo (¿la información del depredador oculto viene de los vecinos?), 2 = viéndolo (control)
    double ray_lesion_dist = 60;  // distancia de "depredador cerca" para ray_lesion_near (la misma que usa build/eval)

    // --- depredación ---
    int confusion = 1;            // interruptor de la confusión del depredador (Olson 2013)
    double confusion_k = 1.0;     // p_enfoque = 1/(1 + k*(A_NV-1)); k = 1 da P = 1/A_NV
    double confusion_radius = 30;
    double attack_cooldown = 10;  // tiempo de manipulación tras cada ataque
    double capture_prob = 1;      // probabilidad base de que un ataque conecte

    // --- mutación ---
    double mut_rate = 0.15, mut_scale = 1.0;
    int nn_seed_brain = 1;        // 0 = cerebro de la presa neural al azar (sin reflejo de huida sembrado)
    double nn_mut_rate = 0.05, nn_mut_sigma = 0.3, nn_toggle_rate = 0.01;
};

bool set_param(Params& p, const std::string& key, const std::string& val);
bool load_params(Params& p, const std::string& path, std::string* err = nullptr);
std::string dump_params(const Params& p);
