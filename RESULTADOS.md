# Bitácora de resultados — SwarmConfusion

Cada experimento está en `experiments/<nombre>.json` y sus datos en `runs/<nombre>/` (`olson_summary.csv`,
`summary.txt` y una carpeta `seedN` por réplica). El experimento central del paper es `barrido_giro_info` (al final).
Media ± DE entre réplicas salvo que se indique otra cosa. Los valores de `vangle` son el **semiángulo**; la visión total es el doble.

## Réplica de Olson et al. 2013/2016 (`build/olson`, `experiments/olson_replica.json`)
Algoritmo genético: 50 presas clonadas + 1 depredador boids 3× más rápido, mundo 512, 2000 pasos,
captura 1/A_NV en 30 m, manejo 10 pasos, aptitud Σ presas vivas. Presas boids con genes al azar al inicio.
15 réplicas × 600 generaciones × población 60. Medias del último 10% de generaciones.

| | sin confusión | con confusión | con confusión + ángulo del depredador coevolutivo | Olson (sin / con) |
|---|---|---|---|---|
| supervivientes de 50 | 20.1 | **34.3** | 33.9 | 25.5 / 34.7 |
| densidad (presas a < 30 m) | 15.1 | **19.0** | 19.4 | 0.69 / 12.5 |
| réplicas con densidad ≥ 5 | 15/15 | 15/15 | 15/15 | 0% / 70% |
| visión total del depredador | 180° (fija) | 180° (fija) | **117°** (de 180°) | < 100° |

- Confusión: más supervivientes y enjambres más densos (p < 0.001). Supervivencia casi idéntica al paper.
- Coevolución del ángulo: baja de 180° a 117° (rango 85°–139°) y se correlaciona con la densidad entre réplicas
  (r = −0.69), como en Olson 2016.
- **No se replica** la ausencia de enjambres sin confusión. Diagnóstico con genomas fijos (sin confusión):
  presas dispersas sobreviven 0.1/50, enjambre (cohesión 2.5) 17.4/50 con giro del depredador de 6°/paso;
  con giro de 57°/paso el enjambre sobrevive 0.3/50. El depredador boids persigue perfecto pero no frena y
  gira abierto: devora presas dispersas y se pasa de largo ante grupos. El de Olson (red de Markov con retina
  binaria de 15°) caza peor a presas dispersas. Fijar el blanco (`pred_lock=1`) no cambia nada.

### Réplica de Olson con presas neuronales (10 réplicas × 800 generaciones, cerebros iniciales al azar)

| | sin confusión | con confusión |
|---|---|---|
| Supervivientes (gen 0 → final) | 0.2 → 18.6 ± 0.7 | 1.5 → 34.1 ± 0.8 |
| Densidad (gen 0 → final) | 0.38 → 10.4 ± 0.6 | 0.52 → 11.4 ± 0.9 |
| Distancia al vecino más cercano (gen 0 → final) | 65 → 8.7 | 61 → 7.9 |
| Réplicas con enjambre (densidad ≥ 5) | 10/10 | 10/10 (una con 4.9) |

- **Las redes neuronales sí descubren el enjambre desde cero**: la densidad sube de ~0.4 a ~11 y la distancia al vecino baja de ~63 a ~8.
- La confusión casi duplica la supervivencia (34 vs 19), pero **no aumenta la densidad** (p_perm = 0.36). El patrón es el mismo que con boids: con este depredador, que persigue sin error y gira abierto, el enjambre ya es adaptativo sin confusión.
- Las columnas prey_coh…prey_cruise no aplican a este experimento, porque el controlador neural no usa esos genes.

### Réplica de Olson con depredador de retina coevolucionando (10 réplicas × 1200 generaciones)
Diseño `experiments/olson_retina.json`. La presa es neural (16 entradas procesadas) y arranca con cerebro al azar. El depredador es neural, con retina binaria de 12 sectores, velocidad constante y captura al contacto, y también arranca al azar. Ambos coevolucionan.

| | sin confusión | con confusión | Olson 2013 (sin / con) |
|---|---|---|---|
| Supervivientes de 50 | 27.4 ± 0.7 | 32.9 ± 0.7 | 25.5 / 34.7 |
| Densidad (presas a < 30) | **0.70 ± 0.06** | **4.51 ± 0.81** | 0.69 / 12.5 |
| Distancia al vecino más cercano | 43.3 | 21.5 | — |
| Réplicas con enjambre (densidad ≥ 5) | **0/10** | 4/10 | 0 / la mayoría |

p_perm de la densidad < 0.0001.

- **Ahora sí se replica el contraste central.** Sin confusión, las presas se dispersan (densidad 0.70, prácticamente el 0.69 del paper). Con confusión se agrupan. El artefacto de antes era el depredador boids, que perseguía sin error; con un depredador que tiene que aprender a cazar con información pobre, la confusión vuelve a ser la única ventaja de agruparse.
- Con confusión, los enjambres son menos densos que en el paper (4.5 contra 12.5) y solo 4 de 10 réplicas superan el umbral. Hay mucha variación entre réplicas (densidades de 0.5 a 8.5). Posibles causas: aquí la presa no tiene la retina del paper, el cerebro es distinto (red recurrente frente a Markov network) y la carrera armamentista continúa.
- Las columnas prey_coh…prey_cruise no aplican, porque la presa es neural.

### Réplica fiel con retinas completas: olson2013_retina y olson2016_angulo (GitHub Actions, 20 réplicas × 1200 generaciones)
Controlador `retina`: la presa tiene 25 entradas (sesgo + 12 sectores con congéneres + 12 con el depredador, 180°, alcance 100) y el depredador 12 sectores (180°, alcance 200). Velocidad constante; el cerebro solo decide el giro. Ambos arrancan con cerebro al azar. Corrida 47618215142; resultados en `runs/gh47618215142/`, con los mejores cerebros cada 100 generaciones.

**olson2013_retina** (ángulo del depredador fijo en 180°)

| | sin confusión | con confusión | Olson 2013 |
|---|---|---|---|
| Supervivientes de 50 | 26.4 ± 0.3 | 32.5 ± 0.4 | 25.5 / 34.7 |
| Densidad | **0.82 ± 0.09** | **4.73 ± 0.42** | 0.69 / 12.5 |
| Réplicas con enjambre | **0/20** | 8/20 | |

- Confirma con 20 réplicas el resultado del depredador con retina: sin confusión no hay enjambre en ninguna réplica; con confusión sí lo hay (p < 0.0001).
- Con confusión, la densidad **sigue subiendo** al final (3.5 en la generación 400, 5.3 en la 1200). Las 1200 generaciones no bastan para llegar al equilibrio y quizá explican parte de la diferencia con el 12.5 del paper.

**olson2016_angulo** (el ángulo de visión del depredador coevoluciona)

| | sin confusión | con confusión |
|---|---|---|
| Ángulo de visión del depredador | 114° ± 3 | **84° ± 6** |
| Densidad | 0.91 ± 0.12 | 1.69 ± 0.27 (p = 0.01) |
| Supervivientes | 25.3 | 28.3 |
| Réplicas con enjambre | 0/20 | 0/20 |

- **El depredador estrecha su visión, y más con confusión.** Con confusión baja de 180° a ~75° en 200 generaciones; sin confusión, a ~110–120°, porque sectores más finos también ayudan a apuntar.
- **La contraadaptación del depredador erosiona el enjambre.** Con confusión, la densidad llega a 3.8 en la generación 100, igual que con ángulo fijo, pero cae a ~1.7–2.3 a medida que el ángulo se estrecha. La confusión solo cuenta las presas que el depredador ve; con visión estrecha ve menos vecinas del blanco y se confunde menos, así que el enjambre deja de pagar.
- La correlación entre densidad y ángulo entre réplicas es más débil que con boids (r = −0.37 frente a −0.69).
- Pendiente:
  - ver si hay ciclos, revisando las trayectorias por réplica en lugar de las medias;
  - comparar con lo que reporta Olson 2016 sobre el enjambre una vez coevoluciona el ángulo;
  - correr más generaciones.

### Presa que puede pararse: olson2013_stop (GitHub, 40 réplicas × 1200 generaciones)
Igual que `olson2013_retina`, pero la presa retina tiene una 2.ª salida, moverse o quedarse quieta (`prey_stop=1`), como la presa
de Olson 2013. Son dos tandas de 20 semillas (runs 47719740282 y 47720425276), juntas en `runs/olson2013_stop/`.
Medias ± EE del último 10 % de generaciones; entre paréntesis, `olson2013_retina` sin esta acción (20 réplicas).

| | sin confusión | con confusión |
|---|---|---|
| densidad | 0.80 ± 0.05 (0.82) | **3.10 ± 0.28** (4.73) |
| supervivientes | 22.2 ± 0.3 (26.4) | 29.0 ± 0.4 (32.5) |
| distancia al vecino | 36.9 (37.7) | 24.7 (19.9) |
| réplicas con densidad ≥ 5 | 0/40 | 6/40 (8/20) |
| fracción del tiempo quieta | 0.65 ± 0.03 | 0.45 ± 0.03 |
| vecinos de la víctima / media de la población | 0.55 / 0.80 (0.69) | 1.12 / 2.36 (**0.47**) |

- **La hipótesis no se cumple:** poder pararse **no** acerca la densidad a la de Olson (12.5); la baja de 4.7 a 3.1. También bajan
  los supervivientes en ambas condiciones. El contraste de la confusión se mantiene (p_perm < 0.0001, 0/40 frente a 6/40).
- **Quedarse quieta compite con el enjambre:** con confusión, la correlación entre réplicas de densidad y quietud es r = −0.74.
  Las 6 réplicas con enjambre se paran el 10–30 % del tiempo; la más quieta (93 %) no se agrupa (densidad 0.5). Parece un
  óptimo local: una red al azar con la salida conectada se queda quieta muy a menudo y la evolución tiene que salir de ahí.
- **Dónde caen las capturas (métrica nueva):** la víctima tiene menos vecinos que la presa media. Con confusión la diferencia es
  mayor (0.47 frente a 0.69): el depredador se queda con las presas aisladas o de la periferia, que es lo que predice la confusión.
- **La diferencia con Olson sigue sin explicar** (actualización: la explican su arena cerrada y su arranque central; ver
  `olson_paredes` más abajo). Quedaban como candidatos su depredador preevolucionado, las Markov networks
  (que además codifican "quedarse" de otro modo: es una de 4 acciones excluyentes), el proceso de Moran y la escala (180 réplicas).
- Visor: `rnstop_conf_enjambre` (semilla 37), `rnstop_conf_quieta` (semilla 17) y `rnstop_noconf` (semilla 21).

### Presa que acelera o frena: olson2013_accel (GitHub, 20 réplicas × 1200 generaciones, run 47737114416)
Igual que `olson2013_retina`, pero la 2.ª salida de la presa es una aceleración (`prey_accel=0.05`: la velocidad cambia como
mucho un 5 % de la máxima por paso, 20 pasos de tope a parada). Medias ± EE del último 10 % de generaciones; entre paréntesis,
velocidad constante (`olson2013_retina`) y parada instantánea (`olson2013_stop`).

| | sin confusión | con confusión |
|---|---|---|
| densidad | 0.88 ± 0.07 (0.82 / 0.80) | **4.10 ± 0.43** (4.73 / 3.10) |
| supervivientes | 24.6 ± 0.4 (26.4 / 22.2) | 31.5 ± 0.6 (32.5 / 29.0) |
| réplicas con densidad ≥ 5 | 0/20 | 6/20 (8/20 / 6/40) |
| velocidad media (fracción de la máxima) | 0.62 | 0.65 |
| fracción del tiempo parada | 0.21 | 0.19 (parada instantánea: 0.65 / 0.45) |

- **Frenar poco a poco atrapa menos que pararse de golpe.** La densidad con confusión queda entre la de velocidad constante y la
  de parada instantánea. El frenado aparece pronto (velocidad 0.75 → 0.56 hacia la generación 25), pero mucho más suave: el tiempo
  parado llega a ~30 %, frente a 74 % con `prey_stop`.
- **Con confusión, las réplicas más rápidas se agrupan más** (r = 0.74 entre densidad y velocidad); sin confusión no (r = 0.28).
- **"Frenar cuando no se ve a nadie" no se cumple:** la velocidad sola y en grupo es casi igual (0.65 y 0.65).
- **El contraste de la confusión se mantiene** en las tres formas de moverse (constante, parada, aceleración): 0 réplicas con
  enjambre sin confusión, 6–8 de cada 20 con ella.
- **Aviso de método:** `best_prey.txt` era la presa con más aptitud en **una** partida, y eso tiene mucho ruido: la de la semilla 9
  (densidad de la población 8.3) da 0.97 al evaluarla en 20 partidas. Evaluando así el mejor genoma de cada réplica, 10/20 forman
  enjambre con confusión (densidad 5–12) y 0/20 sin ella. Desde ahora el motor reevalúa a los 5 mejores de cada lado en un torneo
  antes de guardar (ver README).
- Una réplica local en la Mac (semilla 1, con confusión) cayó en el frenado (velocidad 0.09 en la generación 50) y salió de él:
  densidad 7–9 entre las generaciones 400 y 1000.
- Visor: `rnaccel_conf_enjambre` (semilla 17, densidad 11.8 en 20 partidas), `rnaccel_conf_lenta` (semilla 7),
  `rnaccel_noconf_rapida` (semilla 13), `rnaccel_noconf_lenta` (semilla 7) y `rnaccel_conf_local`.

### Paredes y arranque central de Olson: olson_paredes (GitHub, 10 réplicas × 1200 generaciones, run 47749466880)
Al leer el código de Olson (adamilab/eos, `tGame.cpp`) aparecieron dos diferencias con nuestro mundo: su arena es una caja cerrada
(`applyBoundary` recorta la posición a ±250) y las presas arrancan en el 60 % central (unos 307 de lado). Aquí se separan:
arranque central en el toro (`spawn_frac=0.6`), solo paredes (`walls=1`, caja de 500) y ambas. Velocidad constante y retinas
completas, como `olson2013_retina` (toro, arranque uniforme). Medias ± EE del último 10 % de generaciones.

| | densidad sin conf. | densidad con conf. | enjambre (≥ 5) sin / con | supervivientes sin / con | tiempo en la pared sin / con |
|---|---|---|---|---|---|
| toro, arranque uniforme (`olson2013_retina`) | 0.82 | 4.73 | 0/20 · 8/20 | 26.4 / 32.5 | — |
| toro, arranque central | 0.76 ± 0.08 | **10.8 ± 2.4** | 0/10 · 7/10 | 25.4 / 33.1 | — |
| paredes, arranque uniforme | 4.02 ± 0.67 | 7.36 ± 0.41 | 2/10 · 9/10 | 22.3 / 34.4 | 0.08 / 0.08 |
| paredes + arranque central (Olson) | 1.79 ± 0.46 | **17.1 ± 0.8** | 1/10 · 10/10 | 16.1 / 35.1 | 0.17 / 0.04 |

- **La brecha con Olson queda explicada.** Con sus dos condiciones la densidad llega a 17.1 (Olson: 12.5) y las 10 réplicas forman
  enjambre (distancia al vecino 7.7). El factor principal es el **arranque central**: él solo, en el toro, sube la densidad de 4.7
  a 10.8. Las presas que nacen juntas solo tienen que no dispersarse; las que nacen repartidas tienen que buscarse.
- **La confusión sigue siendo necesaria en el toro:** con arranque central y sin confusión, 0/10 réplicas forman enjambre (0.76).
  El arranque central no crea el enjambre, hace que la confusión lo produzca con más facilidad. La densidad sin confusión sube un
  poco al principio (3.1 en la generación 25) y luego se pierde.
- **Las paredes agrupan sin confusión.** Con cerebros al azar la presa pasa el 85 % del tiempo pegada a la pared y la densidad
  ya es 4.7 en la generación 0. La evolución las despega (8 % del tiempo al final), pero solo con paredes y sin confusión la
  densidad sigue en 4.0 y 2/10 réplicas pasan de 5 (el mejor genoma de algunas llega a 7–10). Es un artefacto que en el toro no
  existe: parte del agrupamiento en la caja de Olson no necesita confusión.
- **Sin confusión las paredes matan:** con paredes y arranque central sin confusión, los supervivientes bajan a 16.1 (25.4 en el
  toro); con confusión, en cambio, el enjambre protege igual o mejor (35.1).
- En el torneo de fin de corrida, el mejor genoma de `ambas_con` da densidad 19.6–28.0 en las 10 réplicas; el de `centro_con`,
  2.5–32.7 (bimodal: 3 réplicas no despegan).

### Experimento central: giro × información × confusión (`barrido_giro_info`, GitHub, 12 réplicas × 1200 generaciones)
Runs 47769945159 (3°, 6°, 12°, 24°) y 47779235821 (57°). Presa retina de velocidad constante en el toro con arranque central
(`spawn_frac=0.6`). El depredador va siempre a tope y captura al contacto (`pred_const=1`); solo cambian su giro máximo por paso
y su información:
- **retina:** red neural con 12 sectores binarios (sabe dónde hay presas, no a qué distancia ni cuál es la más cercana);
- **exacta:** la misma red viendo dirección y distancia a la presa más cercana, con cerebro al azar (`pred_seed_brain=0`);
- **fija:** perseguidor boids hecho a mano que va hacia la presa más cercana.

Densidad media ± EE del último 10 % de generaciones; entre corchetes, réplicas con densidad ≥ 5 de 12.

| giro | retina sin conf. | retina con conf. | exacta sin conf. | exacta con conf. | fija sin conf. | fija con conf. |
|---|---|---|---|---|---|---|
| 3° | 1.4 [0] | **15.5** [12] | **13.3** [11] | 15.2 [12] | **17.4** [12] | 16.9 [12] |
| 6° | 0.9 [0] | **12.5** [9] | **10.2** [11] | 18.8 [12] | **16.5** [12] | 19.4 [12] |
| 12° | 0.7 [0] | 2.5 [1] | 1.5 [1] | **18.2** [12] | **14.6** [12] | 19.0 [12] |
| 24° | 0.7 [0] | 1.1 [0] | 0.6 [0] | **16.4** [12] | **12.1** [12] | 19.8 [12] |
| 57° | 0.8 [0] | 1.2 [0] | 0.5 [0] | **12.6** [12] | 0.5 [0] | **14.8** [12] |

Supervivientes (de 50) sin / con confusión: retina 26–34 / 30–40 en todos los giros; exacta 26 / 40 a 3°, 13 / 37 a 6°,
2 / 29 a 12°, 1.6 / 19 a 24°, 2.4 / 5.4 a 57°; fija 28 / 40 a 3° y baja con el giro hasta 0 / 14 a 57°.

- **Que la confusión sea necesaria depende de la información y del giro del depredador.** Con información exacta y giro lento
  (exacta a 3–6°, fija a 3–24°), el enjambre evoluciona **sin confusión** en 11–12 de 12 réplicas. Con giro rápido (exacta desde
  12°, fija a 57°) ya no: sin confusión el depredador casi extermina a la presa (1.5–2.4 supervivientes) y no hay enjambre, y con
  confusión el enjambre aparece en 12/12. La frontera se corre a giros más rápidos cuanto mejor es la persecución (exacta
  aprendida: entre 6° y 12°; fija: entre 24° y 57°).
- **Con retina, la confusión es necesaria siempre** (0 réplicas con enjambre sin ella, en los 5 giros), **pero deja de bastar si
  el depredador es ágil:** con confusión hay enjambre a 3° (12/12) y 6° (9/12, densidad 12.5, la de Olson), pero no desde 12°.
  A 12° el enjambre se forma (densidad 6.4 en la generación 100) y se erosiona (2.8 al final), como en Olson 2016.
- **Con información exacta, la confusión siempre basta** (12/12 con enjambre en los 10 casos con confusión).
- **Las capturas se concentran en presas aisladas** en casi todas las condiciones (vecinos de la víctima / media de la población
  < 1). Con confusión el sesgo es mayor con giro lento (0.43–0.52 a 3°) y se debilita con el giro (0.82–0.85 a 57°).
- **El mejor genoma de cada réplica** (torneo de fin de corrida) da el mismo mapa: retina con confusión 25.8 y 19.1 a 3° y 6°, y
  ≤ 2.8 desde 12°; exacta sin confusión 19.6 y 14.7 a 3° y 6°, y ≤ 2.1 desde 12°; fija sin confusión ≥ 15.6 hasta 24° y 0.3 a 57°.
- **Lectura para el paper:** Olson (retina, 6°) y Li (sin confusión) no se contradicen; están en regiones distintas del mismo
  mapa. Un depredador con información exacta pero poca maniobrabilidad basta para que el enjambre evolucione sin confusión; uno
  ágil la vuelve necesaria; y uno con visión gruesa la necesita siempre, aunque si es muy ágil ni siquiera con ella hay enjambre.
  El depredador de Li ve posiciones exactas y gira 2.9° (verificado), pero a velocidad 1:1 nuestro modelo no da enjambre (ronda 2).

Las corridas lanzadas el 2026-12-07 (`barrido_li`, más réplicas y fronteras) ya terminaron; ver la ronda 2 abajo.

## Ronda 2 del barrido y control de Li (2026-12-08)

Con las réplicas nuevas y la frontera (`runs/barrido_giro_info`), réplicas con enjambre sin confusión / con confusión:

- Exacta: 3° 29/30 · 12/12; 6° 29/30 · 12/12; 8° 18/20 · 20/20; 10° 7/20 · 20/20; 12° 1/30 · 12/12; 24° 0/30 · 12/12.
- Fija (boids): 24° 30/30 · 12/12; 36° 18/20 · 20/20; 45° 0/20 · 20/20; 57° 0/30 · 12/12.
- Retina: sin confusión, 0 en todas las celdas. Con confusión: 6° 24/30, 8° 15/20, 10° 6/20, 12° 6/30.

Las fronteras quedan cerca de 10° (exacta), entre 36° y 45° (fija) y entre 8° y 12° (retina con confusión).

**Control de Li (`runs/barrido_li`, exacta, `pred_speed=1`, 20 réplicas):** a 3°, 0/20 sin confusión y 2/20 con confusión; a 24°, 0/20 y 0/20. Sobreviven 37–42 de 50 presas: con la misma velocidad que la presa (y la presa girando 8° frente a 3°), el depredador casi no caza y no hay presión de selección. La reconciliación con Li no es directa; la prueba `reconciliar_li` (en curso en GitHub, corrida 47992722334) varía la velocidad (1,5 y 2), hace simétrico el giro (presa a 3°) y pone 3 depredadores.

**olson2016_largo (ia-lab, 25 000 generaciones, `prey_stop=1`, ángulo coevolutivo):** 0/10 enjambres con confusión y 0/2 sin ella; densidad 1.40 ± 0.20 frente a 0.57 ± 0.09 (p = 0.11). El ángulo de visión del depredador termina en 58° con confusión y 122° sin ella. Pararse de golpe sigue siendo una trampa evolutiva aun con 20 veces más generaciones.

## `reconciliar_li`: qué reconcilia el control 1:1 con Li (2026-12-08)

**Pregunta.** En `barrido_li` (velocidad 1:1 como Li) no hubo enjambre ni con confusión porque el depredador casi no cazaba (sobrevivían 37–42 de 50). Hipótesis: el enjambre sin confusión aparece cuando hay presión de depredación (pocas supervivientes), no por la velocidad en sí.

**Diseño.** GitHub [47992722334](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/47992722334), `experiments/reconciliar_li.json`, `runs/reconciliar_li`. Depredador exacto (`pred_controller=neural`, `pred_retina=0`) a 3°, presa retina, toro con arranque central, 20 réplicas × 1200 generaciones por condición, 240 semillas, todas completas.
- **A:** velocidad del depredador 1,5 y 2.
- **B:** giro simétrico (la presa también gira 3°, `max_turn=0.05236`) a velocidad 1 y 3.
- **C:** 3 depredadores clonales (`init_pred=3`) a velocidad 1, con giro de presa normal (8°) y simétrico.

| condición | enjambre sin conf. | superv. sin | enjambre con conf. | superv. con |
|---|---|---|---|---|
| v1, presa 8° (`barrido_li`) | 0/20 | 39.4 | 2/20 | 41.6 |
| **A** v1,5, presa 8° | 0/20 | 24.6 | **20/20** | 36.8 |
| **A** v2, presa 8° | 2/20 | 20.4 | **20/20** | 39.3 |
| v3, presa 8° (`barrido_giro_info`) | **29/30** | 26.8 | 12/12 | 39.6 |
| **B** v1, simétrico 3° | 0/20 | 40.4 | 0/20 | 42.3 |
| **B** v3, simétrico 3° | 2/20 | 17.8 | **18/20** | 34.8 |
| **C** 3 dep., v1, presa 8° | 0/20 | 30.9 | 1/20 | 33.7 |
| **C** 3 dep., v1, simétrico 3° | 0/20 | 30.0 | 0/20 | 33.7 |

Densidades medias (sin / con): A v1,5 0.85 / 15.0; A v2 2.29 / 16.9; B v1 1.59 / 2.03; B v3 3.32 / 7.36; C normal 1.28 / 2.48; C simétrico 1.18 / 1.93.

Pruebas exactas de Fisher (bilaterales):
- sin confusión, v1,5 (0/20) o v2 (2/20) frente a v3 (29/30): p = 4.5e-13 y 1.9e-10;
- sin confusión a v3, giro simétrico (2/20) frente a normal (29/30): p = 1.9e-10;
- con confusión, v1,5 (20/20) frente a v1 (2/20): p = 3.4e-9;
- con confusión a v3, simétrico (18/20) frente a normal (12/12): p = 0.52;
- 3 depredadores frente a 1 a v1 con confusión: 1/20 frente a 2/20, p = 1.

**Interpretación.**
- **Seguro: la hipótesis de la presión de depredación, en su forma simple, queda refutada.** A velocidad 1,5 sobreviven 24.6 presas, menos que a velocidad 3 (26.8), y sin embargo hay 0/20 enjambres frente a 29/30. Con giro simétrico a v3 sobreviven 17.8 y hay 2/20. Pocas supervivientes no bastan para que el enjambre evolucione sin confusión.
- **Seguro: sin confusión, el enjambre necesita un depredador mucho más rápido que la presa y una presa que gire más que él.** Por velocidad, el salto está entre 2 y 3 (0/20, 2/20, 29/30). Quitar la ventaja de giro de la presa (8° → 3°) lo elimina a v3 (29/30 → 2/20). Las dos condiciones de Li (1:1 y giro simétrico) quedan, en nuestro modelo, del lado sin enjambre.
- **Seguro: con confusión basta un depredador algo más rápido.** A v1,5 y v2 da 20/20, y a v3 sigue casi intacta con giro simétrico (18/20). A v1, con 1 o 3 depredadores, no hay enjambre en ninguna condición.
- **Seguro: 3 depredadores clonales a v1 suben la presión (30–34 supervivientes frente a 39–42) pero no producen enjambre** (0–1/20).
- **Tentativo: el enjambre de Li sin confusión no se explica por velocidad, giro simétrico ni número de depredadores.** Debe venir de lo que nuestro modelo no reproduce: aprendizaje por refuerzo en lugar de evolución, su recompensa, su percepción o su arena. Ninguno de los tres ejes probados reconcilia los resultados; en el paper conviene decirlo como diferencia abierta y no como reconciliación.
- **Tentativo: lo que cuenta es la ventaja de giro de la presa, no la presión en bruto.** Con información exacta, agruparse sin confusión paga solo cuando el depredador es rápido y gira menos que la presa (se pasa de largo), lo que encaja con la hipótesis de mecanismo del plan, punto 2. Hay que verlo con el registro de ataques.

## `frontera_larga`: convergencia del mapa a 3000 generaciones (2026-12-08)

**Diseño.** GitHub [47993320238](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/47993320238), `experiments/frontera_larga.json`, `runs/frontera_larga`. Las tres celdas de frontera del barrido, 7 réplicas (semillas 101–107) × 3000 generaciones, todas completas. Cupo en una sola etapa: los trabajos tardaron 1–4 h.

| celda | a 1200 (barrido, otras semillas) | estas semillas a 1200 | a 3000 | densidad a 3000 | superv. a 3000 |
|---|---|---|---|---|---|
| exacta 10° sin conf. | 7/20 | 5/7 | 5/7 [0.36, 0.92] | 5.51 ± 1.17 | 4.7 |
| retina 10° con conf. | 6/20 | 1/7 | 0/7 [0.00, 0.35] | 1.77 ± 0.43 | 28.2 |
| fija 36° sin conf. | 18/20 | 6/7 | 7/7 [0.65, 1.00] | 9.25 ± 0.47 | 3.5 |

Corchetes: IC de Wilson al 95 %. Medidas sobre el último 10 % de generaciones (1080–1199 y 2700–2999).

**Interpretación.**
- **Seguro: el mapa está convergido a 1200 generaciones.** De 21 semillas, 19 quedan en la misma clase entre 1200 y 3000. Las dos que cambian van en sentidos opuestos: fija 104 forma enjambre tarde y retina 106 lo pierde. Ninguna diferencia frente al barrido a 1200 es significativa (Fisher: p = 0.19, 0.15 y 1).
- **Seguro: en retina 10° con confusión el enjambre es transitorio.** Varias semillas pasan por densidades de 10–15 en algún tramo de 100 generaciones y vuelven a 1–3. Es el mismo "se forma y se erosiona" que a 24°: la frontera de la retina con confusión es inestable, no lenta.
- **Tentativo:** en exacta 10° sin confusión, 5/7 contra 7/20 sugiere que algo de enjambre llega tarde, pero estas semillas ya daban 5/7 a 1200: es variación entre semillas, no evolución lenta.

## Mecanismo del paper 1: prueba de cruce y registro de ataques (local, 2026-12-08)

**Pregunta:** sin confusión, ¿por qué agruparse protege del perseguidor exacto que gira lento, y deja de proteger cuando gira rápido? ¿Y por qué la frontera del perseguidor fijo (36–45°) está tan lejos de la del exacto aprendido (cerca de 10°)?

**Montaje** (`scripts/mecanismo_cruce.py`, datos en `runs/mecanismo/cruce.csv`, resumen con `scripts/mecanismo_analisis.py`):
- **Presas:** los 51 genomas medianos del barrido (`viewer/genomes/rnbar_*_prey.txt`, con y sin enjambre, de todas las celdas).
- **Depredadores:** el de cada celda "sin confusión" (`rnbar_<info>_<giro>_sin_pred.txt`), con los parámetros de esa celda.
- **Evaluación:** 21 depredadores × 51 presas × 20 partidas, sin confusión. Tardó unos 6 minutos.
- **Presas agrupadas:** densidad ≥ 5 en esas partidas (29 de 51); dispersas, el resto (22).
- **Registro de ataques:** opción nueva `build/eval --ataques archivo.csv`, que solo agrega salida (sin ella, la salida es idéntica a la de HEAD; regresión 11/11). Reconstruye el blanco igual que `World::perceive`: la presa más cercana visible, que es sobre la que se intenta la captura. Mide:
  - **acercamiento:** el depredador llega a menos de 10 del blanco. Termina en captura o en **pasada de largo**, si el blanco cambia o se aleja a más de 30;
  - **cambio de blanco:** el blanco pasa a otra presa sin que la anterior haya sido capturada;
  - **clase de la víctima:** sola (sin vecinos a menos de 30), de borde (sus vecinos caben en un semiplano) o de centro.

**Lo que paga agruparse**, en supervivientes de 50. "Paga" es la media de las agrupadas menos la de las dispersas, y r es la correlación densidad–supervivientes en las 51 presas:

| depredador | 3° | 6° | 8° | 10° | 12° | 24° | 36° | 45° | 57° | frontera evolutiva |
|---|---|---|---|---|---|---|---|---|---|---|
| exacta: paga (r) | +18.4 (0.96) | +8.7 (0.90) | +2.5 (0.50) | **+0.1** (0.04) | −0.3 | −0.3 | — | — | 0.0 | cerca de 10° |
| fija: paga (r) | +19.8 (0.99) | +25.4 (1.00) | — | — | +17.7 | +10.3 | +3.6 (0.97) | **+0.5** | 0.0 | entre 36° y 45° |
| retina: paga | +11.6 | −12.4 | +7.1 | −23.8 | −14.8 | −26.7 | — | — | +14.9 | sin enjambre en ninguna celda |

- **El cambio de signo coincide con la frontera evolutiva** en los dos depredadores con información exacta. El exacto deja de pagar a 10° y el fijo entre 36° y 45°, justo donde el enjambre sin confusión deja de evolucionar (7/20 a 10° y 18/20 → 0/20 entre 36° y 45°). La prueba de cruce reproduce el mapa sin evolución.

**Cómo caza cada depredador.** Las cifras son por partida, contra las presas agrupadas:

| | exacta 3° | 6° | 10° | 24° | fija 3° | 6° | 12° | 24° | 36° | 45° |
|---|---|---|---|---|---|---|---|---|---|---|
| acercamientos | 64 | 156 | 167 | 145 | 78 | 93 | 115 | 129 | 144 | 147 |
| capturas | 15.8 | 40.4 | 49.5 | 49.7 | 17.9 | 24.3 | 32.3 | 39.6 | 46.4 | 49.5 |
| capturas por acercamiento | 0.25 | 0.26 | 0.30 | 0.34 | 0.23 | 0.26 | 0.28 | 0.31 | 0.32 | 0.34 |

- **Las pasadas de largo son el efecto del grupo.** Contra presas agrupadas, solo el 21–36 % de los acercamientos termina en captura, con cualquier depredador y cualquier giro. Contra presas dispersas, el 64–95 %: ahí casi cada acercamiento es una captura, unos 55 acercamientos por partida para unas 50 capturas.
  - **Cambio de blanco:** el blanco es la presa más cercana, y en el grupo cambia de una a otra. Hay de 2 a 9 cambios por captura, más con giro lento.
- **El giro decide cuántas veces puede volver a intentarlo.** Lo que cambia con el giro no es la eficacia de cada acercamiento, sino cuántos acercamientos logra el depredador.
  - **Radio de giro:** un depredador que va a 3 por paso necesita un radio de 3/θ para volver: 57 a 3°, 29 a 6° y 7 a 24°.
  - **Exacta:** a 3° hace 64 acercamientos y mata 16; a 6°, 156 y mata 40. Desde 10° hay acercamientos de sobra (unos 160) y caza a las 50 presas aunque fallen 7 de cada 10.
  - **Cuándo paga agruparse:** cuando cada pasada de largo cuesta caro, es decir, cuando el depredador gira lento.
- **Por qué la frontera del fijo está más lejos:** con el mismo giro, el fijo vuelve a acercarse mucho menos que el exacto aprendido (93 frente a 156 acercamientos a 6°, 129 frente a 145 a 24°). Con la misma eficacia por acercamiento, el fijo necesita un giro de unos 36–45° para lograr los acercamientos que el exacto logra con 10°.
  - **Por qué lo hace mejor el aprendido:** la evolución le enseñó a recuperar la persecución tras fallar (el fijo siempre gira a tope hacia la más cercana). Esto es tentativo: no lo hemos visto trayectoria por trayectoria.
- **Dónde caen las capturas:** en todas las celdas, las víctimas tienen menos vecinos que la media (víctima/población 0.78–0.90 con información exacta). Entre el 38 % y el 51 % estaban solas, entre el 40 % y el 48 % en el borde y solo entre el 10 % y el 17 % en el centro. Con la misma regla de captura y `pred_const=1`, el grupo protege al centro sin confusión. Esto también responde a que el efecto no es solo "modo de ataque": el depredador ataca siempre a la más cercana, y la protección sale de la geometría de la persecución.
- **Retina, sin confusión:** agruparse no paga de forma consistente. El signo cambia de una celda a otra, y a veces el grupo es una trampa (a 10° y 24° las agrupadas sobreviven 0.3–1.9 frente a unas 26 las dispersas).
  - **Presión de depredación débil:** las dispersas sobreviven 23–28 contra cualquier depredador de retina. Hay poca presión para defenderse y nada empuja hacia el grupo; con confusión, el grupo sí paga, y por eso la confusión es necesaria con retina.
  - **Las víctimas de grupo son más centrales:** 20–35 % de centro frente a 10–17 % con información exacta. Es tentativo, pero apunta a que la retina binaria lleva al depredador hacia donde se iluminan más sectores, es decir, hacia el grupo.

**Seguro:** el cambio de signo de lo que paga agruparse coincide con las dos fronteras evolutivas; agruparse reduce la eficacia de cada acercamiento a una cuarta parte con cualquier giro; con giro rápido, el depredador compensa con más acercamientos.
**Tentativo:** que la pasada de largo venga del cambio de blanco dentro del grupo (falta un control con `pred_lock=1`), que el exacto aprendido recupere mejor la persecución (falta verlo en trayectorias del visor) y la interpretación de retina (los depredadores de retina son cerebros idiosincrásicos, uno por celda).
- **Limitaciones:** agrupadas y dispersas son genomas distintos (también pueden diferir en cómo huyen); los umbrales de 10 y 30 del acercamiento son arbitrarios; se usó un solo depredador por celda (la mediana).

## Paper 2: piloto de oclusión (`oclusion_piloto`, local, 2026-12-08)

Presa `rays` (24 sectores en 180°, red recurrente de 8 ocultas, `prey_accel=0.05`) contra depredador fijo boids de 6°, sin confusión, arranque central; 2 réplicas × 400 generaciones por condición (`experiments/oclusion_piloto.json`, `runs/oclusion_piloto`, commit f0c1279). Condiciones: oclusión sí/no × la presa ve al depredador a 100 (normal) o a 25 (`_corto`, control positivo).

**Enjambre:** 8/8 réplicas (densidad 6,1–7,4; 12–15 supervivientes). Oclusión frente a transparente: p_perm = 0,33 en densidad.

**Lesiones** (`build/eval --reps 10` sobre el mejor genoma; densidad / supervivientes, media de las 2 semillas):

| condición | intacta | sin congéneres (`ray_lesion 1`) | sin depredador (`ray_lesion 2`) |
|---|---|---|---|
| oclusion | 9,2 / 20,0 | 0,9 / 2,0 | 9,5 / 21,0 |
| transparente | 9,4 / 18,5 | 0,8 / 0,4 | 9,7 / 21,0 |
| oclusion_corto | 11,7 / 20,6 | 0,8 / 4,6 | 12,1 / 20,3 |
| transparente_corto | 8,6 / 18,5 | 0,9 / 0,3 | 8,5 / 16,9 |

**Reacción al depredador cercano** (giro de huida por paso; positivo = se aleja):

- *Cerca y lo ve:* solo las presas con oclusión giran para huir (+0,4 a +1,3°, las 4 réplicas); las transparentes, de −0,6 a 0°. Pero con `ray_lesion 2` el giro casi no cambia (p. ej. +1,25 → +0,91), así que no es una respuesta al depredador sino un efecto de la geometría del grupo.
- *Cerca sin verlo:* negativo en todas (−0,3 a −1,5°) e igual con `ray_lesion 2`: es la línea base del movimiento en grupo, no una reacción. No hay rastro de respuesta social al depredador invisible.
- *Δvelocidad:* ≈ 0 en todo; la presa va a tope (velocidad 0,99) y no usa la aceleración.

**Lectura (n=2, provisional):** el montaje funciona (la presa evoluciona enjambre, las métricas responden y las lesiones separan los canales), pero la presa **no usa las entradas del depredador**: cortarlas no cambia ni la densidad ni la supervivencia. La supervivencia depende entera de los congéneres (agruparse), que es lo que el paper 1 predice contra un depredador fijo de 6° sin confusión. Con ese depredador, detectarlo no paga, y la pregunta del paper 2 (detección social bajo oclusión) no se puede contestar. Además la métrica de reacción tiene una línea base de movimiento en grupo distinta de cero: hay que reportarla como intacta − `ray_lesion 2`.

### Pilotos 2–5 del paper 2: buscar dónde detectar al depredador paga (local, noche del 2026-12-08)

Mismo montaje que `oclusion_piloto` (presa `rays`, depredador fijo boids sin confusión, arranque central, `prey_accel=0.05`), variando al depredador. Evaluación con `scripts/eval_lesiones.py` (`build/eval --reps 10`; "usa al depredador" = con `ray_lesion 2` las supervivientes caen ≥ 5).

**¿En el paper 1 la presa reacciona al depredador?** Casi no. Con `build/eval` sobre `barrido_giro_info` (semillas 1–4), en las celdas con enjambre (fija 6° sin y con confusión, retina 6° con, fija 45° con), el giro de huida cuando la presa ve al depredador es de −0,3 a −2,3° (no se aleja; gira hacia el grupo), igual o más negativo que cuando no lo ve. Solo la presa dispersa de fija 57° sin confusión huye (+0,3 a +1,0°), y la exterminan igual. La defensa del paper 1 es el grupo, no la detección.

| piloto | depredador | gen. | n | resultado |
|---|---|---|---|---|
| 2 | velocidad 3, giro 36° y 45° | 400 | 2 por celda × oclusión sí/no | casi exterminio (0–1 supervivientes); no usa al depredador |
| 3 | velocidad 1,5 y 2 × giro 6° y 24°, con oclusión | 400 | 2 | a 24° o velocidad 2, sin uso; a 1,5 y 6°, una semilla lo usa (24 → 10) |
| 4 | velocidad 1,5, giro 6°, oclusión × alcance 100/25 | 1200 | 10 (normal), 2 (corto) | ver abajo |

**Piloto 4 (`runs/oclusion_piloto4`), alcance normal, n=10:**

- Enjambre (densidad ≥ 5): oclusión 1/10 (dens 2,55 ± 0,54), transparente 0/10 (1,53 ± 0,38); supervivientes 13,3 y 12,0.
- **Usa al depredador:** oclusión 3/10 (s1, s5, s6: 25,3 → 11,4; 30,7 → 17,0; 20,7 → 9,9); transparente 3/10 (s2, s5, s7: 29,3 → 13,5; 18,5 → 8,8; 19,7 → 11,6). Las mejores presas del piloto son de este tipo.
- **Estrategia:** grupo flojo (densidad 1,3–7) que, con el depredador cerca, gira *hacia* él (giro de huida −2,2 a −3,2°) y se le escapa por dentro de la curva, porque gira 8° frente a 6° (parecido al "efecto fuente"). Con `ray_lesion 1` esa maniobra se apaga aunque la presa siga viendo al depredador (−2,6 → −0,2°): es una maniobra relativa al grupo.
- **Reacción al depredador cercano no visto, parte que depende del depredador (intacta − `ray_lesion 2`):** −1,55, −1,33, −0,94° con oclusión; −1,15, −1,49, −1,76° en transparente. Sin diferencia. `ray_lesion 2` corta también la memoria de la red, así que no separa información social de memoria.
- Otras estrategias: oclusión s2 se queda quieta el 83 % del tiempo en grupo denso (densidad 10) y no usa al depredador; varias réplicas quedan dispersas (densidad < 1, 12–15 supervivientes) y no usan nada.
- **Alcance corto (25):** 0/4 usan nada; a velocidad 1,5 ver al depredador a 25 no deja tiempo de reaccionar.

**Lectura:** el régimen velocidad 1,5 + 6° es el primero donde detectar al depredador paga, y las presas que lo aprovechan dependen además de los congéneres. Pero con n=10 la oclusión no cambia ni la frecuencia de esa estrategia ni la reacción al depredador no visto. Para contestar el paper 2 falta (1) una lesión que separe información social de memoria y (2) más réplicas en este régimen.

**Piloto 5 (`runs/oclusion_piloto5`, 16 ocultas, velocidad 1,5 y 6°, 4 semillas × 1200 gen.):** peor que con 8 ocultas. Enjambre 0/4 y 0/4; densidad 0,59 (oclusión) y 1,56 (transparente), p_perm = 0,14; 0/8 réplicas usan al depredador y casi todas quedan dispersas con 13–16 supervivientes. Con el doble de pesos la evolución va más lenta; en 1200 generaciones la capacidad de la red no es el límite.

### Lesión fina `ray_lesion_near` sobre el piloto 4 (2026-12-08)

Parámetro nuevo (commit de este día): con `ray_lesion_near=1` las entradas de congéneres se ponen a cero **solo en los pasos en que el depredador está a < 60 y la presa no lo ve**; con `=2`, solo cuando lo ve (control). Se combina con `ray_lesion 2` para separar información social de memoria. Índice social = [noVe(intacta) − noVe(near1)] − [noVe(les2) − noVe(les2+near1)], en grados por paso; negativo = la parte de la reacción al depredador oculto que depende del depredador necesita a los vecinos. `scripts/eval_lesion_fina.py`, `--reps 10`.

Las 6 presas que usan al depredador (supervivientes intacta / near1 / near2 / sin depredador; índice):

| réplica | intacta | near1 (oculto) | near2 (visto) | les2 | índice |
|---|---|---|---|---|---|
| oclusión s1 | 25,3 | 11,2 | 12,5 | 11,4 | −1,36° |
| oclusión s5 | 30,7 | 17,9 | 17,1 | 17,0 | −1,13° |
| oclusión s6 | 20,7 | 10,8 | 14,6 | 9,9 | −1,15° |
| transparente s2 | 29,3 | 11,2 | **29,4** | 13,5 | −1,23° |
| transparente s5 | 18,5 | 7,5 | 11,5 | 8,8 | −1,88° |
| transparente s7 | 19,7 | 15,0 | **29,2** | 11,6 | +0,77° |

En las 14 que no usan al depredador el índice está entre −0,3 y +0,4° y near1 casi no cambia la supervivencia.

**Lectura:**
- **Sí hay dependencia social para el depredador no visto.** En las 6 presas que usan al depredador, cortar a los vecinos solo mientras el depredador está cerca y oculto baja la supervivencia hasta el nivel de no ver al depredador nunca. En 5/6 el índice es de −1,1 a −1,9°.
- **Pero no es exclusiva de la oclusión.** Aparece igual en transparente, donde "no lo ve" significa que el depredador está detrás, fuera de los 180° del campo visual. El punto ciego trasero ya crea dependencia social; transparente-con-180° no es un control sin dependencia.
- **En oclusión no se separa de la maniobra de grupo:** near2 (cortar vecinos cuando sí lo ve) también baja la supervivencia. En transparente s2 y s7 la disociación es limpia: near2 no daña (29,4 y 29,2), near1 sí.
- **Siguiente paso propuesto:** el control correcto para el paper 2 es visión panorámica de 360°. En transparente-360° la presa siempre ve al depredador dentro de su alcance; con oclusión-360° los únicos puntos ciegos son los cuerpos de los congéneres. Requiere un parámetro nuevo (semiángulo de visión de la presa `rays`; hoy fijo a 90° en `olson_main.cpp`).

### En curso: ronda `oc_*` del paper 2 (GitHub 48143716587, lanzada el 2026-12-08 19:35 UTC)

Los cinco cambios de diseño del informe de literatura (`research_notes/informacion_social_oclusion.md` §9), en el régimen del piloto 4 (depredador a velocidad 1,5 y 6°), cada uno con oclusión y transparente, 12 réplicas × 1200 generaciones: `oc_campo` (180°, 335°, 360° con 24 y 48 sectores), `oc_opacidad` (radio visual 4 y 8, 100 presas), `oc_ataque` (depredador desde la esquina a velocidad 1,5 y 2), `oc_sobresalto` (canal de cambio, arranque rápido y ambos), `oc_ruido`. 78 trabajos; fin estimado hacia las 06:00 UTC del 2026-12-09. Comprobación previa: con 360° transparente la fracción de pasos con depredador cerca y oculto es 0, con oclusión no (y crece con `ray_body`).

### Piloto `oclusion_inercia`: masa 4 en presa y depredador (local, 2026-12-08)

Diseño `experiments/oclusion_inercia.json`: rays a 360° y 24 sectores, depredador a velocidad 1,5 y 6°, `prey_mass=4`, `pred_mass=4`, 4 réplicas × 1200 gen. Commit del motor b1a3cbb.

| condición | sem | superv. intacta | near1 | near2 | les2 | índice social | frac. cerca-oculto |
|---|---|---|---|---|---|---|---|
| m4_oc | s1 | 35,5 | 33,3 | 41,6 | 15,6 | +0,56° | 0,10 |
| m4_oc | s2 | 24,5 | 26,1 | 27,1 | 15,3 | −1,01° | 0,12 |
| m4_oc | s3 | 23,4 | 26,0 | 19,9 | 17,3 | +0,23° | 0,09 |
| m4_oc | s4 | 29,7 | 31,8 | 34,4 | 18,1 | −0,57° | 0,04 |
| m4_tr | s1 | 32,8 | 32,8 | 36,0 | 17,6 | 0 | 0 |
| m4_tr | s2 | 20,8 | 21,5 | 19,6 | 14,9 | 0 | 0 |
| m4_tr | s3 | 24,2 | 24,0 | 27,7 | 17,4 | +0,30° | 0 |
| m4_tr | s4 | 17,0 | 17,0 | 19,0 | 17,3 | 0 | 0 |

Densidad: 0,94 ± 0,17 (oclusión) frente a 0,86 ± 0,13 (transparente), p_perm = 0,72; ninguna forma enjambre.

- **La inercia generaliza el uso del depredador:** 7/8 réplicas pierden supervivencia con `ray_lesion 2`; sin inercia (piloto 4, 180°) eran ~3/10.
- **No aparece información social:** cortar congéneres solo con el depredador cerca y oculto (near1) no baja la supervivencia con oclusión; el índice social queda dentro de ±1°. Los giros de huida siguen siendo negativos (hacia el depredador, la maniobra de meterse en su curva).
- near2 (cortar congéneres cuando sí lo ve) a veces *sube* la supervivencia (s1: 41,6 frente a 35,5).
- Falta comparar con `oc_campo` f360 (misma condición sin inercia) de la ronda 48143716587.

### Ronda `oc_*`, parcial: `oc_campo` (GitHub 48143716587, bajada el 2026-12-09 ~03:00 UTC, 41/79 trabajos)

Trabajos terminados bajados con `gh run download -p 'part-*'` a `runs/gh_dl/48143716587` y fusionados sin pisar (160 semillas, 0 conflictos). Falló un trabajo (`oc_sobresalto arranque_oc` 9–12, sin paso fallido, ~2 h: runner perdido; relanzar con `gh run rerun --failed` al terminar). Lesión fina completa en `runs/oc_campo_lesion_fina.txt`.

| condición | n | enjambre | densidad | superv. |
|---|---|---|---|---|
| f180_oc | 12 | 1/12 | 2,02 ± 0,50 | 12,3 |
| f180_tr | 12 | 1/12 | 2,51 ± 0,56 | 12,6 |
| f335_oc | 12 | 1/12 | 1,99 ± 0,55 | 13,2 |
| f335_tr | 8 | 0/8 | 1,91 ± 0,49 | 13,4 |
| f360_oc | 12 | 0/12 | 0,98 ± 0,23 | 12,4 |
| f360_tr | 8 | 0/8 | 0,89 ± 0,16 | 12,9 |
| f360n48_oc | 12 | 0/12 | 1,45 ± 0,41 | 13,1 |
| f360n48_tr | 8 | 0/8 | 2,28 ± 0,55 | 14,0 |

- **Índice social ≈ 0 con oclusión en todos los campos** (|índice| < 1,3° en las 48 semillas con oclusión). Los valores grandes en transparente-360° (−7°) salen de n casi cero pasos y son ruido; ahí la fracción cerca-oculto es 0, como debe.
- **near1 sí baja la supervivencia en varias semillas** (f180_oc s1, s8, s10; f335_oc s1, s2; f360_oc s11; f360n48_oc s4, s5: p. ej. 24,3 → 11,5), **pero igual con `ray_lesion 2`** (les2 24,2 → les2+n1 11,4). Lo que pierden no es información del depredador sino la cohesión del grupo durante el ataque: cortar a los vecinos con el depredador cerca rompe la maniobra aunque la presa no vea al depredador. Las semillas con ese efecto tienen fracción cerca-oculto alta (0,6–0,7), es decir, grupos densos.
- **El campo de 180° crea mucho más tiempo cerca-y-oculto** (0,45–0,78) que 360° con oclusión (0,03–0,1 salvo grupos densos), por el punto ciego trasero, como ya se vio en el piloto 4.
- **Inercia frente a sin inercia (360°, oclusión):** sin inercia la supervivencia intacta es ~13–21 y pocas semillas usan al depredador, con diferencias de 3–5 presas frente a les2 (s2, s5, s10); con masa 4 (`oclusion_inercia`) es 23–36 y 4/4 lo usan, con diferencias de 6–20. La inercia hace mucho más útil la información del depredador, aunque parte de la subida se debe a que el depredador también gira peor.

### Piloto `oclusion_masa_asim`, mitad con depredador de masa 6 (local, 2026-12-09)

Presa masa 2, depredador masa 6, resto como `oclusion_inercia`. Supervivientes intacta / sin depredador (`ray_lesion 2`): oclusión 34–39 / 19–25; transparente 26–43 / 19–23. Las 8 réplicas usan al depredador (la supervivencia más alta hasta ahora), pero near1 no cambia nada (índice social +0,7° con oclusión, signo contrario al esperado) y cerca-y-oculto es 4–9 %. La mitad con depredador de masa 10 se evalúa al terminar (`runs/oclusion_masa_asim_lesion_fina.txt`).

### En curso: ronda `oc_masa` (GitHub 48247073515, lanzada el 2026-12-09 06:51 UTC)

Masa asimétrica (presa 2, depredador 6) × {base, ruido `ray_pred_miss` 0,5, `ray_body` 6, `ray_delta`} × oclusión/transparente, 12 réplicas × 1200 gen., 24 trabajos; más la repetición de `oc_sobresalto arranque_oc` 9–12.

### Rondas `oc_*` y `oc_masa` completas (GitHub 48143716587 y 48247073515; análisis del 2026-12-09)

Bajadas con `gh run download -p 'part-*'` y fusionadas sin pisar (408 semillas en total, 0 conflictos). `oc_opacidad n100` quedó a medias (la etapa 2 no se encadenó porque un trabajo de la ronda falló); relanzada como etapa 2 en [48384649631](https://github.com/AaronUgalde/SwarmConfusion/actions/runs/48384649631). La repetición de `oc_sobresalto arranque_oc` 9–12 ya está. Lesión fina de cada diseño en `runs/<diseño>_lesion_fina.txt`.

Resumen por condición (12 réplicas salvo donde se indica; "usan" = intacta − `ray_lesion 2` ≥ 5; "social" = réplicas donde el daño de near1 menos el de near1 sin entradas de depredador es ≥ 4 supervivientes; oculto = fracción de pasos con el depredador cerca y no visible):

| diseño | condición | superv. intacta | sin depredador | usan | social | índice | oculto |
|---|---|---|---|---|---|---|---|
| oc_campo | f180_oc / _tr | 17,9 / 18,3 | 15,6 / 15,7 | 3 / 2 | 3 / 2 | −0,2 / −0,3° | 0,68 / 0,54 |
| oc_campo | f360_oc / _tr (n=8) | 16,2 / 17,5 | 14,1 / 13,7 | 1 / 3 | 0 / 0 | ≈0 | 0,15 / 0 |
| oc_opacidad | cuerpo4_oc / _tr | 18,5 / 18,3 | 17,8 / 14,2 | 1 / 4 | 1 / 0 | ≈0 | 0,47 / 0 |
| oc_opacidad | cuerpo8_oc / _tr | 16,5 / 16,2 | 15,1 / 15,6 | 1 / 0 | 0 / 0 | ≈0 | 0,23 / 0 |
| oc_ataque | fuera_v15_oc / _tr | 16,7 / 19,5 | 15,2 / 16,4 | 2 / 4 | 0 / 0 | ≈0 | 0,18 / 0 |
| oc_ataque | fuera_v2_oc / _tr | 20,6 / 19,8 | 20,0 / 18,2 | 0 / 0 | 0 / 0 | ≈0 | 0,59 / 0 |
| oc_sobresalto | delta_oc / _tr | 19,4 / 16,5 | 16,6 / 13,3 | 3 / 2 | 0 / 0 | ≈0 | 0,28 / 0 |
| oc_sobresalto | arranque_oc / _tr | 20,5 / 19,3 | 14,7 / 14,7 | 6 / 4 | 0 / 0 | ≈0 | 0,07 / 0 |
| oc_ruido | ruido_oc / _tr | 15,6 / 16,3 | 14,5 / 15,5 | 0 / 0 | 0 / 0 | ≈0 | 0,13 / 0 |
| oc_masa | base_oc / _tr | 32,7 / 33,6 | 22,1 / 22,4 | 11 / 10 | 2 / 0 | +0,3° | 0,07 / 0 |
| oc_masa | ruido_oc / _tr | 26,9 / 30,2 | 22,6 / 23,4 | 5 / 8 | 0 / 0 | ≈0 | 0,08 / 0 |
| oc_masa | cuerpo6_oc / _tr | 32,3 / 33,9 | 22,5 / 22,5 | 10 / 12 | 0 / 0 | ≈0 | 0,12 / 0 |
| oc_masa | delta_oc / _tr | 33,3 / 36,1 | 22,5 / 22,6 | 11 / 12 | 0 / 0 | ≈0 | 0,07 / 0 |
| local | p2d10_oc / _tr (n=4) | 37,3 / 40,0 | 27,6 / 29,9 | 4 / 4 | 0 / 0 | ≈0 | 0,06 / 0 |

Enjambres (densidad ≥ 5): solo `fuera_v2` (depredador que nace en la esquina, velocidad 2): oclusión 4/12, transparente 8/12; en todo lo demás 0–1/12.

**Lectura:**

1. **Ninguna variante produce información social sobre el depredador.** Fuera del campo de 180° (cuyo punto ciego trasero ya crea dependencia, igual con y sin oclusión), el efecto social específico es 0 en casi todas las réplicas; las 2 de `oc_masa base_oc` (s5, s6) están al nivel del ruido de 10 partidas.
2. **La oclusión no cambia ni el uso del depredador ni la supervivencia** en ninguna variante: los pares `_oc`/`_tr` son iguales dentro del ruido.
3. **La masa asimétrica es la palanca más fuerte para que detectar al depredador pague:** 10–12/12 réplicas lo usan y sobreviven ~33 frente a 16–20 sin masa. El arranque (`prey_burst`) también lo sube (6/12).
4. **El ruido (camuflaje) no empuja hacia los vecinos sino a abandonar al depredador:** con `ray_pred_miss` 0,5 lo usan menos (masa: 5/12 con oclusión, 8/12 transparente; sin masa: 0/12).
5. **Cuando near1 daña (cuerpo4_oc, fuera_v2_oc: −5,6), daña igual sin entradas de depredador:** es cohesión del grupo durante el ataque, no aviso.
6. **Diagnóstico:** con oclusión a 360° el depredador está cerca y oculto solo 6–15 % del tiempo, y la presa reacciona a tiempo cuando lo ve. Los pasos ocultos casi no cuestan, así que el aviso social no se selecciona. Falta saber si es porque no paga o porque la búsqueda (1200 gen., pop 60) no lo encuentra: prueba de invasión con una regla social puesta a mano.

### `oc_opacidad n100` (100 presas), parcial (etapa 2 en GitHub 48384649631, 2026-12-09 20:15 UTC)

Evaluadas las semillas terminadas: oclusión 1–8 y transparente 9–12; faltan oclusión 9–12 y transparente 1–8 (tres trabajos aún corriendo). Supervivientes de 100.

- Intacta 49,6–52,6 (oclusión) y 47,4–52,8 (transparente); sin depredador (`ray_lesion 2`) 44–54. Usan al depredador (≥ 5) solo 3/8 con oclusión (s1, s6, s7) y 0/4 transparente; la ganancia es chica (5–7,5 presas de 100).
- Ninguna dependencia social: near1 no daña más de lo que daña sin entradas de depredador; índice social dentro de ±0,7°.
- Cerca-y-oculto 0,10–0,17 con oclusión: el doble de presas apenas sube el tiempo oculto frente a 50 presas (0,06–0,15), porque la presa evoluciona a dispersarse (densidad 1–2; solo s2 llega a 5).
- Lectura: más presas no basta; sin grupos densos la oclusión casi no tapa al depredador.

### Piloto `oc_heading` (GitHub 48396183477 + etapa 2 48450196485, analizado el 2026-12-10)

Confusión + masa asimétrica (presa 2, depredador 6) + `ray_heading` (rumbo de los vecinos visible). Condiciones: `hd` (velocidad 1,5), `sin` (igual sin rumbo) y `hd_v3` (velocidad 3), cada una con oclusión y transparente; 8 réplicas × 1200 gen., 12 trabajos.

**Resultados de `oc_heading`** (8 réplicas por condición; `runs/oc_heading_lesion_fina.txt`, `runs/oc_heading_lesion_rumbo.txt`):

| condición | enjambre | densidad | superv. intacta | sin congéneres (les1) | sin depredador (les2) | sin rumbo (les16) | cerca-oculto |
|---|---|---|---|---|---|---|---|
| hd_oc | 6/8 | 5,6 | 38,0 | 22,6 | 38,1 | 34,8 | 0,50–0,65 |
| hd_tr | 4/8 | 4,4 | 35,4 | 22,5 | 34,8 | 33,0 | 0 |
| sin_oc | 6/8 | 5,4 | 37,9 | 21,5 | 38,2 | — | 0,44–0,70 |
| sin_tr | 6/8 | 5,3 | 39,0 | 24,7 | 38,6 | — | 0 |
| hd_v3_oc | 7/8 | 6,8 | 39,8 | 13,4 | 39,4 | 37,5 | 0,42–0,73 |
| hd_v3_tr | 7/8 | 6,4 | 38,7 | 17,4 | 38,8 | 37,1 | 0 |

(supervivencias: media de las 8 réplicas con `build/eval --reps 10`; la tabla de enjambres usa el promedio de las últimas generaciones.)

1. **La confusión da los grupos (eslabón 1) y con oclusión el depredador cercano queda oculto la mitad del tiempo (eslabón 3),** contra 6–15 % sin grupos.
2. **Pero la presa deja de usar al depredador (se rompe el eslabón 2):** `ray_lesion 2` no cambia la supervivencia en ninguna réplica (38,1 frente a 38,0). Cortar congéneres la hunde (13–25) y deshace el grupo (densidad ~1). Es la defensa del paper 1: con confusión el grupo basta y detectar no paga, aun con masa asimétrica.
3. **El canal de rumbo se usa, pero para la cohesión, no para el aviso:** `ray_lesion 16` baja la supervivencia ≥ 5 en 5/24 réplicas con rumbo (hd_oc s2, s7; hd_tr s1, s2; hd_v3_oc s4), y en ellas cae la densidad (p. ej. hd_tr s1 15,0 → 3,9; hd_oc s7 9,5 → 3,6). No sube la frecuencia de enjambre frente a `sin` (6/8 en ambos con oclusión).
4. **Índice social ≈ 0 en todas.** near1 baja la supervivencia en varias réplicas con oclusión, pero igual sin entradas de depredador (p. ej. hd_oc s1: 35,1 → 28,7 y les2 35,4 → 27,2): es cohesión.

**Lectura:** los eslabones 1 y 2 parecen excluirse. Cuando el grupo protege (confusión), detectar al depredador no se selecciona; cuando detectar paga (masa sin confusión), las presas se dispersan. Siguiente paso propuesto: confusión graduada (`confusion_k` 0,1–0,5) para buscar un punto intermedio donde el grupo proteja a medias y detectar siga pagando.

**`oc_opacidad n100` completo** (`runs/oc_n100_resto_lesion_fina.txt`): las 12 réplicas restantes confirman lo parcial. Usan al depredador ≥ 5 en 2/4 (oclusión 9–12) y 3/8 (transparente 1–8), índice social ≈ 0. Dos réplicas con oclusión (s9, s10) forman grupo y llegan a 0,64 de cerca-oculto, sin dependencia social.

### Prueba de invasión: regla social puesta a mano (local, 2026-12-10)

Parámetros nuevos del motor (solo para evaluar, apagados por defecto; regresión 11/11): `inv_frac` (fracción de presas mutantes, aquí 0,2 = 10 de 50), `inv_rule` (0 = mutantes sin regla, control; 1 = copian el giro del vecino visible que más giró en el paso anterior; 2 = igual, pero solo cuando ellas mismas no ven al depredador) e `inv_thresh` (giro mínimo del vecino, rad/paso). `build/eval` reporta la fracción superviviente de mutantes y de residentes en las mismas partidas. Script: `scripts/eval_invasion.py`. Ventaja = mutante − residente, menos la del control (regla 0) de la misma réplica.

**Pasada 1 (20 partidas por genoma; `runs/oc_masa_invasion.txt`, `runs/oc_heading_invasion.txt`):**

| régimen | regla 1 (copiar siempre) | regla 2 (copiar solo sin ver al depredador) |
|---|---|---|
| oc_masa base_oc (12) | −7 a −9 pp (p < 0,01) | +2 a +5 pp (umbral 0,04: p = 0,04) |
| oc_masa base_tr (12) | −14 a −16 pp | −2 a −3 pp |
| oc_heading hd_oc / hd_tr / sin_oc (8 c/u) | −21 a −30 pp | −11 a −23 pp |

**Confirmación (100 partidas por genoma, solo `oc_masa`; `runs/oc_masa_invasion_100.txt`):** regla 2 con oclusión +1,5 pp (umbral 0,04; 8/12 réplicas positivas; p = 0,35) y +1,1 pp (0,08); transparente −1,4 y −0,8 pp; oclusión − transparente +2,9 pp (p_perm = 0,12) y +1,9 pp (p = 0,35). El control queda en +0,3 pp.

**Lectura:**

1. **Copiar siempre al vecino perjudica en todos los regímenes:** tapa la propia reacción al depredador.
2. **Copiar solo cuando no se ve al depredador da, como mucho, una ventaja chica con oclusión (~1–3 pp) y ninguna en transparente.** La dirección es la de la hipótesis, pero con 100 partidas no es significativa; el +4–5 pp de la pasada 1 era en parte ruido (y se probaron 3 umbrales).
3. **Hay heterogeneidad:** en tres réplicas con oclusión (s7, s10, s12) la ventaja es de +5 a +10 pp en las dos pasadas.
4. **En los enjambres con confusión copiar siempre perjudica,** porque los residentes no reaccionan al depredador y sus giros no llevan información.
5. **Conclusión provisional:** la falta de información social no parece un fallo de búsqueda; en estos regímenes la regla social sencilla paga poco o nada, y solo con oclusión. Para que pague haría falta que la señal de los vecinos sea más informativa (residentes que reaccionen más fuerte o antes) o que el costo de no ver sea mayor.

### En curso: piloto `oc_klamser` (GitHub 48486211985, lanzado el 2026-12-10 06:17 UTC)

Huida fija (`prey_reflex` 40 + arranque 2×) y costo de velocidad (0,2·v²); la red decide la respuesta a los vecinos (ve cercanía, rumbo y velocidad). Confusión + masa 2/6, 360°, 12 sectores; con oclusión y transparente, 12 réplicas × 1200 gen.

### 2026-12-10 · Diseño estilo Klamser (`oc_klamser` y `oc_klamser_var`): sin información social

**Pregunta:** si se le da a la presa una huida fija (reflejo a distancia d del depredador visto), un costo de velocidad y la velocidad del vecino como entrada, ¿evoluciona la copia de los sobresaltos de los vecinos cuando la oclusión esconde al depredador?

**Corridas:** `oc_klamser` (GitHub 48486211985 + etapa 2 48537418641) y `oc_klamser_var` (48486595414 + etapa 2 48580815147). 12 réplicas × 1200 gen. por condición; `n100` aún incompleta (4/12 por condición).

| condición | enjambres | superv. intacta | near1 | les2 | réplicas que usan al depredador (les2 > 3) | índice social | fracción cerca-oculto |
|---|---|---|---|---|---|---|---|
| k_oc | 0/12 | 35,7 | 36,2 | 35,8 | 0 | +0,04° | 0,31 |
| k_tr | 0/12 | 35,6 | 35,4 | 35,5 | 0 | −0,45° | 0 |
| costo0_oc / _tr | 0/12 · 1/12 | 36,4 · 37,3 | 36,1 · 37,4 | 36,0 · 37,5 | 0 · 0 | +0,06 · +0,81 | 0,39 · 0 |
| fuera_oc / _tr | 0 · 0 | 36,5 · 36,4 | 36,3 · 36,2 | 36,2 · 36,1 | 1 · 0 | +0,02 · −0,01 | 0,33 · 0 |
| r25_oc / _tr | 0 · 0 | 35,4 · 37,5 | 35,7 · 37,5 | 35,4 · 37,1 | 1 · 1 | +0,11 · −1,42 | 0,34 · 0 |
| r60_oc / _tr | 0 · 0 | 37,3 · 36,2 | 37,0 · 36,1 | 37,3 · 35,9 | 0 · 0 | −0,03 · +0,17 | 0,34 · 0 |
| rumbo_oc / _tr | 0 · 0 | 35,6 · 35,5 | 35,4 · 35,6 | 35,6 · 36,3 | 0 · 0 | 0,00 · −0,48 | 0,29 · 0 |
| sinconf_oc / _tr | 0 · 0 | 30,6 · 31,1 | 30,2 · 31,3 | 29,9 · 31,0 | 0 · 0 | +0,07 · +0,55 | 0,28 · 0 |
| solodist_oc / _tr | 0 · 0 | 36,3 · 35,9 | 36,6 · 35,9 | 36,2 · 36,4 | 0 · 0 | −0,02 · −0,23 | 0,34 · 0 |
| v2_oc / _tr | 0 · 0 | 31,0 · 32,4 | 31,4 · 32,5 | 32,0 · 31,6 | 0 · 0 | 0,00 · +0,26 | 0,39 · 0 |
| n100_oc / _tr (4/12) | 0/4 · 0/4 | superv. 86,1 · 86,8 | — | — | — | — | — |

**Invasión regla 3** (20 % de mutantes que copian al vecino que arranca, `inv_speed` 1,3, cuando no ven al depredador; 200 rep. por semilla; `runs/oc_klamser_invasion_200.txt`): ventaja de la mutante oc −0,3 pp (control regla 0: −0,7) y tr −1,5 pp (control −0,2). Respecto al control: oc +0,35 pp, tr −1,4 pp; oc−tr +1,2 pp, p_perm 0,17. Con 50 rep. el efecto parecía mayor (oc +1,3, tr −2,0): otra vez se encogió al subir las repeticiones.

**Interpretación:**
- **Seguro:** el reflejo fijo sustituye la percepción aprendida del depredador: `les2` no cambia nada en 216 semillas, así que la red no usa el canal del depredador; y sin presión para detectar tampoco hay presión para avisar. Además desaparecen los enjambres que la confusión producía en `oc_heading`.
- **Seguro:** ninguna de las 8 variantes (tamaño de reflejo, costo, ataque desde fuera, depredador rápido, canales) cambia esto.
- **Tentativo:** la dirección oc > tr en la invasión se repite en dos pruebas (oc_masa regla 2, oc_klamser regla 3), siempre pequeña y no significativa; la copia social casi no paga porque la información propia casi siempre basta (el depredador oculto y cercano rara vez es el que mata).
- **Siguiente idea:** hacer que la detección propia falle de forma independiente por presa y más con la distancia (P(ver) decreciente con d), en vez de dar la huida hecha.


### 2026-12-11 · `oc_dist`: detección por distancia + confusión + masa + rumbo del vecino

**Pregunta:** juntando lo que mejor funcionó (confusión → enjambres; masa 2/6 → uso del depredador; `ray_heading 2`) y degradando la detección propia con la distancia (`ray_pred_d50`), ¿aparecen juntos enjambre y uso del depredador, y evoluciona dependencia de los vecinos?

**Corrida:** GitHub 48646448694 (etapa 1) → 48788556040 (etapa 4, artefacto completo). 50/100 presas × d50 ∞/60/30 × oclusión/transparente; 12 réplicas × 1200 gen. Se bajó también la etapa 3 de `oc_klamser_var` (48644461366): `n100_oc` 0/12 y `n100_tr` 1/12 enjambres, densidad 3,2–3,4.

| condición | enjambres | dens. | superv. intacta | near1 | near2 | les2 | les2+near1 | usa al depredador (les2 > 3) | near1 duele (> 3) | índice social | cerca-oculto |
|---|---|---|---|---|---|---|---|---|---|---|---|
| n50_dinf_oc | 10/12 | 5,89 | 37,6 | 35,5 | 33,4 | 37,8 | 34,8 | 1/12 | 5/12 | +0,08° | 0,55 |
| n50_dinf_tr | 7/12 | 5,69 | 37,6 | 37,7 | 32,1 | 37,1 | 37,1 | 0/12 | 0/12 | −1,07° | 0 |
| n50_d60_oc | 8/12 | 5,05 | 38,4 | 34,9 | 36,8 | 37,6 | 34,9 | 1/12 | 6/12 | −0,01° | 0,65 |
| n50_d60_tr | 11/12 | 6,30 | 37,7 | 36,2 | 34,6 | 37,7 | 37,0 | 0/12 | 1/12 | +0,08° | 0,23 |
| n50_d30_oc | 9/12 | 6,15 | 37,5 | 32,9 | 36,0 | 37,1 | 32,7 | 0/12 | 8/12 | −0,05° | 0,76 |
| n50_d30_tr | 10/12 | 6,06 | 38,1 | 36,4 | 35,4 | 38,3 | 35,9 | 0/12 | 4/12 | +0,01° | 0,48 |
| n100_dinf_oc | 11/12 | 9,67 | 87,6 | 82,0 | 82,0 | 87,8 | 81,8 | 0/12 | 8/12 | −0,04° | 0,73 |
| n100_dinf_tr | 10/12 | 6,89 | 83,5 | 83,7 | 78,2 | 83,5 | 83,5 | 0/12 | 0/12 | −1,92° | 0 |
| n100_d60_oc | 10/12 | 8,62 | 87,8 | 82,1 | 84,1 | 87,6 | 81,4 | 1/12 | 8/12 | 0,00° | 0,78 |
| n100_d60_tr | 10/12 | 7,97 | 84,3 | 83,4 | 80,1 | 84,1 | 84,4 | 1/12 | 1/12 | +0,02° | 0,25 |
| n100_d30_oc | 8/12 | 6,70 | 83,9 | 80,0 | 81,9 | 84,3 | 80,3 | 1/12 | 6/12 | −0,03° | 0,79 |
| n100_d30_tr | 8/12 | 7,33 | 85,1 | 81,8 | 81,1 | 85,0 | 82,5 | 0/12 | 5/12 | +0,04° | 0,50 |

(`runs/oc_dist_lesion_fina.txt`; 10 rep. por evaluación.)

**Invasión** (100 rep., `runs/oc_dist_invasion.txt`): regla 2 (copiar el giro del vecino cuando no se ve al depredador) perjudica fuerte en todas: −10 a −25 pp, más en d30; control regla 0 ≈ 0. La regla 3 no aplica porque sin `prey_burst` nadie arranca.

**Interpretación:**
- **Seguro:** enjambres en 7–11 de 12 réplicas en todas las condiciones (densidad 5–10); con 100 presas y oclusión, el más denso (9,7).
- **Seguro:** las presas siguen sin usar al depredador: `les2` no cambia la supervivencia (≤ 1/12 réplicas por condición). La detección por distancia no rompe la exclusión entre los eslabones 1 y 2: con confusión, la defensa es el enjambre y el depredador sobra.
- **Seguro:** `near1` duele en 5–8 de 12 réplicas con oclusión, pero `les2+near1` duele igual, así que es cohesión (quitar a los vecinos en esos pasos deshace el grupo), no aviso; índice social ≈ 0 en todas. Duele más con oclusión simplemente porque ahí la lesión se aplica más a menudo (cerca-oculto 0,55–0,79 frente a 0–0,50).
- **Conclusión:** degradar la detección propia no basta si la presa no necesita detectar al depredador. Ni la oclusión ni la detección por distancia crean dependencia social mientras la confusión haga del enjambre una defensa suficiente.


### Ronda `oc_social` (GitHub 48861350923 → 48910450335 → 48941603741; bajada el 2026-12-12)

Sin confusión, masa 2/6, depredador desde fuera a velocidad 2, rumbo, velocidad y arranque del vecino visibles. Factores: 50/100 presas × d50 ∞/30 × oclusión/transparente; 12 réplicas × 1200 gen. (24 trabajos). Las 48 semillas n50 terminaron en la etapa 2; las n100 seguían corriendo (etapa 2, 48910450335) al bajar esto.

| condición | enjambres | densidad | superv. intacta | `les2` | duele `les2` (> 1,5) | `near1` | índice social |
|---|---|---|---|---|---|---|---|
| n50_d30_oc | 0/12 | 0,87 | 21,8 | 18,3 | 9/12 | −0,03 | +0,06 ± 0,07 |
| n50_d30_tr | 1/12 | 1,26 | 21,2 | 18,2 | 8/12 | −0,49 | −0,03 ± 0,05 |
| n50_dinf_oc | 1/12 | 1,59 | 23,2 | 18,3 | 10/12 | −0,78 | −0,15 ± 0,12 |
| n50_dinf_tr | 0/12 | 0,84 | 24,0 | 19,6 | 10/12 | −0,07 | −0,11 ± 0,10 |

Invasión (100 partidas, umbral 0,08), regla − control, en pp: d30_oc r2 −0,7 ± 1,2, r3 −1,5 ± 1,0; d30_tr r2 −3,3 ± 2,2, r3 −1,2 ± 1,1; dinf_oc r2 −1,0 ± 1,5, r3 −1,7 ± 1,0; dinf_tr r2 −0,9 ± 1,1, r3 −0,5 ± 0,9. Archivos: `runs/oc_social_n50_lesion_fina.txt`, `runs/oc_social_n50_invasion.txt`.

- **Nuevo y seguro:** por primera vez con presas `rays` sin reflejo, la presa usa al depredador. Quitarle esa entrada (`les2`) le cuesta 3–5 supervivientes, en 37 de 48 réplicas. Al quitar la confusión se consigue el eslabón 2.
- **Seguro:** sin confusión tampoco hay enjambre (2/48), así que el eslabón 1 se pierde. Los dos siguen siendo excluyentes, ahora en el otro sentido.
- **Seguro:** no hay dependencia social. `near1` no duele en promedio, el índice social es ≈ 0 en las cuatro condiciones, y copiar el giro o el sobresalto del vecino no da ventaja: todas las reglas quedan entre −3 y 0 pp. Sin vecinos cerca no hay de quién aprender, aunque las presas sí reaccionen al depredador.

**Mitad n100 (etapa 3 48941603741, bajada el 2026-12-12; 96/96 semillas):**

| condición | enjambres | densidad | superv. intacta | `les2` | duele `les2` (> 3) | `near1` | índice social |
|---|---|---|---|---|---|---|---|
| n100_d30_oc | 0/12 | 1,60 | 61,4 | 59,9 | 5/12 | +0,09 | +0,00 ± 0,03 |
| n100_d30_tr | 1/12 | 2,55 | 61,5 | 59,3 | 5/12 | −0,28 | +0,02 ± 0,03 |
| n100_dinf_oc | 1/12 | 2,34 | 63,0 | 58,8 | 9/12 | +0,55 | +0,14 ± 0,08 |
| n100_dinf_tr | 1/12 | 2,67 | 60,9 | 57,5 | 6/12 | −0,05 | −0,15 ± 0,36 |

Invasión (100 partidas), regla − control, en pp: d30_oc r2 +1,7 ± 0,9, r3 −0,6 ± 0,7; d30_tr r2 −0,1 ± 2,4, r3 −0,6 ± 1,3; dinf_oc r2 −0,0 ± 0,7, r3 −0,6 ± 0,7; dinf_tr r2 +0,2 ± 1,1, r3 −0,3 ± 0,6. Repetido d30 con 200 partidas: oc r2 +1,1 ± 0,8 (7/12 positivas), tr +0,0 ± 2,2. Archivos: `runs/oc_social_n100_lesion_fina.txt`, `runs/oc_social_n100_invasion.txt`, `runs/oc_social_n100_d30_invasion_200.txt`.

- **Seguro:** con 100 presas, igual que con 50. La presa usa al depredador (`les2` cuesta 1,5–4 de 100 supervivientes); no hay enjambre (3/48) ni índice social.
- **Indicio débil, no significativo:** solo `n100_d30_oc` (oclusión + detección por distancia, la condición predicha) da ventaja a la regla 2, copiar el giro sin ver al depredador. Con 200 partidas queda en +1,1 ± 0,8 pp, a ~1,4 errores estándar, y es 1 de 8 pruebas.

- **Conclusión provisional:** para la información social hacen falta las dos cosas a la vez: grupo (que aquí exigía confusión) y uso del depredador (que la confusión anulaba). Siguiente paso propuesto: cohesión fija regalada, más detección propia corta, sin confusión; y "Klamser ligero" como control positivo.
