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
    int ray_lesion = 0;           // lesión al evaluar (bits): 1 = entradas de congéneres a 0, 2 = de depredador a 0,
                                  // 4 = solo el canal de cambio de congéneres, 8 = solo el canal de cambio del depredador,
                                  // 16 = solo el canal de rumbo de congéneres (ray_heading; el bit 1 también lo apaga)
    int ray_lesion_near = 0;      // lesión fina: entradas de congéneres a 0 solo con el depredador a < ray_lesion_dist y
                                  // 1 = sin verlo (¿la información del depredador oculto viene de los vecinos?), 2 = viéndolo (control)
    double ray_lesion_dist = 60;  // distancia de "depredador cerca" para ray_lesion_near (la misma que usa build/eval)
    // Extensiones del paper 2 (informe research_notes/informacion_social_oclusion.md §9); todas apagadas por defecto.
    double ray_fov = 0;           // > 0: campo visual de la presa "rays" en grados (360 = panorámico); 0 = el del genoma (180°)
    double ray_body = 0;          // > 0: radio visual de la presa para los rayos (opacidad del grupo); no cambia la captura
    // Diseño "estilo Klamser" (paper 2): huida fija y costo de velocidad; lo que evoluciona es la respuesta a los vecinos.
    double prey_reflex = 0;       // > 0: reflejo fijo de la presa "rays": si ve al depredador (tras oclusión y alcance) a menos
                                  // de esta distancia, gira a tope alejándose, va a tope y dispara el arranque (prey_burst)
    double prey_speed_cost = 0;   // > 0: el fitness de la presa resta esto × (velocidad/velocidad máxima)² por presa viva y paso
    // Prueba de invasión (solo para evaluar): una fracción de las presas son mutantes con una regla social puesta a mano.
    double inv_frac = 0;          // > 0: fracción de presas mutantes (las primeras en nacer)
    int inv_rule = 1;             // 0 = mutantes sin regla (control); 1 = copian el giro del vecino visible que más giró en el
                                  // paso anterior si supera inv_thresh; 2 = igual, pero solo si ellas mismas no ven al depredador;
                                  // 3 = si no ven al depredador y un vecino visible va a más de inv_speed (sobresalto), arrancan
                                  // (prey_burst) y giran hacia el rumbo de ese vecino
    double inv_speed = 1.3;       // velocidad relativa del vecino (velocidad/máxima) que cuenta como sobresalto (regla 3)
    double inv_thresh = 0.08;     // giro mínimo del vecino (rad/paso) que dispara la copia
    int ray_heading = 0;          // 1 = la presa "rays" ve además hacia dónde mira el congénere de cada sector: cercanía·cos y
                                  // cercanía·sin de su rumbo relativo al propio (postura visible, respeta la oclusión);
                                  // 2 = además cercanía·(velocidad/máxima) del congénere (se ve su arranque)
    int ray_delta = 0;            // 1 = la presa "rays" recibe además el cambio de cercanía por sector respecto al paso anterior
    double ray_pred_miss = 0;     // probabilidad por paso de no registrar al depredador (falso negativo, todas las entradas)
    double ray_pred_false = 0;    // probabilidad por paso de un depredador fantasma en un sector al azar (falsa alarma)
    double ray_pred_d50 = 0;      // > 0: detección propia dependiente de la distancia: cada paso, cada presa registra al
                                  // depredador visible más cercano (a distancia d) con P = 1/(1+(d/d50)^dexp); si falla,
                                  // no ve ningún sector de depredador (sorteo independiente por presa y por paso)
    double ray_pred_dexp = 2;     // exponente de esa curva (mayor = umbral más brusco)
    int pred_occlusion = 0;       // oclusión en la vista del depredador (bits): 1 = la confusión solo cuenta presas que
                                  // no tapa otra presa más cercana; 2 = con pred_lock, pierde la presa fijada si otra la tapa
    double prey_burst = 0;        // > 1: arranque rápido; 3.ª salida de la presa "rays": multiplica su velocidad por este factor
    int prey_burst_len = 5;       //     durante estos pasos
    int prey_burst_cd = 50;       //     y no puede repetirlo hasta pasados estos pasos (costo: periodo refractario)
    double prey_mass = 0;         // > 0: inercia de la presa; cada paso la velocidad de giro y la rapidez reales avanzan 1/m
    double pred_mass = 0;         //     hacia lo que pide el controlador (1 = sin inercia; m ≈ pasos de constante de tiempo)
    int pred_spawn_out = 0;       // 1 = el depredador nace en la esquina del toro (lejos del cuadrado central de las presas)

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
