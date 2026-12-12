# Estado del proyecto y traspaso de contexto

Actualizado el 2026-12-08. Este documento basta para retomar el proyecto en otro chat: léelo primero y después
[RESULTADOS.md](RESULTADOS.md), [LITERATURA.md](LITERATURA.md) y el informe
[reports/Maniobrabilidad del depredador y enjambres.md](reports/Maniobrabilidad%20del%20depredador%20y%20enjambres.md).

---

## 1. Qué es

**SwarmConfusion** replica y extiende Olson et al. 2013/2016 con un motor propio: estudia si la **confusión del depredador** hace evolucionar enjambres en las presas y cuándo es *necesaria*.

- **Repo:** https://github.com/AaronUgalde/SwarmConfusion (público, rama `main`; la URL vieja SerengetiSim redirige).
- **Carpeta local:** `/Users/huron/proyects/SwarmConfusion`.
- **Motor:** C++17 determinista (RNG xoshiro256**). Compila a nativo (`build/olson`, `build/eval`) y a WebAssembly (`viewer/sim.js` y `viewer/sim.wasm`).
- **Análisis:** Python con la biblioteca estándar únicamente (sin numpy).
- **Objetivo actual: paper 1 para ALIFE 2027** (Praga, 19–23 de julio de 2027; convocatoria publicada el 10 dic 2026: full papers ≤ 8 páginas sin referencias, **doble ciego**, plazo **21 feb 2027 AoE**; propuesta consensuada en `research_notes/propuesta_alife2027.md`). Pregunta: **¿es necesaria la confusión para que evolucione el enjambre?** Respuesta: depende de la información y del giro del depredador (sección 5). Ver el plan en la sección 9.
- **Después: paper 2 (oclusión visual),** decidido con el usuario el 2026-12-07; ver la sección 10.

## 2. Preferencias del usuario (respetarlas)

- Conversación, documentos y la interfaz en **español**.
- **Sin coautoría ni atribución** a Claude en commits o PRs.
- El usuario aprueba los pasos grandes ("Sí, lánzalo"). Los commits y los push a `main` los hago yo después de revisar.
- Le gusta ver los resultados en el visor y recibir explicaciones detalladas cuando las pide.
- Genaro Juárez Martínez (ESCOM-IPN) es su sinodal: contacto natural para revisar el borrador y quizá coautor.

## 3. Estructura y comandos

```
src/                motor: rng, params (registro R(x)), genome, agent, controller, world
src/olson_main.cpp  build/olson: algoritmo genético de Olson
src/eval_main.cpp   build/eval: evalúa un par de genomas guardados en varias partidas
src/wasm_api.cpp    API del visor
configs/            olson.cfg (parámetros de Olson; son también los valores por defecto)
experiments/        diseños JSON
scripts/            run_olson.py, gh_matrix.py, gh_fetch.sh, regresion.sh, tabla_enjambres.py, elegir_genomas.py
CLAUDE.md           reglas para Claude; .claude/skills/ = procedimientos (lanzar, bajar, regresión, visor, tutor)
APRENDIZAJE.md      bitácora de aprendizaje del usuario (skill tutor)
viewer/index.html   visor (un solo archivo, sin dependencias); viewer/genomes/*.txt = cerebros evolucionados
runs/               resultados (no están en git)
RESULTADOS.md       bitácora de todos los experimentos
LITERATURA.md       revisión de literatura breve (Olson y Li con cifras verificadas)
reports/, research_notes/   revisión de literatura amplia (4 frentes + informe)
```

**Compilar y correr:**

```bash
make                       # build/olson y build/eval. NO correrlo si hay corridas locales usando build/olson (ver §8)
make wasm                  # visor (requiere em++)
make serve                 # visor en http://localhost:8790 (en la app: launch config "swarmconfusion-viewer")
python3 scripts/run_olson.py experiments/olson2013_retina.json --jobs 9     # local
python3 scripts/run_olson.py <diseño> --conditions a,b --seeds 1-4 --no-summary
python3 scripts/run_olson.py <diseño> --summary-only
build/eval prey.txt pred.txt --reps 20 controller retina confusion 1 ...  # densidad y supervivientes de un par de genomas
```

**GitHub Actions** (`.github/workflows/olson.yml`): el usuario ya tiene `gh` instalado y con sesión iniciada.

```bash
gh workflow run olson.yml -f designs=experiments/a.json -f seeds_per_job=4
gh run download <id> -D runs/gh_x/<id> -n resultados      # el artefacto "resultados" trae todo
```

- Cada trabajo tiene 4 núcleos y corre una condición × un bloque de semillas (`seeds_per_job=4` usa los 4 núcleos). Hay hasta **20 trabajos a la vez por cuenta** (no por repo: los forks no suman), y cada uno tiene un límite de **6 h** de ejecución (la cola no cuenta). Con GitHub Pro (gratis con el Student Developer Pack, que el usuario puede pedir con su credencial del IPN) serían 40.
- Una corrida de 1200 generaciones con población 60 tarda ~2–2.5 h; un trabajo de 4 semillas, lo mismo.
- **Corridas largas: etapas encadenadas.** `build/olson` guarda `checkpoint.bin` cada generación (escritura atómica) y con `--max-minutes 320` se pausa con código 3. Cada trabajo sube su parte (`part-<diseño>-<cond>-<semillas>`) aunque no haya terminado. El trabajo `summary` cuenta las corridas sin `done` y, si quedan y los trabajos no fallaron, relanza el workflow con `continue_run=<id>` y `stage+1` (tope de 30 etapas); cada trabajo de la etapa nueva baja su propia parte y retoma. El resultado es idéntico bit a bit al de una corrida sin cortes (probado con 25 pausas, con `kill -9` y con una cadena de 5 etapas en GitHub).
- **Diseños ampliables:** `first_seed` agrega réplicas con el mismo `name` (los resultados caen en la misma carpeta). El resumen toma todas las carpetas `seedN`.
- **Plataformas:** los resultados de la Mac no coinciden bit a bit con los de Linux x86 (la libm es distinta), ni ia-lab con GitHub (otras versiones de g++ y glibc). La equivalencia entre plataformas es estadística; las regresiones bit a bit se hacen en la misma máquina.
- `gh run watch` se cortó antes de tiempo; mejor consultar `gh run view <id> --json status`.

## 4. Modelo: lo esencial

### Base (`configs/olson.cfg`)

- **Mundo:** toro de 512 × 512, 50 presas clonadas de un solo genoma y 1 depredador 3 veces más rápido, durante 2000 pasos.
- **Giro máximo por paso:** presa 8°, depredador 6° (`max_turn`, `pred_max_turn`, en radianes).
- **Captura:** al contacto (menos de 5 unidades), con manipulación de 10 pasos. El blanco tiene que estar en el campo visual del depredador. Si `confusion=1`, la captura tiene probabilidad **1/A_NV**: A_NV es el número de presas visibles para el depredador a menos de 30 del blanco (incluido el blanco).
- **Aptitud:** la de la presa es Σ presas vivas en cada paso; la del depredador, Σ presas muertas.
- **Evolución:** algoritmo generacional con población 60, selección por ruleta (proporcional a la aptitud, como Olson) y reproducción asexual con mutación (genes del cuerpo 0.15; pesos 0.05 con σ = 0.3; conexiones se encienden o apagan con 0.01).
- **Cuerpos fijos** (`fix_prey_body`, `fix_pred_body`), salvo `--evolve-pred-angle 1` (Olson 2016).
- **Guardado:** `olson.csv` (una fila por generación); cada 100 generaciones y al final, `best_prey.txt` y `best_pred.txt` del **torneo** (las 5 presas y 5 depredadores con más aptitud, todos contra todos, 2 partidas por pareja; no toca el RNG de la evolución) y `best_info.txt` con la densidad y los supervivientes de la presa elegida. Antes se guardaba la de más aptitud en una sola partida, que tenía mucho ruido.

### Opciones (todas apagadas por defecto; con ellas apagadas las corridas viejas salen idénticas bit a bit)

| opción | qué hace |
|---|---|
| `prey_stop=1` | la presa `retina` tiene una 2.ª salida: moverse o quedarse quieta (33 pesos al final del genoma) |
| `prey_accel=A` | esa 2.ª salida es una aceleración: la fracción de velocidad cambia como mucho A por paso (0.05 en los experimentos) |
| `walls=1`, `world=500` | caja cerrada en vez de toro: la posición se recorta al borde (como `applyBoundary` de Olson) |
| `spawn_frac=f` | las presas arrancan en un cuadrado central de lado f·world (Olson: 0.6) |
| `pred_const=1` | el depredador va siempre a tope e intenta capturar al contacto, sea cual sea su controlador |
| `pred_seed_brain=0` | el depredador `neural` con información exacta arranca con cerebro al azar (si no, con un reflejo de persecución) |
| `pred_speed=v` | velocidad del depredador (3 por defecto; la presa va a 1) |

### Controladores (`controller=`, `pred_controller=`)

| Nombre | Entradas | Salidas | Notas |
|---|---|---|---|
| `boids` | percepción procesada | rumbo deseado | genes coh/align/sep/flee/chase/cruise; el depredador persigue a la presa más cercana con **posición exacta** ("perseguidor fijo") |
| `neural` | 16 procesadas: centroide, vecino, enemigo (dirección y distancia), n.º de enemigos | girar, acelerar, atacar | red recurrente de 8 ocultas, 264 pesos más máscara ("depredador exacto" en el barrido) |
| `neural` + `pred_retina=1` | depredador: sesgo + 12 bits de retina | girar (velocidad 1, ataca siempre) | "depredador con retina" del barrido |
| `retina` | sesgo + 12 sectores con congéneres + 12 con enemigos = 25 | girar | velocidad constante, la **réplica fiel de Olson 2013**; 297 pesos (330 con `prey_stop` o `prey_accel`) |

- **Retina:** 12 sectores sobre el campo visual; cada sector vale 1 si hay al menos un agente de ese tipo visible (`World::perceive`).
- **Formato de genoma:** línea 1, los 14 genes; línea 2, los pesos; línea 3, la máscara 0/1. Los genes `libre*` no tienen efecto: se conservan para reproducir genomas y corridas viejas.
- **Métricas extra de `olson.csv`:** `prey_still`, `cap_victim_nb` / `cap_pop_nb` (vecinos de la víctima al capturarla frente a la media de la población: < 1 = se captura a las aisladas), `prey_speed`, `speed_alone`, `speed_group`, `prey_wall`.

### Diferencias con el código de Olson (leído en adamilab/eos, `abeeda/tGame.cpp` y `main.cpp`)

- Su arena es una **caja cerrada** (posición recortada a ±250) y sus presas **arrancan en el 60 % central**; nosotros usamos toro y arranque uniforme salvo con `walls`/`spawn_frac`.
- Selección: elige al padre con probabilidad f/f_max (equivale a la ruleta); población 100; mutación por sitio 0.005 con duplicaciones y borrados (Markov networks).
- Su depredador arranca de `work/startPredator.genome` (preevolucionado) y coevoluciona; el nuestro arranca al azar.
- Su densidad se mide en la **línea de descendencia** (un ancestro por generación con su depredador); la nuestra es la media de la población.
- Ataca a la primera presa por índice que esté en rango y en su campo visual; no mata si quedan 2 presas o menos.

## 5. Resultados principales (detalle en RESULTADOS.md)

**Réplicas de Olson** (densidad = presas a menos de 30; supervivientes de 50; último 10 % de generaciones):

| Experimento | Densidad sin / con confusión | Supervivientes sin / con | Enjambres (densidad ≥ 5) |
|---|---|---|---|
| Olson 2013 (paper, 180 réplicas) | 0.69 / 12.48 | 25.5 / 34.7 | 0 % / 70 % cohesivos |
| `olson2013_retina`: toro, arranque uniforme (20 × 1200) | 0.82 / 4.73 | 26.4 / 32.5 | 0/20 / 8/20 |
| `olson2013_stop`: presa que se para (40 × 1200) | 0.80 / 3.10 | 22.2 / 29.0 | 0/40 / 6/40 |
| `olson2013_accel`: presa que acelera o frena (20 × 1200) | 0.88 / 4.10 | 24.6 / 31.5 | 0/20 / 6/20 |
| `olson_paredes`: toro, arranque central (10 × 1200) | 0.76 / **10.8** | 25.4 / 33.1 | 0/10 / 7/10 |
| `olson_paredes`: paredes, arranque uniforme | **4.02** / 7.36 | 22.3 / 34.4 | 2/10 / 9/10 |
| `olson_paredes`: paredes + arranque central (como Olson) | 1.79 / **17.1** | 16.1 / 35.1 | 1/10 / 10/10 |
| `olson2016_angulo`: ángulo del depredador coevoluciona (20 × 1200) | 0.91 / 1.69 | 25.3 / 28.3 | 0/20 / 0/20 |

- **La brecha con Olson está explicada:** con su arena (paredes + arranque central) la densidad llega a 17.1. El factor principal es el **arranque central** (en el toro sube de 4.7 a 10.8): las presas que nacen juntas solo tienen que no dispersarse.
- **Las paredes agrupan sin confusión:** con cerebros al azar la presa pasa el 85 % del tiempo pegada a la pared; sin confusión la densidad sigue en 4.0 al final. Es un artefacto de la caja de Olson que en el toro no existe.
- **Cómo se mueve la presa no cambia la conclusión:** con velocidad constante, parada instantánea o aceleración, sin confusión no hay enjambre en el toro. Pararse de golpe es una trampa evolutiva (densidad 3.1); frenar poco a poco atrapa menos.
- **Olson 2016:** el ángulo del depredador baja a 84° con confusión y el enjambre se erosiona (primera mitad del ciclo).

**Experimento central: `barrido_giro_info`** (presa retina de velocidad constante, toro con arranque central, `pred_const=1`; 12 réplicas por celda, 30 en las celdas clave y 20 en las fronteras, 762 corridas). Réplicas con enjambre (densidad ≥ 5):

| giro del depredador | retina sin / con conf. | exacta sin / con conf. | fija sin / con conf. |
|---|---|---|---|
| 3° | 0/12 / **12/12** | **29/30** / 12/12 | **12/12** / 12/12 |
| 6° | 0/30 / **24/30** | **29/30** / 12/12 | **12/12** / 12/12 |
| 8° | 0/20 / **15/20** | **18/20** / 20/20 | — |
| 10° | 0/20 / 6/20 | 7/20 / **20/20** | — |
| 12° | 0/12 / 6/30 | 1/30 / **12/12** | **12/12** / 12/12 |
| 24° | 0/12 / 0/12 | 0/30 / **12/12** | **30/30** / 12/12 |
| 36° | — | — | **18/20** / 20/20 |
| 45° | — | — | 0/20 / **20/20** |
| 57° | 0/12 / 0/12 | 0/12 / **12/12** | 0/30 / **12/12** |

- **La necesidad de la confusión depende de la información y del giro:** con información exacta y giro lento, el enjambre evoluciona **sin** confusión; con giro rápido, sin confusión el depredador casi extermina a la presa y la confusión se vuelve necesaria. La frontera se corre con la calidad de la persecución (exacta aprendida: cerca de 10°; fija: entre 36° y 45°).
- **Con retina, la confusión es necesaria siempre, pero deja de bastar si el depredador es ágil:** el enjambre cae de 80 % a 6° a 20–30 % a 10–12° y desaparece a 24° (se forma y se erosiona).
- **Con información exacta, la confusión siempre basta.**
- **Li et al. 2023: no se reconcilia (`reconciliar_li`, GitHub 47992722334, 2026-12-08).** Su depredador ve posiciones exactas y gira 2.9° por paso, pero va a la misma velocidad que la presa y ambos giran igual. Con depredador exacto a 3°, sin confusión:
  - **por velocidad:** v1 0/20, v1,5 0/20, v2 2/20, v3 29/30;
  - **con giro simétrico** (presa a 3°) a v3: 2/20;
  - **con 3 depredadores** a v1: 0/20.

  La **presión de depredación no lo explica:** a v1,5 sobreviven 24.6 presas (menos que a v3, 26.8) y no hay enjambre. Sin confusión, el enjambre exige un depredador mucho más rápido **y** una presa que gire más que él, y las dos condiciones de Li caen fuera. Con confusión basta v1,5 (20/20), y a v3 con giro simétrico sigue en 18/20. El enjambre de Li sin confusión debe venir de lo que no reproducimos (RL, recompensa, percepción): es una diferencia abierta para el paper.
- **Mecanismo (prueba de cruce y registro de ataques, local, 2026-12-08; detalle en RESULTADOS.md):** 51 presas medianas contra el depredador "sin confusión" de cada celda, 20 partidas, sin confusión.
  - **Cuánto paga agruparse:** con información exacta, el cambio de signo de lo que paga agruparse (supervivientes de las agrupadas menos los de las dispersas) **coincide con la frontera evolutiva**. Exacta: +18 a 3°, +9 a 6°, +2.5 a 8°, 0 a 10°. Fija: +10 a 24°, +3.6 a 36°, +0.5 a 45°.
  - **Por qué:** contra presas agrupadas solo el 21–36 % de los acercamientos (a menos de 10) termina en captura; contra dispersas, el 64–95 %. Son pasadas de largo, con 2–9 cambios de blanco por captura.
  - **El papel del giro:** no cambia esa eficacia, cambia cuántas veces vuelve a intentarlo el depredador. Exacta: 64 acercamientos por partida a 3°, 156 a 6°. Con giro rápido le sobran intentos y la pasada de largo ya no protege.
  - **El fijo:** vuelve a acercarse menos que el exacto aprendido con el mismo giro (93 frente a 156 a 6°), y por eso su frontera está más lejos.
  - **Dónde caen las capturas:** en presas solas o de borde (83–90 %).
  - **Retina sin confusión:** agruparse no paga de forma consistente, y las dispersas sobreviven unas 25 de 50.
  - **Tentativo:** que la pasada de largo venga del cambio de blanco (falta un control con `pred_lock=1`) y que el aprendido recupere mejor la persecución (falta verlo en trayectorias).
- **El mapa está convergido a 1200 generaciones (`frontera_larga`, GitHub 47993320238, 3000 generaciones).** Exacta 10° sin: 5/7; retina 10° con: 0/7; fija 36° sin: 7/7. De 21 semillas, 19 no cambian de clase entre 1200 y 3000. En retina con confusión el enjambre aparece y se erosiona (transitorio, no lento).

## 6. Literatura y novedad (resumen; detalle en LITERATURA.md)

- **Ya publicado:** la confusión basta (Olson 2013); la visión del depredador coevoluciona en ciclos (Olson 2016); el **modo de ataque** y la **velocidad** del depredador importan (Olson, Knoester y Adami 2016); los halcones no se confunden con enjambres de murciélagos porque usan navegación proporcional (Brighton et al. 2021, 2022).
- **Crítica directa:** Li, Li y Zhao 2023 (*New J. Phys.* 25:092001, arXiv 2308.12624): RL multiagente (MADDPG), recompensa ±1 por contacto, bandadas **sin** regla de confusión. Modelo verificado en arXiv v1: el agente ve posición y rumbo **relativos exactos** de hasta 6 aliados y 6 adversarios (alcance = mundo, sin ruido); giro máximo 0.5 rad/s con Δt = 0.1 s (**2.9° por paso**, igual para ambas especies); velocidad 1:1 por defecto; 3 depredadores; la presa puede frenar; no barren el giro.
- **Hueco (nuestra novedad):** nadie varía el **giro** del depredador ni su **información** como determinante de si la confusión es necesaria. En los trabajos de Olson el giro está fijo en 6°.
- **Riesgo ante un revisor:** que lo lea como "modo de ataque". Controles: misma regla de captura, `pred_const=1`, y la métrica de dónde caen las capturas.
- **Antes de citar:** pocas referencias están leídas completas (Olson ×3, Li). El informe marca el nivel de verificación de cada una.

## 7. Infraestructura disponible

| Recurso | Capacidad | Mejor uso |
|---|---|---|
| Mac del usuario | 10 núcleos | pilotos, visor, `build/eval`; se duerme (usar `caffeinate -i`) |
| GitHub Actions | 20 trabajos × 4 núcleos, 6 h por trabajo (encadenables) | barridos |
| `ssh huron@ia-lab.local` | Ryzen 5 3600X, 6 núcleos / 12 hilos, 15 GB, Ubuntu 26.04, `sudo` sin contraseña | **apagada**; solo respaldo |

- **ia-lab:** g++ 15, clang 21, git y tmux; repo en `~/SwarmConfusion` (compilar con `make CXX=clang++`). Unos 2.75 s por generación con un hilo. Si `ia-lab.local` no resuelve, está apagada (IP local 192.168.0.44).
  - **Terminado (2026-12-08):** `olson2016_largo` (25 000 generaciones, con `prey_stop=1`) ya está en `runs/olson2016_largo`: 0/10 enjambres con confusión, densidad 1,40 ± 0,20 frente a 0,57 ± 0,09 sin confusión (p = 0,11). `prey_stop` sigue siendo una trampa aun con 20 veces más generaciones.
  - **Apagada desde el 2026-12-08.** Por decisión del usuario, las corridas nuevas van a GitHub; ia-lab queda solo como respaldo. `frontera_larga` empezó ahí, se detuvo a los pocos minutos y se relanzó en GitHub.
- **Visor:** http://localhost:8790 (`make serve` o la launch config "swarmconfusion-viewer"). Se elige primero el **experimento** (con su pregunta y montaje) y luego la **variante**; el barrido giro × información es una tabla de réplicas con enjambre en la que cada celda se puede abrir (réplica típica y, si la hay, una de la minoría). Cada variante lleva los parámetros exactos de su JSON (el barrido los lee de `viewer/genomes/barrido.json`); el panel "Configuración en uso" los describe y avisa si la confusión no coincide con la de la evolución. Muestra el campo visual del depredador y el de la presa seguida (sectores con congéneres y con depredador). El enlace guarda la selección (`#barrido/exacta_g10_sin/1`). **Auditoría (2026-12-08):** las 75 combinaciones genoma + parámetros dan la misma densidad y supervivencia en el navegador que con `build/eval` (20 partidas). Los genomas se eligen con `build/eval`: la mediana de las réplicas de cada resultado.
  - **Actualización (2026-12-09):** el visor reconoce la presa `rays` del paper 2. Su forma se calcula con los parámetros: `ray_n`, `ray_nh`, `ray_delta` y `prey_burst`. Ya se probaron 24 y 48 sectores, el canal de cambio y la 3.ª salida.
    - **Rayos:** dibuja los de la presa seguida, cada uno hasta lo que su red recibe en ese sector, tomado de la traza, con oclusión, alcance, ruido y lesiones aplicados. Azul es congénere, rojo depredador; un anillo marca lo que se acerca con `ray_delta`.
    - **Más dibujo:** el campo de 360° (`ray_fov`), el alcance corto para el depredador (`ray_pred_range`), el radio visual `ray_body` y las presas en arranque rápido.
    - **Configuración en uso:** describe además la inercia, el ruido y `pred_spawn_out`.
    - **Lesiones:** un selector aplica las de la presa `rays`: sin congéneres, sin depredador, near1, near2 y sin el canal de cambio.
    - **`wasm_api.cpp`:** exporta `sim_extra`: rapidez, giro real, arranque y fracción de velocidad.
    - **Experimentos nuevos:** `li` (reconciliar_li, 14 variantes), `frontera` (frontera_larga, 5), `oc_piloto` (2), `oc_piloto4` (6) y `oc_inercia` (3). Prefijos de genoma: `rnli_`, `rnfl_`, `ocp1_`, `oc4_`, `ocin_`.
    - **Auditoría:** las 30 variantes coinciden con `build/eval` en 20 partidas. Las dos al límite, `oc4_oc_usa` y `ocin_oc_social`, coinciden con 100: 3,33 frente a 3,36 y 26,7 frente a 27,4; 1,17 frente a 1,22 y 23,4 frente a 23,3.
    - **Agregados (2026-12-09, a pedido de la sesión del motor):**
      - `oc_campo` (ronda 48143716587, parcial): las 8 condiciones con su réplica típica, más dos que usan al depredador (f180_oc s8, f360_tr s9). Prefijo `occ_`.
      - `oc_masa` (`oclusion_masa_asim`): con el depredador de masa 6, las típicas s3 (oclusión y transparente), oclusión s2, transparente s2 y el contraste transparente s4. Con masa 10, solo oclusión s1, porque las demás semillas seguían corriendo. Prefijo `ocma_`.
      - En `oc_inercia`, la réplica de más supervivientes: m4_oc s1, 32,0 → 14,8.
      - Las etiquetas dan las supervivientes en `build/eval`: intacta → sin depredador (`ray_lesion 2`).
    - **Agregados (2026-12-09, segunda tanda, a pedido de la sesión del motor):** el visor reconoce `ray_heading`: 97 entradas y 1050 pesos con 24 sectores; el rumbo de cada vecino visible se dibuja como un trazo ámbar sobre su rayo, y hay una lesión «sin el canal de rumbo» (`ray_lesion 16`).
      - Piloto de masa asimétrica: con el depredador de masa 10, las típicas con oclusión (s3) y transparente (s1).
      - `oc_masa12`: ronda oc_masa, GitHub 48247073515. Las típicas de las 8 condiciones, más base_oc s4 y delta_tr s11, las de más supervivientes.
      - Resto de la ronda `oc_*`, con la típica de cada condición:
        - `oc_opacidad`, más n100;
        - `oc_ataque`, más el enjambre más denso de fuera_v2_tr (s10);
        - `oc_sobresalto`;
        - `oc_ruido`.
      - `oc_heading`: GitHub 48396183477 y 48450196485. Las típicas de las 6 condiciones, más hd_tr s1 (usa el rumbo para la cohesión) y hd_v3_oc s2 (la más densa); hd_oc s7 ya es la típica.
      - Prefijos: `ocm12_`, `ocop_`, `ocat_`, `ocsb_`, `ocru_`, `ochd_`. La típica es la mediana de densidad en `build/eval`.
    - **Agregados (2026-12-11, tercera tanda, a pedido de la sesión del motor):** el visor reconoce `ray_heading 2` (también la velocidad del vecino): 61 entradas y 759 pesos con 12 sectores y arranque; 121 entradas y 1290 pesos con 24 sectores. El trazo ámbar del rumbo se alarga cuando el vecino va rápido. La lesión 16 quita rumbo y velocidad.
      - `prey_reflex`: cruz roja sobre las presas en reflejo. `sim_extra` devuelve, en un sexto valor, la distancia al depredador visible de la última percepción; es solo lectura en `wasm_api.cpp`. `ray_pred_d50`, `prey_speed_cost` y `pred_occlusion` salen en «Configuración en uso». No hacen falta en el visor más allá de eso: es el mismo motor compilado y sortea igual.
      - `oc_klamser` (oc_klamser + oc_klamser_var): las típicas de las 20 condiciones, más la más densa de costo0_oc (s1). Prefijo `ockl_`.
      - `oc_dist`: las típicas de las 12 condiciones, más el enjambre más denso de n100_dinf_oc (s7). Prefijo `ocdi_`.
      - Auditoría: las 34 variantes contra `build/eval`, con 20 partidas (detalle en el commit).

## 8. Trampas conocidas

- **No recompilar `build/olson` mientras corre un experimento local:** puede matar las corridas. Para probar, compila en otra ruta.
- **`make` a veces no recompila** si el binario es más nuevo que los fuentes (por ejemplo tras copiarlo). Ante la duda, `touch src/*.cpp` o comprobar con `strings build/olson | grep <parámetro nuevo>`.
- **Mantén la reproducibilidad:** cada función nueva va detrás de un parámetro apagado por defecto; verifica la regresión con `scripts/regresion.sh` (compila el commit anterior aparte y compara las 11 configuraciones cortas: `olson.csv` y genomas idénticos, salvo columnas nuevas al final).
- **En zsh, `$VAR` con espacios no se separa en palabras:** los scripts con listas de argumentos van en `bash -c` o con `${=VAR}`.
- **Caché del visor:** si el mundo no inicia tras recompilar, recargar sin caché (Cmd+Shift+R).
- **`sim_agents`** devuelve 10 floats por agente (x, y, rumbo, tipo, tamaño, semiángulo, bits de retina con enemigos, id, vrange, bits de retina con congéneres); **`sim_stats`** 8 (paso, presas, depredadores, L, semiángulo del depredador, ataques, capturas, fallos por confusión).
- **Visor y tamaños de red:** reconoce la arquitectura por el número de pesos (264 neural, 297 retina, 330 retina con 2.ª salida). La presa `rays` se reconoce por los parámetros (`raysLayout`), y si el número de pesos no cuadra, no dibuja la red. Una red nueva requiere agregar su forma a `LAYOUTS`.
- **Columnas `prey_coh…prey_cruise`** no significan nada cuando la presa es neural o retina.

## 9. Plan del paper 1 (en orden)

1. **Terminado en GitHub (2026-12-08), en `runs/` y en RESULTADOS.md:**
   - `reconciliar_li` (47992722334, 240 semillas) y `frontera_larga` (47993320238, 21 semillas a 3000 generaciones). Resumen en la sección 5.
   - Ronda 2: `barrido_li`, `barrido_giro_info_mas` y `barrido_giro_info_frontera` (runs 47899183761, 47899192862 y 47899200334).
   - **Siguiente para el paper:** contar a Li como diferencia abierta. La ventaja de giro de la presa es la candidata a mecanismo, a probar en el punto 2.
2. **Mecanismo: primera ronda hecha (2026-12-08, sección 5 y RESULTADOS.md).** `build/eval --ataques`, `scripts/mecanismo_cruce.py`, `scripts/mecanismo_analisis.py` y `runs/mecanismo/cruce.csv`. Lo que paga agruparse cambia de signo en las fronteras evolutivas; el grupo provoca pasadas de largo y el giro fija cuántos reintentos logra el depredador. Pendiente:
   - **control `pred_lock=1`:** ¿desaparece la protección si el depredador no cambia de blanco?
   - **trayectorias en el visor** del exacto frente al fijo, para ver cómo recupera la persecución cada uno;
   - **varios depredadores por celda,** no solo la mediana, para dar intervalos.
3. **Estadística y figuras:** modelo logístico de "hay enjambre" con interacciones giro × información × confusión y tamaños de efecto; heatmap del mapa; densidad en el tiempo; dónde caen las capturas; capturas del visor ("PNG figura").
4. **Redacción** en la plantilla de ALIFE (MIT Press, 8 páginas): introducción, métodos, réplica y sensibilidad (arena, arranque, movimiento de la presa), resultado central, mecanismo, discusión con Li. Verificar todas las referencias antes de citarlas.
5. **Revisión con Genaro** cuando haya borrador.
6. **Menor / opcional:** `olson2016_largo` ya terminó (0/10 enjambres, ver sección 7; falta verlo por trayectoria); un control de RL tipo Li como robustez; prueba de capacidad del cerebro (4, 8 y 16 ocultas).

## 10. Paper 2 (después del paper 1): oclusión visual

- **Pregunta del usuario:** ¿puede la oclusión visual generar, por sí sola, una dependencia de la información social para detectar depredadores?
- **Diseño tentativo (revisado el 2026-12-08):** retina por **ray casting** (12–24 rayos por agente contra los círculos de los demás) para presas y depredador, de modo que los agentes se tapan entre sí.
  - **Cada rayo da solo distancia y qué tocó** (congénere, depredador o nada). No lleva rumbo ni velocidad del vecino: eso sería meter la información social a mano y un revisor diría que la dependencia la pusimos nosotros. La distancia no es información añadida; es lo que da cualquier visión real y es lo que hace que la oclusión importe.
  - **La red recurrente deduce el movimiento:** de la secuencia de distancias tiene que inferir "mis vecinos se están yendo" (como el flujo óptico en un pez). La retina actual no sirve para esto: es binaria, sin distancia y de 12 sectores, así que el sobresalto de un vecino casi no cambia lo que ve la presa.
  - **Variante: canal de cambio por rayo** (diferencia con el paso anterior). Sigue siendo visión de bajo nivel (detectores de movimiento y de objetos que se acercan) y le ahorra a la red inventar la derivada.
  - **Aceleración de la presa (`prey_accel`):** útil porque un cambio de velocidad es una señal de sobresalto más fuerte que un giro de 8°, pero no indispensable: un giro brusco también cambia las distancias de los rayos.
  - **Control positivo:** una condición donde la presa solo puede enterarse del depredador a través de sus vecinos (el depredador es invisible para ella y visible para los demás). Si ahí tampoco aprende a usar a sus vecinos, el límite es la arquitectura y no la oclusión. Probar también la capacidad de la red (8 frente a 16 ocultas).
  - **Comparación central:** oclusión activa frente a retina transparente (mismos rayos, sin que los cuerpos tapen). La dependencia se mide con lesiones (cortar las entradas de congéneres) y con la latencia de reacción de las presas del centro del grupo, que no ven al depredador directamente.
- **Puente con el paper 1:** con oclusión en el depredador, las presas se tapan unas a otras; ¿aparece un efecto parecido a la confusión sin regla impuesta?
- **Literatura a verificar antes de afirmar novedad** (citas de memoria, sin leer): Strandburg-Peshkin et al. 2013 (redes visuales en cardúmenes), Rosenthal et al. 2015, Bastien y Romanczuk 2020 (comportamiento colectivo basado solo en visión). La novedad tendría que estar en que la dependencia social **evolucione** por oclusión.
- **Envío:** full paper a ALIFE 2027 si hay resultados claros para febrero; si no, late-breaking abstract. No partir un mismo resultado en dos papers.

### Estado del paper 2 (2026-12-08)

- **Motor de rayos en `main`** (commit f0c1279): `controller=rays` con `ray_n`, `ray_nh`, `ray_occlusion`, `ray_pred_range` y `ray_lesion`; `build/eval` da las métricas de reacción (cerca y lo ve / cerca sin verlo / lejos). Regresión 11/11 idéntica.
- **Piloto local `oclusion_piloto` terminado** (2 × 400 gen., detalle en RESULTADOS.md): 8/8 enjambres, pero cortar las entradas del depredador (`ray_lesion 2`) no cambia nada; cortar los congéneres hunde la supervivencia. La presa sobrevive agrupándose, no detectando al depredador.
- **Pilotos nocturnos 2–5 (2026-12-08, local; detalle en RESULTADOS.md):** buscar un régimen donde detectar al depredador pague.
  - 36°/45° (velocidad 3): casi exterminio, sin gradiente. Velocidad 2 o giro de 24°: igual.
  - **Velocidad 1,5 y giro de 6° (`oclusion_piloto4`, n=10 por condición, 1200 gen.):** en 3/10 réplicas de cada condición la presa usa al depredador (sin sus entradas, supervivientes 25–30 → 9–17). Estrategia: grupo flojo que gira *hacia* el depredador y se le escapa por dentro de la curva (8° frente a 6°). Esa maniobra también desaparece sin congéneres.
  - **Sin diferencia por oclusión:** 3/10 frente a 3/10; la parte de la reacción al depredador no visto que depende del depredador es ≈ −1,3° (oclusión) frente a ≈ −1,5° (transparente). Con `ray_lesion 2` no se distingue si esa parte viene de los vecinos o de la memoria de la red.
  - Alcance corto (25) a velocidad 1,5: la presa no usa nada (control positivo fallido en ese régimen).
  - `oclusion_piloto5` (16 ocultas, 4 semillas por condición): 0/8 usan al depredador, casi todas dispersas; más ocultas no ayuda en 1200 gen.
- **`oclusion_poc.json` (12 × 1200) NO lanzado:** su régimen (velocidad 3, 6°) es el del piloto 1, donde la presa no usa al depredador. Si se lanza, debería ser en velocidad 1,5 y 6°, y antes conviene una lesión más fina que separe información social de memoria (p. ej. cortar congéneres solo cuando el depredador está cerca y no visible); eso es un parámetro nuevo del motor y lo aprueba el usuario.
- **Lesión fina `ray_lesion_near` (2026-12-08):** 1 = congéneres a cero solo con el depredador cerca (< `ray_lesion_dist`, 60) y oculto; 2 = solo cuando lo ve. `scripts/eval_lesion_fina.py`. En el piloto 4, las 6 presas que usan al depredador dependen de los vecinos para el depredador oculto (near1 baja la supervivencia al nivel de no verlo nunca), **igual con oclusión que en transparente**: el punto ciego trasero del campo de 180° ya crea dependencia social. **Propuesta:** repetir con visión de 360° (parámetro nuevo), donde solo la oclusión crea puntos ciegos.
- **Ronda `oc_*` en GitHub (lanzada el 2026-12-08 a las 19:35 UTC, aprobada por el usuario):** [48143716587](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48143716587). Los cinco cambios del informe `research_notes/informacion_social_oclusion.md` §9, cada variante con oclusión (`_oc`) y transparente (`_tr`), 12 réplicas × 1200 gen., depredador a velocidad 1,5 y 6°; 26 condiciones, 78 trabajos (~10 h, termina hacia las 06:00 UTC del 2026-12-09; `n100` es más lenta).
  - `oc_campo`: campo de 180° (24 sectores), 335° (45), 360° (24) y 360° (48).
  - `oc_opacidad` (360°, 24): radio visual 4 y 8 (`ray_body`), y 100 presas.
  - `oc_ataque` (360°, 24): depredador que nace en la esquina (`pred_spawn_out`), velocidad 1,5 y 2.
  - `oc_sobresalto` (360°, 24): `ray_delta`, `prey_burst=2` y ambos.
  - `oc_ruido` (360°, 24): `ray_pred_miss=0.3`, `ray_pred_false=0.02`.
  - **Análisis al bajarla:** `scripts/eval_lesion_fina.py experiments/oc_<x>.json` (índice social, supervivencia con near1/near2/les2 y fracción de pasos cerca-y-oculto; en transparente-360° debe ser 0). En `oc_sobresalto` añadir `ray_lesion 4` (solo el canal de cambio de congéneres).
  - **Parámetros nuevos (commit e07eac2, regresión 11/11):** `ray_fov`, `ray_body`, `ray_delta`, `ray_pred_miss`, `ray_pred_false`, `prey_burst` (+`_len`, `_cd`), `pred_spawn_out`; `ray_lesion` admite los bits 4 y 8. El visor ya reconoce estas redes (48 sectores, canal de cambio, 3 salidas); falta cargar los genomas de la ronda cuando baje.
- **Inercia `prey_mass`/`pred_mass` (commit b1a3cbb, regresión 11/11):** cada paso el giro y la rapidez reales avanzan 1/m hacia lo que pide la red (masa 0 o 1 = modelo original). Piloto local `oclusion_inercia` (masa 4 ambos, 360°/24, 4 réplicas, 1200 gen.): **7/8 usan al depredador** (les2 baja la supervivencia de ~25–35 a ~16), frente a ~3/10 sin inercia en el piloto 4; **pero no hay dependencia social**: near1 no baja la supervivencia con oclusión (33,3/26,1/26,0/31,8 frente a intacta 35,5/24,5/23,4/29,7) y el índice social queda en ±1°. Pasos cerca-y-oculto: 4–12 % con oclusión, 0 en transparente (correcto). Siguiente idea, pendiente de aprobación: masa asimétrica (presa 2, depredador 6 y 10), porque la masa de la presa es lo que hace valioso el aviso anticipado y la del depredador lo que hace posible escapar con él.
- **`oc_campo` bajado parcial (2026-12-09, 41/79 trabajos de 48143716587, 160 semillas fusionadas):** índice social ≈ 0 con oclusión en los cuatro campos. near1 sí daña en algunas semillas, pero igual sin entradas de depredador: es cohesión del grupo durante el ataque, no información social sobre el depredador. Falta: resto de la ronda (`oc_opacidad`, `oc_ataque`, `oc_sobresalto`, `oc_ruido`) y relanzar el trabajo fallido `oc_sobresalto arranque_oc` 9–12. Piloto local `oclusion_masa_asim` (presa 2, depredador 6 y 10) corriendo.
- **Ronda `oc_masa` en GitHub (lanzada el 2026-12-09 a las 06:51 UTC, aprobada por el usuario):** [48247073515](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48247073515). Base presa masa 2 y depredador masa 6 (360°/24, velocidad 1,5, 6°), 12 réplicas × 1200 gen.; variantes base, ruido (`ray_pred_miss` 0,5), cuerpo6 (`ray_body` 6) y delta (`ray_delta`), cada una `_oc` y `_tr`; 24 trabajos + 1 de `oc_sobresalto_rep.json` (repite `arranque_oc` 9–12, que falló en 48143716587). Estimado: ~5–6 h (dos tandas). Análisis: `scripts/eval_lesion_fina.py experiments/oc_masa.json`. Piloto local `oclusion_masa_asim`: evaluación cruda en `runs/oclusion_masa_asim_lesion_fina.txt` (la Mac se apaga al terminar). Ideas siguientes en `research_notes/gym_pps_ideas.md` (`ray_vel`, `prey_speed_cost`).
- **Rondas `oc_*` y `oc_masa` analizadas (2026-12-09, RESULTADOS.md):** ninguna variante (campo, opacidad, ataque desde fuera, canal de cambio, arranque, ruido, masa asimétrica y sus combinaciones) produce información social sobre el depredador, y la oclusión no cambia nada frente a transparente. La masa asimétrica hace que 10–12/12 usen al depredador. `n100` sigue en la etapa 2 ([48384649631](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48384649631)). **Siguientes pasos propuestos:** (1) prueba de invasión (regla social a mano sobre una presa evolucionada) para saber si el aviso no paga o no se encuentra; (2) `ray_heading` (orientación de vecinos, `research_notes/gym_pps_ideas.md`); (3) `prey_speed_cost`.
- **`ray_heading` (2026-12-09, regresión 11/11; rays sin el parámetro idéntica bit a bit con y sin oclusión):** la presa ve hacia dónde mira el congénere de cada sector: dos entradas más por sector, cercanía·cos y cercanía·sin de su rumbo relativo (con oclusión, solo el congénere no tapado). Con 24 sectores, 97 entradas y 1050 pesos. `ray_lesion 16` apaga solo este canal (el bit 1 y `ray_lesion_near` también lo apagan). El visor aún no lo conoce (forma de la red y entrada nueva).
- **Piloto `oc_heading` en GitHub (lanzado el 2026-12-09 a las 20:18 UTC, pedido por el usuario):** [48396183477](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48396183477). Junta los eslabones: confusión (grupos) + masa asimétrica (presa 2, depredador 6) + `ray_heading`; 360°/24, 6°. Condiciones `hd`, `sin` (sin rumbo) y `hd_v3` (depredador a velocidad 3), cada una `_oc`/`_tr`; 8 réplicas × 1200 gen., 12 trabajos (~2,5 h). Análisis: densidad, `eval_lesion_fina.py` y `ray_lesion 16`.
- **`oc_heading` analizado (2026-12-10):** la confusión da enjambres (4–7/8) y con oclusión el depredador cercano queda oculto ~50–70 % del tiempo, pero la presa deja de usarlo (`ray_lesion 2` sin efecto en 48/48 réplicas): con confusión el grupo basta. `ray_heading` se usa para la cohesión (en 5/24 réplicas, lesión 16 baja supervivencia y densidad), no para el aviso. Índice social ≈ 0. Los eslabones "grupo" y "detección que paga" se excluyen hasta ahora. **Propuesta:** barrido de `confusion_k` (0,1–0,5) con masa asimétrica y `ray_heading`.
- **Prueba de invasión (2026-12-10; `inv_frac`, `inv_rule`, `inv_thresh`, `scripts/eval_invasion.py`):** copiar el giro del vecino solo cuando no se ve al depredador da +1–3 pp con oclusión y nada en transparente en `oc_masa` (100 partidas; no significativo, dirección de la hipótesis; 3/12 réplicas con +5–10 pp). Copiar siempre perjudica; en enjambres con confusión perjudica siempre. La ausencia de información social no parece fallo de búsqueda: la regla paga poco.
- **Diseño estilo Klamser (commit 7dced0d, regresión 11/11; rays sin los parámetros idéntica bit a bit):** `prey_reflex` (reflejo fijo: si la presa ve al depredador a < d, gira alejándose, va a tope y arranca), `prey_speed_cost` (el fitness resta c·(v/vmax)² por presa viva y paso, acotado a ≥ 0 por la ruleta), `ray_heading 2` (además cercanía·velocidad relativa del vecino) e `inv_rule 3` (copiar el sobresalto del vecino visible cuando no se ve al depredador). **Piloto `oc_klamser` en GitHub** (lanzado el 2026-12-10 a las 06:17 UTC): [48486211985](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48486211985); reflejo 40, costo 0,2, burst 2, 12 sectores, confusión + masa 2/6, 360°, `k_oc`/`k_tr`, 12 réplicas × 1200 gen., 6 trabajos. Análisis: lesión fina, `ray_lesion 16` e invasión regla 3 (`scripts/eval_invasion.py ... 100 0:0.08,3:0.08`).
- **Ronda `oc_klamser_var` en GitHub (lanzada el 2026-12-10 a las 06:20 UTC, pedida por el usuario):** [48486595414](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48486595414). Variantes del diseño estilo Klamser, cada una `_oc`/`_tr`, 12 réplicas × 1200 gen., 54 trabajos: `n100` (100 presas), `sinconf` (sin confusión), `r25`/`r60` (distancia del reflejo), `costo0` (sin costo de velocidad), `fuera` (depredador nace fuera), `v2` (depredador a 2), `rumbo` (sin canal de velocidad), `solodist` (sin rumbo ni velocidad). `n100` encadenará etapas.
- **Resultado `oc_klamser` y `oc_klamser_var` (bajadas el 2026-12-10; 48537418641 etapa 2 y 48580815147 etapa 2; `n100` sigue, 8/24 semillas):** **el diseño estilo Klamser no produce información social.** 0 enjambres en 216 semillas (densidad 1,5–2,7); `ray_lesion 2` no cambia la supervivencia en ninguna condición (el reflejo fijo sustituye la percepción aprendida del depredador); `near1` no duele en ninguna; índice social ≈ 0. Invasión regla 3 (copiar sobresaltos) a 200 rep.: oc +0,3 pp, tr −1,4 pp (respecto al control), oc−tr +1,2 pp, p_perm 0,17. El reflejo además quita la presión para agruparse (con confusión y sin reflejo, `oc_heading` daba 4–7/8 enjambres). Tablas: `runs/oc_klamser_lesion_fina.txt`, `runs/oc_klamser_var_lesion_fina.txt`, `runs/oc_klamser_invasion_200.txt`.
- **Motor: detección por distancia y oclusión del depredador (2026-12-10; regresión 11/11; rays sin los parámetros idéntica bit a bit, con y sin oclusión y con pred_lock):** `ray_pred_d50` (> 0: cada presa registra al depredador visible más cercano con P = 1/(1+(d/d50)^`ray_pred_dexp`), sorteo independiente por presa y paso; si falla no ve ningún sector de depredador, y el reflejo y las métricas "cerca sin verlo" lo respetan) y `pred_occlusion` (bits: 1 = la confusión solo cuenta presas que no tapa otra más cercana, prueba de línea de vista con radio `ray_body` o `prey_radius`; 2 = con `pred_lock`, la presa fijada se pierde si otra la tapa). Diagnóstico sobre los enjambres de `oc_heading hd_oc` (8 semillas, 10 rep.): cerca-oculto 0,56 → 0,59/0,65/0,75 con d50 120/60/30; `pred_occlusion 1` baja la supervivencia de 38,0 a 31,2 (el enjambre confunde menos si el depredador no ve a las de atrás). Invasión (regla 2, 100 rep.) sobre residentes de `oc_masa base` con d50 60/30 añadido: sin cambio claro (los residentes no evolucionaron con d50; la prueba real es evolutiva). Diseño `experiments/oc_dist.json` rehecho sin `pred_occlusion` (se probará aparte).
- **Ronda `oc_dist` en GitHub (lanzada el 2026-12-10 a las 21:00 UTC, aprobada por el usuario):** [48646448694](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48646448694). Junta lo que mejor funcionó: confusión (enjambres), masa 2/6 (uso del depredador), `ray_heading 2`, 24 sectores, 360°, sin reflejo ni costo; factores presas 50/100 × `ray_pred_d50` ∞/60/30 × oclusión oc/tr; 12 condiciones × 12 réplicas × 1200 gen., 36 trabajos. Las de 100 presas encadenarán etapas (≈ 15–20 h). Pregunta: ¿con la detección propia degradada aparecen juntos enjambre y uso del depredador, y evoluciona dependencia de los vecinos?
- **Resultado `oc_dist` (bajado el 2026-12-11; etapa 4 48788556040):** enjambres en 7–11/12 en todas las condiciones, pero el depredador sigue sin usarse (`les2` sin efecto, ≤ 1/12) y el índice social ≈ 0; `near1` duele con oclusión solo por cohesión (igual con `les2`). La invasión con regla 2 perjudica −10 a −25 pp. La detección por distancia no rompe la exclusión entre enjambre y uso del depredador. Detalle en RESULTADOS.md.
- **Ronda `oc_social` en GitHub (lanzada el 2026-12-11 a las 19:44 UTC, aprobada por el usuario):** [48861350923](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48861350923). La combinación más favorable sin dar la huida hecha: sin confusión, masa 2/6, depredador desde fuera a velocidad 2, `ray_heading 2` + `prey_burst 2`, 24 sectores, 360°; factores presas 50/100 × `ray_pred_d50` ∞/30 × oclusión oc/tr; 8 condiciones × 12 réplicas × 1200 gen., 24 trabajos. Si tampoco da dependencia social, plan B: "Klamser ligero" (cohesión y huida fijas, evolucionar solo el peso del sobresalto del vecino) como control positivo.
- **`oc_social`, mitad n50 bajada (2026-12-12; etapa 2 48910450335, n100 aún corriendo):**
  - `les2` duele en 37/48: por primera vez la presa usa al depredador.
  - Enjambres 2/48.
  - Índice social ≈ 0; invasión: ninguna regla de copia da ventaja.
  - Detalle en RESULTADOS.
- **`oc_social` n100 bajada (2026-12-12; etapa 3 48941603741, ronda completa 96/96):**
  - Igual que n50: usa al depredador, sin enjambre (3/48), índice social ≈ 0.
  - Único indicio: invasión regla 2 en `n100_d30_oc`, +1,1 ± 0,8 pp con 200 partidas; no significativo.
  - Siguiente propuesto (pendiente de aprobación): cohesión fija + detección corta sin confusión, y "Klamser ligero" como control positivo.
- **Métrica:** reportar la reacción como intacta − `ray_lesion 2`, porque el movimiento en grupo da una línea base distinta de cero.
- **Pendiente menor:** agregar dos configuraciones `rays` (oclusión y transparente corto) al arreglo `CFGS` de `scripts/regresion.sh`; pasaría a 13/13.
