# Revisión de literatura

Revisión hecha el 2026-12-06. Las cifras de Olson y colaboradores salen del texto de los artículos (versiones de arXiv/ar5iv). Lo que solo aparece en figuras va marcado así.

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

| | Olson 2013 (180 réplicas) | Nosotros, `olson2013_retina` (20 réplicas) |
|---|---|---|
| Densidad sin confusión | 0.69 ± 0.02 | **0.82 ± 0.09** |
| Densidad con confusión | 12.48 ± 0.8 | **4.73 ± 0.42**, todavía en ascenso (5.3 en la generación 1200) |
| Supervivientes sin / con confusión | 25.5 / 34.7 | **26.4 / 32.5** |
| Réplicas con enjambre (con confusión) | 70 % cohesivo | 40 % con densidad ≥ 5 |

- **Lo que replicamos bien:**
  - la dispersión sin confusión;
  - la supervivencia en ambas condiciones;
  - la dirección y la significancia del efecto de la confusión.
- **La densidad con confusión queda a ~40 % de la del paper.** Diferencias de método que pueden explicarlo:
  1. **Su presa puede quedarse quieta;** la nuestra va a velocidad constante. Quedarse quieta facilita un enjambre compacto.
  2. Su depredador parte con un **cerebro preevolucionado** que ya sigue presas; el nuestro parte al azar, así que la presión inicial es distinta.
  3. Ellos usan Markov networks que crecen por duplicación y borrado; nosotros, una red recurrente de 8 ocultas con techo fijo.
  4. Ellos usan un proceso de Moran; nosotros, un algoritmo genético generacional con población 60.
  5. Ellos tienen 180 réplicas; nosotros, 20.
- **Olson 2016:**
  - **Coincide:** nuestro depredador estrecha su visión a 84° con confusión (114° sin ella), dentro del "menos de 100°" de ellos. La densidad cae cuando se estrecha la visión: es la primera mitad de su ciclo.
  - **No podemos evaluar los ciclos:** corrimos 1200 generaciones y ellos 25 000. Nuestra correlación entre réplicas (r = −0.37) es más débil, pero ellos la miden **dentro** de cada línea de descendencia a lo largo del tiempo, no entre réplicas.
  - **Diferencia:** nuestra visión estrecha no mejora con un número fijo de sectores. Sí tiene sectores más finos (más resolución), igual que en ellos.

## 4. ¿Es novedoso lo nuestro?

**Nuestra afirmación central:** si la confusión es *necesaria* para el enjambre depende de la **maniobrabilidad (giro) y la información sensorial** del depredador. Con un depredador que persigue con información perfecta pero gira abierto (boids), el enjambre evoluciona sin confusión; con uno de retina binaria, no. Al forzar a nuestro depredador boids a girar 57° por paso, la ventaja del grupo desapareció.

- **Ya publicado:**
  - el **modo de ataque** importa (Olson, Knoester y Adami 2016; Morrell et al. 2015; van Haren et al. 2026);
  - la **velocidad** del depredador importa (suplemento de Olson, Knoester y Adami);
  - el **ángulo de visión** importa (Olson 2013, 2016).
- **No encontrado:** ningún trabajo que varíe el **radio de giro** del depredador ni su **información sensorial** (persecución con posición exacta frente a retina gruesa) como determinante de si el enjambre evoluciona sin confusión. En los tres trabajos de Olson el giro está fijo en 6°.
- **Conclusión provisional:** el ángulo parece abierto y se conecta directo con la línea de Olson, como un "cómo ataca" extendido a "con qué cuerpo y con qué ojos ataca".
- **Límites de esta revisión:** no fue exhaustiva. Faltan Demšar, Hemelrijk y otros sobre ataques a cardúmenes, la literatura de tácticas de persecución y depredadores robóticos, y las búsquedas en Google Scholar y Web of Science. Hay que hacerlas antes de afirmar novedad en un manuscrito.

## 5. Implicaciones para el diseño

1. **Agregar la acción "quedarse quieta"** a la presa del controlador retina y repetir `olson2013_retina`. Si la densidad con confusión sube hacia 12, la diferencia queda explicada.
2. **Diseño central del paper:** un barrido factorial con
   - el giro del depredador (por ejemplo 3°, 6°, 12°, 24° y 57° por paso);
   - su información (persecución exacta o retina de 12 sectores);
   - la confusión (sí o no);
   - con la velocidad 3 veces la de la presa, como en Olson.

   La variable de respuesta es la densidad en la generación 1200 y la fracción de réplicas con enjambre.
3. **Corridas largas para los ciclos de 2016:** 5000–25 000 generaciones en GitHub Actions. Analizarlas por línea de descendencia o por la trayectoria de cada réplica, no solo con medias.
4. Considerar el **ojo híbrido** que proponen ellos como extensión: dos retinas, una estrecha y fina y otra amplia y gruesa.
5. Más réplicas en los experimentos finales: al menos 30, idealmente 100 o más, como ellos.
