# Bitácora de resultados — Serengeti Sim

Cada experimento está en `experiments/<nombre>.json` y sus datos en `runs/<nombre>/`
(`summary_conditions.csv`, `summary_runs.csv` y, desde exp4, `selection_prey_*.csv`).
Media ± DE entre réplicas. Los valores de `vangle` son el **semiángulo**; la visión total es el doble.

## exp1 — confusión × parches (5 réplicas, 200k ticks, calibración original)
- Migración: 43–46% de las presas en el pastizal húmedo (25% = azar).
- Sin manadas: índice de agregación ~0.96–0.98; la cohesión evoluciona a valores negativos.
- La confusión casi no actúa (1.5% de ataques frustrados): las presas están dispersas.

## exp2 — confusión × cohesión inicial 0.3/1.5 (radio de confusión 50)
- Cohesión 1.5 → agregación ×3.3–3.6, pero la presa **muere de hambre** primero y los depredadores
  colapsan después (~400 rescates). No hubo selección a favor de la cohesión.
- Llevó a recalibrar: `digest_time=150`, `init_pred=15`, `confusion_radius=50`.

## exp2b — igual que exp2, recalibrado, cohesión 0.3/0.8
- Coexistencia recuperada (11–12 rescates con cohesión 0.3).
- Con confusión, el depredador evoluciona visión más estrecha (126° vs 155°, t≈2.5).
- La cohesión sigue bajando; la confusión solo frena la caída.

## exp3 — confusión × escala de la competencia por pasto (celdas 20 vs 50, misma productividad)
- Celdas grandes **no** salvan a la cohesión (−0.65 sin confusión): la competencia en la celda no es la causa.
- Visión frontal con confusión se replica (136° vs 178°).

## exp4 — gradientes de selección (Lande–Arnold), confusión sí/no
- Primeros 25k ticks: β(cohesión) sobre la aptitud ≈ −0.19 (control `chase` ≈ −0.03 a −0.09).
- Mecanismo: más vecinos → menos depredación pero más hambre, menos ingesta y **menos crías de adulto**.
- Después del burn-in la selección es ~0 (equilibrio).

## exp5 — modo del controlador (sum vs priority) × confusión
- `priority` (con hambre, primero comer) elimina el costo: β(cohesión) temprana pasa de −0.19 a ~0 y
  la cohesión deja de afectar la ingesta. **El costo de agruparse era de navegación.**
- Agregación 1.36 en `priority` (vs 1.04–1.07), igual con y sin confusión.
- Visión del depredador con confusión + priority: 99° vs 172°.

## exp6 — priority, confusión sí/no, 20 réplicas, 400k ticks
| métrica | sin confusión | con confusión | prueba |
|---|---|---|---|
| cohesión final de la presa (inicio 0.30) | −0.19 ± 0.47 | **+0.23 ± 0.50** | p_perm = 0.006, d = 0.88 |
| réplicas en que la cohesión subió de 0.30 | 2/20 | 6/20 | |
| índice de agregación | 1.34 ± 0.27 | 1.18 ± 0.11 | p = 0.007 (ver nota) |
| tamaño medio de grupo | 1.15 | 1.13 | ns |
| visión total del depredador | 193° | **87°** | p < 0.0001, d = −2.6 |
| radio de visión del depredador | 109 | 98 | p = 0.04 |
| presas | 566 | 823 | p < 0.0001 |
| presas en pastizal húmedo | 46% | 50% | p = 0.001 |
| armadura de la presa | 0.08 | 0.03 | p = 0.002 |
| racha más larga sin rescate | 144k | 167k | ns (p = 0.36) |

Trayectoria media de la cohesión: sin confusión 0.30 → 0.30 (100k) → −0.21 (400k);
con confusión 0.30 → 0.37 (100k) → 0.22 (400k).

Conclusiones:
1. La confusión **mantiene** la cohesión (frena su erosión) más que empujarla hacia arriba: solo 6/20 réplicas
   superan el valor inicial y la media cae lentamente después de 100k. El +0.42 de exp5 (n=5, 200k) sobreestimaba.
2. No hay manadas: grupos de ~1.1–1.5 individuos. El índice de agregación sale *más bajo* con confusión, pero
   hay 46% más presas y el modelo nulo se vuelve más agrupado con la densidad: el índice depende de la
   densidad y no sirve para comparar condiciones con poblaciones distintas.
3. Visión frontal del depredador bajo confusión: el efecto más grande y más replicado del simulador (4 experimentos).
4. Que la confusión estabilice a los depredadores (exp2b, n=5, modo sum) **no** se replica en modo priority con n=20.

### exp6 — conducta medida desde trayectorias (`scripts/behavior.py`)
| métrica | sin confusión | con confusión | p |
|---|---|---|---|
| vecino más cercano / nulo con jitter | 0.86 | 0.91 | <0.001 |
| polarización local en exceso sobre rumbos barajados | 0.31 | 0.28 | 0.015 |
| vecino más cercano cerca de un depredador / lejos | 0.83 | 0.88 | 0.06 |

## exp7 — controlador neural, confusión sí/no (15 réplicas, 400k ticks)
Las redes parten sin conexiones de manada (solo pasto, huida y ataque) y pueden encender cualquiera de las 264.

| métrica | sin confusión | con confusión | p_perm |
|---|---|---|---|
| visión total del depredador | 152° | **88°** | t≈6.4 |
| presas | 546 | 696 | |
| vecino más cercano / nulo | 0.99 | 1.00 | 0.54 |
| polarización en exceso | 0.13 | 0.13 | 0.88 |
| regla efectiva: cohesión (giro hacia congéneres) | −0.10 | −0.10 | 0.98 |
| regla efectiva: alineación | −0.03 | −0.04 | 0.57 |
| regla efectiva: huida (< 0 = alejarse) | −0.48 | **−0.17** | 0.011 |
| regla efectiva: pasto | 1.77 | 1.90 | 0.26 |
| con depredador a la vista: pasto | 0.93 | **1.31** | 0.018 |
| depredador: persecución | 1.03 | 1.11 | 0.056 |

Conclusiones:
1. Las redes **no redescubren** las reglas de manada: no hay agregación sobre el nulo, la "cohesión" efectiva
   es ligeramente negativa (evitan a los congéneres; t≈−3 contra 0) y la alineación es ~0. Queda algo de
   polarización (0.13, menos de la mitad que boids) que puede venir de seguir el mismo gradiente de pasto.
2. Su estrategia antidepredador es huir y comer. Con confusión **relajan la huida** y siguen comiendo con el
   depredador a la vista: la confusión baja el riesgo y la presa reinvierte en alimentarse (igual que la
   armadura baja con confusión en exp6).
3. La visión frontal del depredador bajo confusión aparece también con cerebros neurales (5.º experimento).
4. El número de conexiones (~105–112 de 264) está cerca del equilibrio neutral del encendido/apagado: no indica complejidad.
5. `threat_nn < 1` (en boids y neural) puede reflejar que el depredador va a donde hay más presas, no que la presa se junte.

## Réplica de Olson et al. 2013/2016 (`build/olson`, `experiments/olson_replica.json`)
Algoritmo genético sin ecología: 50 presas clonadas + 1 depredador boids 3× más rápido, mundo 512, 2000 pasos,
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

- **Las redes neuronales sí descubren el enjambre desde cero**: la densidad sube de ~0.4 a ~11 y la distancia al vecino baja de ~63 a ~8. A diferencia de exp7 (mundo Serengeti), aquí no hay pasto que compita con la cohesión.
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
