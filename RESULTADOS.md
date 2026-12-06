# Bitácora de resultados — SwarmConfusion

Cada experimento está en `experiments/<nombre>.json` y sus datos en `runs/<nombre>/`
(`summary_conditions.csv` y `summary_runs.csv`).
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
