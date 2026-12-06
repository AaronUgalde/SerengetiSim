# Serengeti Sim

Simulador propio depredador–presa para estudiar manadas, migración estacional, carreras armamentistas
y persistencia de linajes. Sucesor de los experimentos con The Bibites (ver `../BibitesLab`).

Un solo motor en C++17, sin dependencias:
- **nativo** (`build/sim`): réplicas rápidas con registro de eventos (≈3–10 s por 100k ticks).
- **WebAssembly** (`viewer/sim.js` + `sim.wasm`): el mismo código corriendo en vivo en el navegador.

## Uso rápido

```bash
make                       # compila build/sim
make wasm                  # compila el visor en vivo (requiere emscripten: brew install emscripten)
make serve                 # visor en http://localhost:8790
```

Una corrida:

```bash
./build/sim --config configs/base.cfg --out runs/prueba --seed 3 --set confusion=0 --set ticks=50000
./build/sim --params       # lista todos los parámetros y sus valores por defecto
python3 scripts/analyze.py runs/prueba
```

Un experimento factorial con réplicas (en paralelo, reanudable):

```bash
python3 scripts/run_experiment.py experiments/exp1_confusion_parches.json
```

Deja `runs/<nombre>/<condición>/seedN/` y, al final, `summary_runs.csv`, `summary_conditions.csv`
y `summary.json` (incluye series reducidas para tableros).

## El mundo

- Toro de 2000×2000. Pasto en celdas de 20×20 con rebrote `dg = regrow·fert·(max − g)`.
- `patchy=1`: 4 pastizales (N/E/S/O) cuya humedad rota cada `season_len` ticks (1.6 húmedo, 0.24 seco),
  oasis central (0.8) y llanura (0.06), como v5. `patchy=0`: fertilidad uniforme con **la misma
  productividad media**, para que el factor "parches" no confunda cantidad con distribución.
- Cuadrícula espacial (celdas de 50) para buscar vecinos; percepción con radio y ángulo de visión genéticos.
- Todo es determinista dado `seed`.

## Agentes

Genes de cuerpo (evolucionan en ambas fases): radio y semiángulo de visión, velocidad, tamaño de la cría
(`birth`, fracción de la energía máxima), armadura. Costos: metabolismo ∝ tamaño, movimiento ∝ v²,
visión ∝ radio·ángulo, armadura ∝ armadura·tamaño (y resta hasta 40% de velocidad).

Crecimiento: una cría nace con tamaño = `birth` y crece linealmente hasta adulta. Cría más grande =
menos crías pero adultas antes y más fuertes.

**Depredación** (en orden; cada paso se cuenta en `census.csv`):
1. Solo se ataca lo que se ve (cono de visión) y está al alcance; hay `attack_cooldown` y, tras comer,
   `digest_time` (saciedad).
2. `capture_prob`: la mayoría de los ataques falla.
3. **Confusión** (`confusion=1`): `p = 1/(1 + k·(n−1))`, con `n` = presas *visibles para el depredador* a
   menos de `confusion_radius` del blanco (Olson et al. 2013). Por eso un depredador con visión estrecha
   se confunde menos: es una presión directa sobre el ángulo de visión.
4. **Armadura** (mecánica del devlog 0.6): `p = sigmoide(steep·(tamaño_dep − armor·tamaño_presa))`. Una
   cría de depredador casi no puede con una presa adulta acorazada.

## Controladores intercambiables

`controller = boids | neural` (y opcionalmente `pred_controller` distinto para el depredador).

- **boids** (fase 1): cohesión, alineación, separación, atracción al pasto, distancia y fuerza de huida,
  persecución, velocidad de crucero. Todos son genes. `boids_mode=sum` suma todos los vectores;
  `boids_mode=priority` (presa) apaga cohesión y alineación cuando tiene hambre (`energía < prio_hunger·emax`)
  y no ve depredadores: primero comer, luego manada (estilo zonas de Couzin). Ver exp5.
- **neural** (fase 2): red recurrente 16→8→3 (girar, acelerar, atacar) con pesos evolutivos y una máscara
  de conexiones que se encienden y apagan por mutación (la topología cambia). Arranca con una semilla
  mínima *sin reglas de manada* (buscar pasto/presa, huir, atacar), para ver si las redescubre.
  Con `neural_log_every>0` se registran entradas, ocultas y salidas de una muestra en `neural.csv`.
  En este modo los genes boids no se usan y derivan neutralmente: no los interpretes.

## Reinyección

`min_prey`, `min_pred` y `reinject = none | template | evolved`. `evolved` toma un genoma del archivo de
los últimos padres que se reprodujeron (rescate genético); `template` usa la plantilla original (carga
migratoria). Cada reinyección queda en `events.csv` y en `census.csv`; el análisis mide la racha más larga
*sin* rescate, que es la persistencia real.

## Registro

| archivo | contenido |
|---|---|
| `params.cfg` | todos los parámetros usados (se puede recargar con `--config`) |
| `events.csv` | nacimiento, muerte (causa, edad, tamaño), primera comida, reinyección |
| `census.csv` | cada 200 ticks: poblaciones, juveniles, generación máxima, fundadores vivos, pasto/presas/depredadores por región, ataques y por qué fallaron, muertes por causa, media y DE de cada gen |
| `snapshots.csv` | cada 5000 ticks: posición, energía, edad y genes de todos |
| `frames.jsonl` | opcional (`frames_every`): para el visor en modo grabación |
| `neural.csv` | opcional (`neural_log_every`): actividad neuronal |

## Análisis (`scripts/analyze.py`)

- Edad **al morir** por causa y mortalidad juvenil (no edad de los vivos).
- Tamaño de grupo como *crowding* (tamaño del grupo que vive cada individuo, enlace `--link 10`)
  contra dos modelos nulos: uniforme y *jitter* (cada presa desplazada al azar hasta 100 u: conserva
  la concentración en pastizales y destruye el agrupamiento fino). `aggregation_index = obs / jitter`;
  1 = sin manadas más allá de lo que explica la comida.
- Persistencia de depredadores, generación máxima, latencia de primera comida de las crías.
- Genes evolucionados al final (último 10% después del burn-in).
- Proporción de presas en el pastizal húmedo (25% sería azar).

## Selección (`scripts/selection.py`)

Con `log_genomes=1` (por defecto) cada nacimiento queda en `genomes.csv`, y cada muerte en `events.csv`
trae la exposición de toda la vida (`mean_kin`: vecinos visibles, `enemy_frac`: fracción del tiempo viendo
un depredador, `intake_rate`). `selection.py` calcula gradientes de Lande–Arnold por corrida sobre la
aptitud total y sus componentes (madurar, morir depredada, morir de hambre, fecundidad adulta) y sobre los
mediadores. El gen `chase` no tiene efecto en la presa: es el control negativo. Como la reproducción es
asexual, todo el genoma va ligado y los genes neutros "viajan" con los linajes exitosos; por eso el control
sale a veces significativo, y |β| menores que el del control no deben interpretarse.

```bash
python3 scripts/selection.py runs/exp4_seleccion                       # después del burn-in
python3 scripts/selection.py runs/exp4_seleccion --burn 0 --until 0.125  # primeros 25k ticks
```

## Calibración (5 dic 2026)

Con los valores por defecto antiguos los depredadores sobreexplotaban (ciclos que tocaban el mínimo de
presas). Barrido de `digest_time × pred_basal × capture_prob`, 2 semillas, 150k ticks:
el sistema es **biestable**: con `digest_time=300` coexisten (~550 presas, ~80 depredadores, pocas
reinyecciones); con `digest_time=450` los depredadores no logran reproducirse y viven de reinyecciones.
Los defaults quedaron en `digest_time=300, pred_basal=0.08, capture_prob=0.3`, cerca de esa frontera,
que es justo donde importa la pregunta 1 (colapsos de linajes).

Recalibración tras el experimento 2: con `confusion_radius=50` los depredadores dejaron de coexistir, y con
cohesión inicial 1.5 la presa moría de hambre (manadas compactas agotan el pasto). Nuevos defaults:
`digest_time=150`, `init_pred=15` (arranque menos brusco), `confusion_radius=50`. Ver `exp2b`.

## Estructura

```
src/        params, genome, controller (boids/neural), world, logger, main (CLI), wasm_api
configs/    base.cfg
experiments/ diseños factoriales (JSON)
scripts/    run_experiment.py, analyze.py (solo biblioteca estándar)
viewer/     index.html (vivo WASM + grabación), sim.js/sim.wasm generados
runs/       salidas (no versionar)
```

## Pendientes / ideas

- Tablero (artifact) a partir de `summary.json`, como los de v4/v5.
- Especiación: agrupar genomas de `snapshots.csv` (distancia genética) y árbol desde `parent` en `events.csv`.
- Reproducción sexual opcional (hoy es asexual con mutación).
- Experimento estrella: boids vs neural en el mismo mundo; comparar cohesión/alineación efectivas
  (medidas desde trayectorias) con las reglas de la fase 1.

## Correr en GitHub Actions (muchos núcleos gratis)

Con el repo público, cada trabajo de Actions tiene 4 núcleos y corren hasta ~20 a la vez. El workflow
`.github/workflows/olson.yml` reparte un diseño de `experiments/` en trabajos (condición × bloque de semillas),
junta los CSV y publica el resumen en la página de la corrida.

```bash
gh workflow run olson.yml -f designs=experiments/a.json,experiments/b.json   # opcional: -f gens=100 -f seeds_per_job=4
gh run watch                                                       # seguir el progreso
scripts/gh_fetch.sh                                                # bajar a runs/gh<id>/<diseño>/ y ver los resúmenes
```

Localmente, el mismo corredor acepta `--conditions a,b --seeds 1-4` (una parte del diseño) y `--summary-only`.
