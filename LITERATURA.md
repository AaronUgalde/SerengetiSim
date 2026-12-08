# Revisión de literatura

Revisión hecha el 2026-12-06 y actualizada el 2026-12-08. Las cifras de Olson y colaboradores salen del texto de los artículos (versiones de arXiv/ar5iv) y de su código (adamilab/eos); las de Li et al. 2023, del texto y las tablas 1 y 2 de arXiv v1. Lo que solo aparece en figuras va marcado así.

## 1. Artículos centrales

### Olson, Hintze, Dyer, Knoester y Adami (2013). *Predator confusion is sufficient to evolve swarming behaviour.* J. R. Soc. Interface. [arXiv 1209.3330](https://arxiv.org/abs/1209.3330)

- **Modelo:**
  - 1 depredador y 50 presas clonadas, en una arena cerrada de 512 × 512.
  - 2000 pasos por evaluación, 1200 generaciones y **180 réplicas**.
  - Algoritmo genético con proceso de Moran, selección proporcional y reproducción asexual.
  - **Cerebros:** Markov networks.
    - Las presas parten de cerebros al azar.
    - El depredador parte de un cerebro **preevolucionado** con seguimiento rudimentario de presas; según los autores, esto tiene efectos "despreciables".
  - **Retina:** 12 sectores de 15° con solo presencia o ausencia.
    - Presa: 2 capas (congéneres y depredador), alcance 100.
    - Depredador: 1 capa, 180° frontal, alcance 200.
  - **Movimiento:**
    - La presa tiene 4 acciones: **quedarse quieta**, avanzar 1, o avanzar girando 8° a la izquierda o a la derecha.
    - El depredador es 3 veces más rápido y gira 6° por paso.
  - **Ataque:** automático a menos de 5 unidades, con tiempo de manipulación de 10 pasos.
  - **Confusión:** P = 1/A_NV, donde A_NV son las presas visibles a menos de 30 del blanco.
- **Resultados en la generación 1200** (± 1 error estándar según el texto; las figuras usan 2):

| | sin confusión | con confusión |
|---|---|---|
| Densidad del enjambre | 0.69 ± 0.02 | 12.48 ± 0.8 |
| Distancia al vecino más cercano | 46.69 ± 0.44 | 22.54 ± 1.32 |
| Supervivientes de 50 | 25.54 ± 0.49 | 34.7 ± 0.6 |
| Réplicas con enjambre cohesivo | 0 % | 70 % |

- **Ángulo del depredador fijo:**
  - con 60° o menos, la densidad es 0.68 ± 0.02 (no hay enjambre);
  - con 120° o más, la densidad es 6.13 ± 0.76.
  - El pie de la figura 5 dice que el efecto empieza en 90°, en contradicción con el texto.

### Olson, Hintze, Dyer, Moore y Adami (2016). *Exploring the coevolution of predator and prey morphology and behavior.* [arXiv 1602.08802](https://arxiv.org/abs/1602.08802)

- **Modelo:** el mismo de 2013, más un gen para el ángulo de visión del depredador. Cada cría tiene 5 % de probabilidad de mutarlo, sumándole un valor en [−50°, 50°] dentro de [1°, 360°].
  - **25 000 generaciones**, poblaciones de 100 y 30 réplicas.
  - Mutación por gen de 1 %, duplicación de 5 % y borrado de 2 %: los cerebros cambian de tamaño.
- **Resultados:**
  - Cuando las presas forman enjambres, el ángulo evoluciona a **menos de 100°**. No dan media ni valores finales en el texto.
  - Hay una **correlación negativa entre densidad y ángulo** en las 30 réplicas (P ≤ 0.001); los valores de r solo aparecen en la figura.
  - Hay **ciclos coevolutivos**: el depredador enfoca su visión, las presas se dispersan, la visión amplia vuelve a convenir, las presas vuelven a agruparse, y así sucesivamente (figura 3, una línea de descendencia).
- **Conclusión de los autores:** el sistema visual del depredador impulsa el ciclo. Un ojo híbrido, con una zona estrecha de alta agudeza y otra amplia y gruesa, podría cerrarlo. Proponen como trabajo futuro coevolucionar la visión de la presa y variar el número de sectores.

### Olson, Knoester y Adami (2016). *Evolution of swarming behavior is shaped by how predators attack.* Artificial Life. [arXiv 1310.6012](https://arxiv.org/abs/1310.6012)

- **Tema:** la manada egoísta, con presas seleccionadas individualmente (sin clones), 250 presas y depredadores "artificiales" que atacan por regla.
- **Modos de ataque:** al azar, caminata aleatoria, desde afuera del grupo y a la zona de mayor densidad. Además, depredación dependiente de la densidad: P = 1/A_densidad, sin el requisito de "visible", así que no es confusión perceptual.
- **Resultados:**
  - **El modo de ataque determina si evoluciona el enjambre.** Atacar desde afuera lo favorece más; atacar el centro (zona densa) con frecuencia lo impide.
  - En coevolución con un depredador encarnado de retina y con depredación dependiente de la densidad, la densidad es 26.2 ± 2.3 en la generación 1200; sin ella, 3.9 ± 0.8.
  - **Velocidad del depredador:** el enjambre solo evoluciona si el depredador es más rápido que la presa (3 veces frente a 0.5 veces, en el suplemento).
  - El **giro** del depredador (6°) y su **información sensorial** están fijos: no se varían.

### Lo que dice el código de Olson 2013 (adamilab/eos, leído el 2026-12-07)

El texto del paper habla de una "arena de 512 × 512"; el código precisa:
- `applyBoundary` recorta la posición a ±250: es una **caja cerrada**, y el agente queda pegado a la pared hasta que gira.
- Las presas arrancan en el **60 % central** (`0.6 · (rand · 512 − 256)`, un cuadrado de unos 307), con un intento de separarlas al menos 30.
- Selección: el padre j se acepta con probabilidad f_j / f_max (equivale a la ruleta); población 100; mutación por sitio 0.005, con duplicaciones (5 %) y borrados (2 %) del genoma.
- El depredador arranca de `work/startPredator.genome` y coevoluciona con la presa.
- La densidad se mide en la **línea de descendencia**: cada ancestro se evalúa una vez con su depredador.
- El depredador ataca a la primera presa (por índice) que esté a menos de 5 y en su campo visual; no mata si quedan 2 presas o menos. A_NV cuenta al blanco.
- Con nuestro motor, su arena y su arranque explican la brecha de densidad (ver RESULTADOS.md, `olson_paredes`).

### Li, Li y Zhao (2023). *Predator-prey survival pressure is sufficient to evolve swarming behaviors.* New J. Phys. 25:092001. [arXiv 2308.12624](https://arxiv.org/abs/2308.12624)

Leído en arXiv v1 (texto y tablas 1 y 2 verificados); la versión de NJP tiene una corrección de la figura 8 (marzo de 2024).
- **Aprendizaje:** RL multiagente (MADDPG con crítico descentralizado), un actor compartido por especie; presas y depredadores aprenden a la vez. Recompensa ±1 por contacto (captura) más un costo de energía (−0.01|a_F| − 0.1|a_R|).
- **Percepción:** posición y rumbo **relativos exactos** de hasta 6 aliados y 6 adversarios (los más cercanos), más la propia posición, velocidad y rumbo. Alcance = tamaño del mundo por defecto; sin ruido.
- **Movimiento:** física continua con empuje (0 a 1 m/s²), giro (velocidad angular máxima **0.5 rad/s**), arrastre y contacto elástico; Δt = 0.1 s, es decir **2.9° por paso**, el mismo valor para presas y depredadores. Velocidad máxima 0.5 o 0.3 m/s; por defecto 1:1 entre especies.
- **Mundo:** 2 m de lado, toro para las bandadas (caja con paredes para los remolinos, con depredadores programados). 3 depredadores y 10 presas en el entrenamiento, 50 presas en la evaluación. La captura es contacto y la presa no se elimina.
- **Resultados:** bandadas alineadas sin regla de confusión; sin depredadores no hay bandada. Barren la razón de velocidades (5:3 y 3:5) y el alcance de percepción (con 1/3 del mundo, menos bandada). **No barren el giro** ni la información del depredador.
- **Para nosotros:** su depredador está en la región "información exacta + giro lento" de nuestro mapa, donde el enjambre evoluciona sin confusión. Diferencias que hay que señalar: velocidad 1:1 (nuestro depredador es 3 veces más rápido; en `barrido_li`, a 1:1, nuestro depredador casi no caza y no hay enjambre; `reconciliar_li` prueba velocidad intermedia, giro simétrico y 3 depredadores), 3 depredadores, RL en vez de evolución y presa que puede frenar.

## 2. Literatura relacionada

- **Morrell, Greenwood y Ruxton (2015).** *Consequences of variation in predator attack for the evolution of the selfish herd.* Evol. Ecol. 29:107–121.
  - La complejidad de las reglas de movimiento de la presa interactúa con la estrategia de ataque (desde dentro o desde fuera del grupo).
  - No toca la maniobrabilidad ni los sentidos del depredador. Solo leí el resumen.
- **van Haren, Hoogen y Pattavina (2026).** [*Boids of a Feather Flock Together*](https://arxiv.org/abs/2609.37885), preprint de septiembre de 2026, sin revisión por pares.
  - Evolucionan los pesos boids de la presa contra 4 reglas de ataque: centroide, más cercana, al azar y periférica.
  - No hay confusión, y la velocidad y el giro del depredador están fijos.
  - Con algunas reglas la presa mantiene la bandada sin confusión, pero no aíslan la maniobrabilidad.
- **Ioannou, Guttal y Couzin (2012).** *Predatory fish select for coordinated collective motion in virtual prey.* Science 337:1212.
  - Peces depredadores reales atacan menos a grupos virtuales coordinados.
  - Evidencia empírica de que la selección por movimiento colectivo depende de cómo percibe el depredador.
- **Sobre la confusión:**
  - Tosh, Jackson y Ruxton (2006) la explican con un modelo de reconstrucción de imagen en mapas sensoriales.
  - Ioannou et al. (2008) encuentran que importa más el **número** de blancos que la densidad o el área.
  - Tosh (2011, J. Theor. Biol. 281:24) muestra con redes neuronales que la selección dependiente de la densidad puede ser positiva, negativa o nula según la distribución y la forma de los grupos.
- **Wood y Ackland (2007).** *Evolving the selfish herd.* Proc. R. Soc. B. Usan un compromiso velocidad–giro en las presas.
- **Sin réplicas independientes:** no encontré una réplica independiente de Olson 2013. Los datos de los autores están en [adamilab/eos-data](https://github.com/adamilab/eos-data).

## 3. Nuestros resultados frente a la literatura

| | Olson 2013 (180 réplicas) | Nosotros, toro y arranque uniforme (`olson2013_retina`, 20) | Nosotros, arena de Olson (`olson_paredes`, 10) |
|---|---|---|---|
| Densidad sin confusión | 0.69 ± 0.02 | 0.82 ± 0.09 | 1.79 ± 0.46 |
| Densidad con confusión | 12.48 ± 0.8 | 4.73 ± 0.42 | **17.1 ± 0.8** |
| Supervivientes sin / con confusión | 25.5 / 34.7 | 26.4 / 32.5 | 16.1 / 35.1 |
| Réplicas con enjambre (con confusión) | 70 % cohesivo | 40 % con densidad ≥ 5 | 100 % |

- **Lo que replicamos bien:**
  - la dispersión sin confusión;
  - la supervivencia en ambas condiciones;
  - la dirección y la significancia del efecto de la confusión.
- **La brecha de densidad está explicada por la arena y el arranque**, no por el cerebro ni por la acción de quedarse quieta:
  - con su caja y su arranque central, nuestra densidad con confusión llega a 17.1 (12.5 en el paper);
  - el arranque central solo, en el toro, la sube de 4.7 a 10.8;
  - dejar que la presa se pare la **baja** (3.1; ver `olson2013_stop`), y que acelere o frene la deja en 4.1.
  - **Artefacto de su caja:** las paredes agrupan a la presa aun sin confusión (densidad 4.0 con solo paredes). Con paredes y arranque central sin confusión la densidad es 1.8, frente a 0.69 en el paper.
  - Quedan diferencias menores: cerebro preevolucionado del depredador, Markov networks, población 100, densidad medida en la línea de descendencia y 180 réplicas.
- **Olson 2016:**
  - **Coincide:** nuestro depredador estrecha su visión a 84° con confusión (114° sin ella), dentro del "menos de 100°" de ellos. La densidad cae cuando se estrecha la visión: es la primera mitad de su ciclo.
  - **No podemos evaluar los ciclos:** corrimos 1200 generaciones y ellos 25 000. Nuestra correlación entre réplicas (r = −0.37) es más débil, pero ellos la miden **dentro** de cada línea de descendencia a lo largo del tiempo, no entre réplicas.
  - **Diferencia:** nuestra visión estrecha no mejora con un número fijo de sectores. Sí tiene sectores más finos (más resolución), igual que en ellos.

## 4. ¿Es novedoso lo nuestro?

**Nuestra afirmación central, ya respaldada por `barrido_giro_info` (762 corridas):** si la confusión es *necesaria* para el enjambre depende de la **información sensorial y del giro** del depredador. Con información exacta y giro lento (red exacta a 3–6°, perseguidor fijo a 3–24°) el enjambre evoluciona sin confusión; con giro rápido, la confusión se vuelve necesaria. Con retina binaria la confusión es necesaria siempre, y si el depredador es ágil (≥ 12°) ni con ella hay enjambre. Olson (retina, 6°) y Li (exacta, 2.9°) quedan en regiones distintas del mismo mapa en giro e información. Pero a velocidad 1:1, como en Li, nuestro depredador casi no caza y no hay enjambre (`barrido_li`); falta probar si lo que reconcilia es la presión de depredación (`reconciliar_li`: velocidad, giro simétrico y 3 depredadores).

- **Ya publicado:**
  - el **modo de ataque** importa (Olson, Knoester y Adami 2016; Morrell et al. 2015; van Haren et al. 2026);
  - la **velocidad** del depredador importa (suplemento de Olson, Knoester y Adami);
  - el **ángulo de visión** importa (Olson 2013, 2016).
- **No encontrado:** ningún trabajo que varíe el **radio de giro** del depredador ni su **información sensorial** (persecución con posición exacta frente a retina gruesa) como determinante de si el enjambre evoluciona sin confusión. En los tres trabajos de Olson el giro está fijo en 6°.
- **Conclusión provisional:** el ángulo parece abierto y se conecta directo con la línea de Olson, como un "cómo ataca" extendido a "con qué cuerpo y con qué ojos ataca".
- **Límites de esta revisión:** no fue exhaustiva. Faltan Demšar, Hemelrijk y otros sobre ataques a cardúmenes, la literatura de tácticas de persecución y depredadores robóticos, y las búsquedas en Google Scholar y Web of Science. Hay que hacerlas antes de afirmar novedad en un manuscrito.

## 5. Implicaciones para el diseño (estado al 2026-12-08)

1. **Hecho:** la acción de quedarse quieta (no explica la brecha), la arena de Olson (sí la explica) y el barrido giro × información × confusión (el resultado central).
2. **Hecho (2026-12-08):** 30 réplicas en las celdas clave y fronteras del mapa (ver RESULTADOS.md, ronda 2). El control 1:1 tipo Li no dio enjambre; **en curso** en GitHub `reconciliar_li` y `frontera_larga` (3000 generaciones).
3. **Para el manuscrito:** explicar el mecanismo (por qué el grupo protege del perseguidor exacto que gira lento), verificar las referencias de la sección 2 y completar la búsqueda (Demšar, Hemelrijk, tácticas de persecución, Google Scholar y Web of Science).
4. **Más adelante:** el ojo híbrido de Olson 2016 y la oclusión visual (paper 2; ver ESTADO.md §10).
