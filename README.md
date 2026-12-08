# SwarmConfusion

Réplica y extensión de Olson et al. 2013/2016 sobre la **confusión del depredador** y la evolución de
enjambres en presas. La pregunta central: ¿si la confusión es *necesaria* para que evolucione el enjambre,
depende de la maniobrabilidad (giro) y de la información sensorial del depredador?

**Respuesta corta (`barrido_giro_info`, 762 corridas):** sí. Contra un depredador con información exacta que gira
despacio, el enjambre evoluciona sin confusión; si el depredador es ágil, la confusión se vuelve necesaria; y contra
uno con retina binaria (el de Olson) es necesaria siempre. Con la arena de Olson (caja cerrada y arranque central)
reproducimos su densidad. Falta reconciliar a Li et al. 2023: a velocidad 1:1 nuestro depredador casi no caza y no hay
enjambre (en curso `reconciliar_li`). Detalle en [RESULTADOS.md](RESULTADOS.md); estado y plan en [ESTADO.md](ESTADO.md).

Un solo motor en C++17, sin dependencias y determinista dada la semilla:
- **nativo** (`build/olson`): el algoritmo genético de Olson, para corridas con réplicas;
- **WebAssembly** (`viewer/sim.js` + `sim.wasm`): el mismo código en vivo en el navegador, con los cerebros
  evolucionados.

## Uso rápido

```bash
make                       # compila build/olson y build/eval
make wasm                  # compila el visor (requiere emscripten: brew install emscripten)
make serve                 # visor en http://localhost:8790
```

Una corrida:

```bash
./build/olson --config configs/olson.cfg --gens 400 --pop 60 --seed 1 --out runs/prueba \
    --set confusion=0 --set controller=retina --set pred_controller=retina [--evolve-pred-angle 1]
```

Un diseño con réplicas (en paralelo, reanudable):

```bash
python3 scripts/run_olson.py experiments/olson2013_retina.json --jobs 9
```

Deja `runs/<nombre>/<condición>/seedN/` (`olson.csv`, `best_prey.txt`, `best_pred.txt`) y, al final,
`olson_summary.csv`.

Columnas extra de `olson.csv` (además de `prey_speed`, `speed_alone`, `speed_group` y `prey_wall`, descritas abajo):
`prey_still` (fracción del tiempo que la presa pasa quieta) y
`cap_victim_nb` / `cap_pop_nb`: vecinos a menos de 30 de cada víctima al ser capturada y media de todas las
presas en ese momento. Si el cociente es menor que 1, el depredador captura presas más aisladas que la media
(periferia); si es mayor, ataca dentro del grupo. En GitHub Actions:

```bash
gh workflow run olson.yml -f designs=experiments/olson2013_retina.json,experiments/olson2016_angulo.json
scripts/gh_fetch.sh        # baja la última corrida a runs/gh<id>/
```

**Corridas largas.** `build/olson` guarda `checkpoint.bin` al terminar cada generación. Si se corta, aunque sea
con `kill -9`, el mismo comando retoma la corrida y el resultado es idéntico bit a bit al de una sin cortes.
Con `--max-minutes M` se pausa sola tras M minutos (código de salida 3). En GitHub cada etapa corre hasta
`max_minutes` (320 por defecto). Si queda algo sin terminar, el workflow lanza solo la etapa siguiente, hasta
30 etapas. Así una corrida de 25 000 generaciones cabe aunque cada trabajo tenga un límite de 6 h.

## El modelo (Olson et al. 2013)

- Toro de 512 × 512 (Olson usa una caja cerrada y un arranque central: `walls`, `spawn_frac`). Cada evaluación: 50
  presas **clonadas** de un genoma y 1 depredador, 2000 pasos.
- Presa: velocidad 1, giro máximo 8° por paso, visión de 180° y alcance 100.
- Depredador: 3 veces más rápido, giro de 6° por paso, alcance 200.
- **Captura** al contacto (a menos de 5 unidades) con 10 pasos de manipulación.
- **Confusión** (`confusion=1`): el ataque acierta con P = 1/A_NV, donde A_NV es el número de presas
  *visibles para el depredador* a menos de 30 del blanco.
- **Aptitud:** presa = Σ presas vivas en cada paso; depredador = Σ presas muertas.
- **Algoritmo genético generacional:** población 60, selección proporcional a la aptitud, reproducción
  asexual con mutación.
- `--evolve-pred-angle 1` (Olson 2016): el ángulo de visión del depredador coevoluciona (5 % de probabilidad
  por cría de cambiarlo hasta ±50°).
- **Densidad del enjambre:** media de presas a menos de 30 de cada presa (métrica del paper).

## Controladores

`controller` (presa) y `pred_controller` (depredador; vacío = el mismo):

| controlador | entradas | salidas |
|---|---|---|
| `boids` | centroide y rumbo de vecinos, separación, enemigo más cercano (posición exacta) | girar, velocidad, atacar; los pesos de cada regla son genes |
| `neural` | 16 procesadas: vecinos, vecino más cercano, enemigo (dirección y distancia), n.º de enemigos | girar, acelerar, atacar; red recurrente de 8 ocultas, 264 pesos más una máscara de conexiones |
| `neural` + `pred_retina=1` | depredador con retina binaria de 12 sectores, a toda velocidad | girar |
| `retina` | sesgo + 12 sectores con congéneres + 12 con enemigos (Olson 2013) | girar; velocidad constante, 297 pesos |

Con `prey_stop=1` la presa `retina` tiene una segunda salida, moverse o quedarse quieta (ni avanza ni gira), como la acción "quedarse" de la presa de Olson 2013. Sus 33 pesos van al final del genoma (330 en vez de 297), así que las corridas sin la opción no cambian.

Con `prey_accel=A` (A > 0) esa segunda salida es una aceleración: la fracción de velocidad cambia como mucho A por paso (`v ← clamp(v + tanh(salida)·A, 0, 1)`), arranca a tope y sin conexiones se mantiene, así que la presa empieza como la de velocidad constante. Gira a cualquier velocidad. Usa los mismos 33 pesos extra y no se combina con `prey_stop`. Las columnas `prey_speed`, `speed_alone` y `speed_group` de olson.csv dan la fracción media de velocidad, en total, cuando la presa no ve congéneres en su retina y cuando ve alguno.

Con `walls=1` el mundo es una caja cerrada en vez de un toro: la posición se recorta al borde y el agente queda pegado a la pared hasta que gira, como `applyBoundary` en el código de Olson (caja de 500, `world=500`). Con `spawn_frac=f` las presas arrancan en un cuadrado central de lado f·world (Olson: 0.6 de 512, unos 307). La columna `prey_wall` da la fracción del tiempo que la presa pasa a menos de 10 de una pared.

Cada 100 generaciones y al final, `best_prey.txt` y `best_pred.txt` guardan al mejor de cada lado según un torneo: las 5 presas y los 5 depredadores con más aptitud juegan todos contra todos, 2 partidas por pareja. La aptitud de una sola partida tiene demasiado ruido para elegir. El torneo usa semillas propias, así que la evolución no cambia. `best_info.txt` da la densidad y los supervivientes medios de la presa elegida en esas partidas.

`build/eval prey.txt pred.txt [--reps 20] [clave valor ...]` evalúa un par de genomas guardados en varias partidas (densidad,
supervivientes, velocidad de la presa) con los parámetros que se le pasen; sirve para elegir los genomas del visor.

Para el barrido de giro × información (`experiments/barrido_giro_info.json`): con `pred_const=1` el depredador va siempre a toda velocidad e intenta capturar al contacto, sea cual sea su controlador, y con `pred_seed_brain=0` el depredador `neural` con información exacta arranca con un cerebro al azar en vez de con el reflejo de persecución sembrado, como el de retina. Así, entre niveles de información solo cambia lo que ve el depredador. `pred_speed` fija la velocidad del depredador de `build/olson` (3 por defecto; la presa va a 1).

Las conexiones de las redes se encienden y apagan por mutación. `nn_seed_brain=0` hace que la presa
neural parta de un cerebro al azar.

**Formato del genoma** (`best_*.txt`): línea 1, los 14 genes; línea 2, los pesos; línea 3, la máscara 0/1.
Los genes `libre1..3` no tienen efecto. Se conservan, igual que las entradas 12–14 de la red `neural`
(dos nulas y una constante), para que los genomas guardados y las corridas publicadas se reproduzcan bit a bit.

## Estructura

```
src/          params, genome, controller (boids/neural/retina), world, olson_main (CLI), eval_main, wasm_api
configs/      olson.cfg
experiments/  diseños (JSON)
scripts/      run_olson.py, gh_matrix.py, gh_fetch.sh
viewer/       index.html (visor WASM), genomes/ (cerebros evolucionados), sim.js/sim.wasm generados
runs/         salidas (no versionar)
```

Resultados en [RESULTADOS.md](RESULTADOS.md), literatura en [LITERATURA.md](LITERATURA.md) y el estado del
proyecto en [ESTADO.md](ESTADO.md).
