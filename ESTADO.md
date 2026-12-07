# Estado del proyecto y traspaso de contexto

Actualizado el 2026-12-06. Este documento basta para retomar el proyecto en otro chat: léelo primero y después
[RESULTADOS.md](RESULTADOS.md), [LITERATURA.md](LITERATURA.md) y el informe
[reports/Maniobrabilidad del depredador y enjambres.md](reports/Maniobrabilidad%20del%20depredador%20y%20enjambres.md).

---

## 1. Qué es

**SwarmConfusion** replica y extiende Olson et al. 2013/2016 con un motor propio: estudia si la **confusión del depredador** hace evolucionar enjambres en las presas, y cómo coevoluciona la visión del depredador.

- **Repo:** https://github.com/AaronUgalde/SwarmConfusion (público, rama `main`; la URL vieja SerengetiSim redirige).
- **Carpeta local:** `/Users/huron/proyects/SwarmConfusion`.
- **Motor:** C++17 determinista (RNG xoshiro256**). Compila a nativo (`build/olson`) y a WebAssembly (`viewer/sim.js` y `viewer/sim.wasm`, que no están en git).
- **Análisis:** Python con la biblioteca estándar únicamente (sin numpy).
- **Objetivo actual:** un paper. La pregunta es si la confusión es *necesaria* para que evolucione el enjambre, y si eso depende de la maniobrabilidad (giro) y de la información sensorial del depredador. Ver la sección 6.

## 2. Preferencias del usuario (respetarlas)

- Conversación, documentos y la interfaz en **español**.
- **Sin coautoría ni atribución** a Claude en commits o PRs.
- El usuario aprueba los pasos grandes ("Sí, córrelo"). Los commits y los push a `main` los hago yo después de revisar.
- Le gusta ver los resultados en la interfaz y recibir explicaciones detalladas cuando las pide.

## 3. Estructura y comandos

```
src/            motor: rng, params (registro R(x)), genome, agent, controller, world
src/olson_main.cpp  build/olson: algoritmo genético de Olson
src/wasm_api.cpp    API del visor
configs/        olson.cfg (parámetros de Olson; son también los valores por defecto)
experiments/    diseños JSON (olson_*)
scripts/        run_olson.py, gh_matrix.py, gh_fetch.sh
viewer/index.html   visor (un solo archivo, sin dependencias); viewer/genomes/*.txt = cerebros evolucionados
runs/           resultados (no están en git)
RESULTADOS.md   bitácora de todos los experimentos
LITERATURA.md   revisión de literatura breve (Olson con cifras verificadas)
reports/, research_notes/   revisión de literatura amplia (4 frentes + informe)
```

**Compilar y correr:**

```bash
make                       # build/olson. NO correrlo si hay corridas usando build/olson (ver §8)
make wasm                  # visor (requiere em++)
make serve                 # visor en http://localhost:8790 (en la app: launch config "swarmconfusion-viewer")
python3 scripts/run_olson.py experiments/olson2013_retina.json --jobs 9     # local
python3 scripts/run_olson.py <diseño> --conditions a,b --seeds 1-4 --no-summary
python3 scripts/run_olson.py <diseño> --summary-only
```

**GitHub Actions** (`.github/workflows/olson.yml`): el usuario ya tiene `gh` instalado y con sesión iniciada.

```bash
gh workflow run olson.yml -f designs=experiments/a.json,experiments/b.json   # opcional: -f gens=50 -f seeds_per_job=4
scripts/gh_fetch.sh [run-id]     # baja a runs/gh<id>/<diseño>/ y muestra los resúmenes
```

- Cada trabajo tiene 4 núcleos y corre una condición × un bloque de semillas. Hay hasta 20 trabajos a la vez, y cada uno tiene un límite de **6 h**.
- **Corridas largas en GitHub (desde el 2026-12-06):** hay puntos de control (`checkpoint.bin`, cada generación) y etapas encadenadas. Cada etapa se pausa a los `max_minutes` (320) y, si falta algo, el workflow se relanza solo (`continue_run`, `stage`, hasta 30 etapas). `gh_fetch.sh` sin id baja la última etapa terminada, que trae todo lo acumulado.
  - Reanudar da resultados idénticos bit a bit. En local lo probé con 25 pausas seguidas y con `kill -9` a mitad de corrida. En GitHub, una cadena de 5 etapas dio lo mismo que la corrida sin cortes (runs 47723474632…47726432266 frente a 47726700818).
  - `experiments/prueba_etapas.json` sirve para repetir esa prueba: `-f max_minutes=0.3 -f seeds_per_job=2`, y otra vez con `max_minutes=0`.
- **Diseños ampliables:** `first_seed` agrega réplicas con el mismo `name` (por ejemplo `olson2013_stop_b.json`, semillas 21–40). El resumen toma todas las carpetas `seedN`.
- **Para usar los 20 trabajos:** con menos de 80 corridas conviene `-f seeds_per_job=2`.
- **Plataformas:** los resultados de la Mac no coinciden bit a bit con los de Linux x86 (GitHub, ia-lab), ni siquiera con `-ffp-contract=off`: la biblioteca matemática (`exp`, `tanh`, `sin`…) es distinta. Tampoco coinciden ia-lab y GitHub (otras versiones de g++ y glibc). Sí coinciden en la misma máquina, o en el mismo tipo de runner. Las comparaciones bit a bit se hacen dentro de una misma plataforma; entre plataformas, la equivalencia es estadística.
- Al usar `gh run watch` para esperar, se cortó antes de tiempo. Es mejor un bucle que consulte `gh run view <id> --json status` cada 5 minutos.

## 4. Modelo: lo esencial

### Modelo de Olson (`configs/olson.cfg`)

- **Mundo:** 512 × 512, 50 presas clonadas de un solo genoma y 1 depredador 3 veces más rápido, durante 2000 pasos.
- **Giro máximo por paso:** presa 8°, depredador 6° (`max_turn` y `pred_max_turn`).
- **Captura:** al contacto (menos de 5 unidades), con manipulación de 10 pasos. Si `confusion=1`, la captura tiene probabilidad **1/A_NV**: A_NV es el número de presas visibles para el depredador a menos de 30 del blanco. Un fallo también cuesta los 10 pasos.
- **Aptitud:** la de la presa es Σ presas vivas en cada paso; la del depredador, Σ presas muertas.
- **Evolución:** algoritmo generacional con población de 60, selección por ruleta (al azar si todas las aptitudes son 0) y reproducción asexual con mutación.
  - Genes del cuerpo: mutación con tasa 0.15.
  - Pesos de la red: cada uno muta con probabilidad 0.05 (σ = 0.3).
  - Conexiones: cada una se enciende o apaga con probabilidad 0.01.
- **Cuerpos fijos** (`fix_prey_body` y `fix_pred_body`), salvo `--evolve-pred-angle 1`: Olson 2016, 5 % de probabilidad de cambiar el ángulo ±50°.
- **Guardado:** `build/olson` escribe `olson.csv` (una fila por generación) y `best_prey.txt` y `best_pred.txt` cada 100 generaciones.

### Controladores (`controller=`, `pred_controller=`)

| Nombre | Entradas | Salidas | Notas |
|---|---|---|---|
| `boids` | percepción procesada | rumbo deseado | genes coh/align/sep/flee/chase/cruise; el depredador persigue a la presa más cercana con **posición exacta** |
| `neural` | 16 procesadas: centroide, vecino, enemigo (dirección y distancia), n.º de enemigos; las entradas 12–14 son dos nulas y una constante (0.6) | girar, acelerar, atacar | red recurrente de 8 ocultas, 264 pesos más máscara; `nn_seed_brain=0` arranca al azar |
| `neural` + `pred_retina=1` | depredador: sesgo + 12 bits de retina | girar (velocidad 1, ataca siempre) | el "depredador con retina" de `olson_retina` |
| `retina` | sesgo + 12 sectores con congéneres + 12 con enemigos = 25 | girar | velocidad constante, la **réplica fiel de Olson 2013**; 297 pesos |

- **Retina:** 12 sectores sobre el campo visual (de rumbo − semiángulo a rumbo + semiángulo). Cada sector vale 1 si hay al menos un agente de ese tipo visible. Se calcula en `World::perceive` (`p.retina` y `p.retina_kin`).
- **Formato de genoma** (`viewer/genomes/*.txt`, `best_*.txt`): línea 1, los 14 genes; línea 2, los pesos; línea 3, la máscara 0/1. Orden de genes: vrange, vangle, speed, libre1, libre2, coh, align, sep, sepdist, libre3, fleedist, flee, chase, cruise. Los `libre*` no tienen efecto: se conservan para que los genomas y las corridas viejas se reproduzcan bit a bit.

### Limpieza del 2026-12-06

- Se quitó del repo el mundo ecológico anterior (pasto, energía, reproducción, reinyección) con sus experimentos y scripts. El motor quedó solo con el modelo de Olson.
- El código viejo y sus datos están archivados fuera del repo, en `/Users/huron/proyects/archivo_serengeti/`, y en la historia de git (commit `6e36572`).
- **Regresión:** 7 configuraciones cortas (boids, neural, `pred_retina`, retina, ángulo coevolutivo, `--fix-prey`). 6 salen idénticas bit a bit.
- La única distinta usa un depredador `neural` sin retina: su entrada 14 era su energía y ahora es la constante 0.6. Con ese cambio aplicado al motor viejo, la salida coincide bit a bit. Ningún experimento publicado usa ese depredador.
- **Orden de evaluación:** las posiciones iniciales se sortean ahora en orden explícito (x y luego y). Antes dependían del orden en que el compilador evalúa los argumentos: clang en la Mac lo hace de izquierda a derecha y coincide; g++ (GitHub Actions) podía hacerlo al revés. Por eso las corridas viejas de GitHub quizá no se reproduzcan bit a bit con g++, aunque sí estadísticamente.

## 5. Resultados principales (detalle en RESULTADOS.md)

**Réplicas de Olson** (densidad = presas a menos de 30; supervivientes de 50; generación final):

| Experimento | Densidad sin / con confusión | Supervivientes sin / con | Enjambres (densidad ≥ 5) |
|---|---|---|---|
| Olson 2013 (paper, 180 réplicas) | 0.69 / 12.48 | 25.5 / 34.7 | 0 % / 70 % cohesivos |
| `olson_replica`: presa y depredador boids (15 × 600) | 15.1 / 19.0 | 20.1 / 34.3 | 15/15 / 15/15 |
| `olson_neural`: presa neural, depredador boids (10 × 800) | 10.4 / 11.4 (p = 0.36) | 18.6 / 34.1 | 10/10 / 10/10 |
| `olson_retina`: presa neural, depredador con retina (10 × 1200) | **0.70 / 4.51** | 27.4 / 32.9 | **0/10 / 4/10** |
| `olson2013_retina`: ambos con retina (GitHub, 20 × 1200) | **0.82 / 4.73** (sigue subiendo) | 26.4 / 32.5 | **0/20 / 8/20** |
| `olson2016_angulo`: ángulo del depredador coevoluciona (20 × 1200) | 0.91 / 1.69 | 25.3 / 28.3 | 0/20 / 0/20 |

- **El enjambre sin confusión con el depredador boids es un artefacto suyo.** Persigue con posición exacta pero gira abierto: mata presas dispersas (0.1 de 50 sobreviven) y se pasa de largo con los grupos. Con un giro de 57° por paso, la ventaja del grupo desaparece. Con un depredador de retina, el contraste de Olson **sí se replica** (sin confusión no hay enjambre).
- **Olson 2016:** el ángulo del depredador baja a 84° con confusión y a 114° sin ella. El enjambre se forma (densidad 3.8 en la generación 100) y se **erosiona** a medida que se estrecha la visión: es la primera mitad del ciclo de Olson 2016. Ellos corrieron 25 000 generaciones y vieron ciclos; nosotros solo 1200.
- **Densidad con confusión más baja que en el paper** (4.7 frente a 12.5). Posibles causas:
  - su presa puede **quedarse quieta**;
  - su depredador arranca preevolucionado;
  - ellos usan Markov networks que crecen;
  - ellos tienen 180 réplicas.

## 6. Literatura y novedad (resumen)

- **Ya publicado:**
  - la confusión basta (Olson 2013);
  - la visión del depredador coevoluciona en ciclos (Olson 2016);
  - el **modo de ataque** y la **velocidad** del depredador determinan si evoluciona el enjambre (Olson, Knoester y Adami 2016, *Artificial Life*);
  - los depredadores visuales se confunden sobre todo ante presas ágiles (Jeschke y Tollrian 2007);
  - los halcones no se confunden con enjambres de murciélagos porque usan navegación proporcional (Brighton et al. 2021 y 2022).
- **Crítica directa:** Li, Li y Zhao 2023 (*New J. Phys.* 25:092001, arXiv 2308.12624). Usan **RL multiagente** (presas y depredadores aprenden a la vez), con una recompensa que depende solo de sobrevivir (±1). Les surgen bandadas y remolinos **sin** regla de confusión. Su crítica: muchas recompensas o reglas hechas a mano empujan hacia el enjambre.
  - **Ángulo para el paper:** reconciliar a Olson (con retina, la confusión es necesaria) con Li (en RL no lo es) mediante la información y la maniobrabilidad del depredador. Nosotros vemos los dos casos en el mismo motor.
  - **Modelo de Li (leído en arXiv v1, tablas 1 y 2 verificadas):** cada agente ve la posición y el rumbo **relativos exactos** de hasta 6 aliados y 6 adversarios (los más cercanos), con alcance igual al tamaño del mundo y sin ruido. Física continua con empuje y giro: velocidad angular máxima 0.5 rad/s con Δt = 0.1 s, es decir **2.9° por paso**, el mismo valor para presas y depredadores; velocidad máxima 0.5 o 0.3 m/s (por defecto 1:1 entre especies), aceleración 1 m/s², arrastre, mundo de 2 m (toro para las bandadas). 3 depredadores y 10 presas en el entrenamiento (50 en la evaluación), MADDPG con un actor por especie, recompensa ±1 por contacto y un costo de energía. La captura es contacto y la presa no se elimina. No hay regla de confusión ni barrido de giro; solo barren la razón de velocidades y el alcance de percepción (menos alcance, menos bandada).
  - **Encaja con nuestro mapa:** el depredador de Li tiene información exacta y gira poco (2.9° por paso, como nuestro nivel de 3°), justo la región donde nuestro barrido da enjambre sin confusión (exacta a 3°: 11/12 réplicas). Diferencias a señalar: su depredador no es más rápido que la presa, son 3, aprenden por RL y la presa puede frenar.
  - Un experimento de RL como control de robustez sería la comparación directa con Li.
- **Hueco (nuestra novedad):** nadie varía el **giro** del depredador ni su **información** (posición exacta frente a retina gruesa) como determinante de si la confusión es necesaria. En todos los trabajos el giro está fijo.
- **Riesgo ante un revisor:** que lo lea como "modo de ataque". El perseguidor exacto quizá ataca desde la periferia. Para controlarlo hay que fijar la regla de captura y registrar dónde ocurren las capturas.
- **Antes de citar:** solo 7 referencias se leyeron completas. El informe marca el nivel de verificación de cada una y tiene una lista de las que todavía no deben citarse.

## 7. Infraestructura disponible

| Recurso | Capacidad | Mejor uso |
|---|---|---|
| Mac del usuario | 10 núcleos | pilotos, visor; se duerme (usar `caffeinate -i -w <pid>`) |
| GitHub Actions | ~20 trabajos × 4 núcleos, 6 h por trabajo | barridos de muchas corridas cortas |
| `ssh huron@ia-lab.local` | Ryzen 5 3600X, 6 núcleos / 12 hilos, 15 GB, Ubuntu 26.04, `sudo` sin contraseña | **corridas largas** (más de 6 h): ciclos de Olson 2016 |

- **ia-lab:** listo, con g++ 15, clang 21, git y tmux, y el repo en `~/SwarmConfusion` (compilar con `make CXX=clang++`). Con un hilo hace unos 2.75 s por generación de retina con población 60. Si `ia-lab.local` no resuelve, la máquina está apagada o arrancando; su IP local era 192.168.0.44.
  - **En curso desde el 2026-12-06:** `olson2016_largo` (25 000 generaciones, 10 réplicas con confusión y 2 sin ella, presa que se para) en la sesión `tmux` `olson2016`. Duración estimada: unos 1.5 días. Avance: `ssh huron@ia-lab.local 'tail -n1 ~/SwarmConfusion/runs/olson2016_largo/*/seed*/olson.csv'`. Al terminar se escribe `runs/olson2016_largo/resumen.txt`. Si se corta, no se puede reanudar: hay que relanzar.
- **Visor:** http://localhost:8790 (`make serve` o la launch config "swarmconfusion-viewer" en `/Users/huron/proyects/.claude/launch.json`).
  - **Genomas:** boids (conf/noconf/naive), redes con depredador de retina (generaciones 200 y 1200) y retinas completas 2013/2016 (`rn2013_*`, `rn2016_*`).
  - **Paneles:** muestra las redes del depredador y de la presa más cercana con activaciones en vivo; con un clic sigue a un agente.
  - **Exportación:** "PNG figura" (4 paneles) y casilla de fondo blanco. Estilo de papelería japonesa: kinari/sumi, hanko 群, washi.

## 8. Trampas conocidas

- **No recompilar `build/olson` mientras corre un experimento local:** puede matar las corridas. Para probar, compila en otra ruta (por ejemplo en el scratchpad).
- **Mantén la reproducibilidad:** la simulación es determinista por semilla. Al agregar una función nueva, ponla detrás de un parámetro y verifica la regresión comparando un `olson.csv` corto con uno anterior.
- **Caché del visor:** el visor ya pide `sim.js` y `sim.wasm` con `?v=` para evitar el caché. Si el mundo no inicia, muestra un aviso.
- **`sim_agents`** devuelve 9 floats por agente: x, y, rumbo, tipo, tamaño (siempre 1), semiángulo, bits de retina, id y vrange. **`sim_stats`** devuelve 8: paso, presas, depredadores, L, semiángulo del depredador, ataques, capturas y fallos por confusión.
- **Visor y tamaños de red:** reconoce la arquitectura por el número de pesos (264 = neural, 297 = retina). Una red nueva requiere agregar su forma a `LAYOUTS` en `viewer/index.html`.
- **Columnas `prey_coh…prey_cruise` en `olson.csv`:** no significan nada cuando la presa es neural o retina.
- **Corrida local `olson_retina`:** se hizo con un binario sin guardado de cerebros. Las semillas 8 (con confusión) y 1 (sin confusión) se volvieron a correr con guardado en `runs/olson_retina_cerebros/` y salieron idénticas.

## 9. Pendientes y opciones (en orden sugerido)

1. **Presa que puede pararse (`prey_stop=1`): hecho, y la hipótesis no se cumplió.** Con 40 réplicas, la densidad con confusión **baja** a 3.1 (era 4.7 sin la acción) y la presa se para el 45–65 % del tiempo. Las réplicas con enjambre casi no se paran (r = −0.74). Ver RESULTADOS.md. La brecha con Olson (12.5) sigue abierta.
   - La métrica de dónde caen las capturas funciona: con confusión, la víctima tiene la mitad de vecinos que la presa media (0.47).
   - **Ojo:** `olson2016_largo` en ia-lab corre con `prey_stop=1`. No es comparable directamente con `olson2016_angulo`, que va sin esa acción.
2. **Experimento central del paper:** giro × información × confusión. El usuario está de acuerdo en principio; falta decidir el tamaño.
   - **Giro del depredador:** 3°, 6°, 12°, 24° y 57° por paso, o solo 3°, 6° y 24° para empezar.
   - **Información:**
     - retina (`retina`);
     - **exacta aprendida** (`neural`, que ve dirección y distancia a la presa más cercana): el contraste limpio, con el mismo aprendizaje y solo distinta información;
     - **exacta fija** (`boids`): referencia extrema.
   - **Confusión:** sí / no. Velocidad del depredador fija en 3 veces la de la presa.
   - **Controles:** misma regla de captura (contacto). **Métrica nueva:** cuántas presas tenía cerca cada víctima al morir, comparado con la presa promedio (periferia frente a centro).
   - **Costo:** con 3 × 3 × 2 condiciones y 10 réplicas, unas 4–5 h en GitHub; con 3 × 5 × 2, unas 7–8 h.
   - Hacer un piloto local antes de lanzarlo.
3. **Corridas largas de Olson 2016 en ia-lab: en curso** (ver §7). Analizarlas por réplica o trayectoria, no solo con medias.
4. **Prueba de capacidad del cerebro** (4, 8 y 16 ocultas). Si 16 cambia los resultados, considerar NEAT como controlador aparte. NEAT no está implementado: hoy la red tiene un techo de 8 ocultas y solo se encienden o apagan conexiones.
5. **Más réplicas** en los experimentos finales (≥ 30) y análisis de los cerebros (lesiones, mapas de respuesta retina → giro).
6. **Literatura pendiente:** verificar las referencias marcadas como no verificadas y revisar el "citado por" de Olson 2013 en Google Scholar y Web of Science.
7. **Ideas a futuro:**
   - el ojo híbrido del depredador (Olson 2016 lo propone para cerrar el ciclo);
   - evolución de cuerpos con compromisos, por ejemplo velocidad frente a giro, o el ángulo de visión de la presa con 12 sectores fijos.

**Pregunta abierta con el usuario:** el tamaño del barrido del punto 2 (propuesta: 3 giros × 3 informaciones × confusión sí/no × 10 réplicas, **sin** la presa que se para, porque no ayudó).
