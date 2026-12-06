# Modelos computacionales que varían la maniobrabilidad o la percepción del depredador y su efecto sobre la ventaja/evolución del agrupamiento de presas

Nota de método: búsqueda web limitada a unas 18 llamadas. Para cada referencia se indica el nivel de lectura: **[TEXTO COMPLETO vía ar5iv]**, **[SOLO ABSTRACT/registro]** o **[NO VERIFICADO]**. Las referencias marcadas como no verificadas se listan solo en "Gaps", no como hallazgos.

## 1. ¿Qué modelos de escape colectivo y persecución varían la agilidad o la percepción del depredador, y qué encuentran?

### Takeaway
El resultado más directo y verificado es el de la línea Olson–Adami (Michigan State). En un modelo de neuroevolución (Markov networks) con retina pixelada, el enjambre **no evoluciona sin efecto de confusión**, ni tampoco cuando el depredador tiene un campo visual estrecho (≤60°). Sin confusión, el enjambre solo evoluciona si la depredación depende de la densidad o el depredador ataca desde fuera del grupo, y en coevolución solo cuando el depredador es más rápido que la presa. No encontré ningún modelo verificado que varíe sistemáticamente el **radio o la tasa de giro del depredador** y mida su efecto sobre la ventaja del agrupamiento. En los trabajos verificados la tasa de giro es un parámetro fijo.

### Cited Findings

**Olson, Hintze, Dyer, Knoester & Adami (2013). "Predator confusion is sufficient to evolve swarming behaviour." J. R. Soc. Interface 10: 20130305. DOI 10.1098/rsif.2013.0305. arXiv:1209.3330. [TEXTO COMPLETO vía ar5iv, resumido por herramienta]**
- Sensores: retinas de sectores de 15°. Presa: 180°, alcance 100 m, dos capas (conespecíficos y depredador). Depredador: retina frontal de 180°, alcance 200 m, una sola capa. Cada sensor indica si hay un tipo de agente en el sector, no cuántos, así que la percepción es gruesa — [ar5iv 1209.3330](https://ar5iv.labs.arxiv.org/html/1209.3330)
- Maniobrabilidad: la presa avanza 1 unidad o gira 8° por paso. El depredador es 3× más rápido pero gira más despacio (6° por paso). Velocidad y giro del depredador son **fijos, no se variaron** — [ar5iv 1209.3330](https://ar5iv.labs.arxiv.org/html/1209.3330)
- Control sin confusión: "No replicates containing a predator without predator confusion resulted in prey behavior that resembled a cohesive swarm". Densidad de enjambre en la generación 1.200: 0,69±0,02 sin confusión frente a 12,48±0,8 con confusión — [ar5iv 1209.3330](https://ar5iv.labs.arxiv.org/html/1209.3330)
- Variable de percepción manipulada: el ángulo de visión del depredador. Con ≤60° no evoluciona el enjambre (densidad 0,68±0,02). Con ≥120° vuelve a evolucionar (6,13±0,76) — [ar5iv 1209.3330](https://ar5iv.labs.arxiv.org/html/1209.3330); [arXiv abs](https://arxiv.org/abs/1209.3330)
- El abstract concluye que el efecto evolutivo de la confusión podría presionar sobre la estructura del campo visual del depredador, favoreciendo la visión frontal de alta resolución — [arXiv abs](https://arxiv.org/abs/1209.3330)

**Olson, Knoester & Adami. "Evolution of swarming behavior is shaped by how predators attack." arXiv:1310.6012. Publicado en Artificial Life (2016); la revista y el año los asigné de memoria y NO los verifiqué en la página. [TEXTO COMPLETO vía ar5iv]**
- Variables manipuladas: modo de ataque (emboscada aleatoria, paseo aleatorio, ataque desde fuera del grupo, ataque a zonas de alta densidad) y depredación dependiente de la densidad, con P(captura) = 1/(nº de presas a ≤30 m del objetivo). También la velocidad del depredador: 3× la de la presa en el texto principal; el suplemento prueba 3× y 0,5× — [ar5iv 1310.6012](https://ar5iv.labs.arxiv.org/html/1310.6012)
- Parámetros: presa a 1 m/paso, giro de 8°, retina de 360° (24×15°), 200 m. Depredador a 3 m/paso, giro de 6°/paso, retina frontal de 180°, 200 m, 4 depredadores clonales en coevolución — [ar5iv 1310.6012](https://ar5iv.labs.arxiv.org/html/1310.6012)
- **Agrupamiento sin efecto de confusión** (en este estudio no hay tratamiento de confusión por percepción):
  - Los ataques desde fuera y en paseo aleatorio seleccionan el enjambre (egoísta / *selfish herd*). Los ataques desde fuera lo hacen más rápido.
  - Los ataques aleatorios seleccionan el enjambre débilmente (más de 5.000 generaciones).
  - Los ataques frecuentes a zonas densas impiden que evolucione.
  — [ar5iv 1310.6012](https://ar5iv.labs.arxiv.org/html/1310.6012)
- Cita clave: "density-dependent predation only selects for cohesive swarming behavior when the predators are faster than the prey". Sin depredación dependiente de la densidad, la presa siguió dispersa tras 10.000 generaciones — [ar5iv 1310.6012](https://ar5iv.labs.arxiv.org/html/1310.6012)

**Olson, Hintze, Dyer, Moore & Adami (2016). "Exploring the coevolution of predator and prey morphology and behavior." Proc. ALIFE 2016, pp. 250–257. arXiv:1602.08802. [TEXTO COMPLETO vía ar5iv]**
- Hay confusión, modelada como P(captura) = 1/A_NV, donde A_NV es el número de presas *visibles* para el depredador a ≤30 m del objetivo. El ángulo de visión del depredador es evolucionable; empieza en 180° — [ar5iv 1602.08802](https://ar5iv.arxiv.org/html/1602.08802)
- Hay una correlación negativa significativa entre el ángulo de visión del depredador y la densidad del enjambre (P≤0,001, 30 réplicas). Cuando la presa empieza a agruparse, el depredador evoluciona hacia ángulos de menos de 100° — [ar5iv 1602.08802](https://ar5iv.arxiv.org/html/1602.08802)
- Los autores lo interpretan como un ciclo: visión focalizada → la presa se dispersa; visión amplia → la presa se agrupa. Proponen que un sistema visual híbrido (estrecho y de alta agudeza para seguir, amplio y grueso para detectar) cerraría el ciclo — [arXiv abs](https://www.arxiv.org/abs/1602.08802)
- Parámetros de movimiento: el depredador es 3× más rápido y gira 6°/paso; la presa gira 8°. Estos parámetros no se variaron — [ar5iv 1602.08802](https://ar5iv.arxiv.org/html/1602.08802)

**Demšar, Hemelrijk, Hildenbrandt & Lebar Bajec (2015). "Simulating predator attacks on schools: Evolving composite tactics." Ecological Modelling 304: 22–33. DOI 10.1016/j.ecolmodel.2015.02.018. [SOLO ABSTRACT]**
- Modelo individual de un depredador frente a un cardumen polarizado. Con algoritmos genéticos evolucionan la probabilidad de cada táctica de ataque, la distancia a la que se detiene la dispersión y el radio de búsqueda de la presa más aislada. No evolucionan la velocidad ni el giro del depredador — [research.rug.nl](https://research.rug.nl/en/publications/simulating-predator-attacks-on-schools-evolving-composite-tactics/); [RePEc](https://ideas.repec.org/a/eee/ecomod/v304y2015icp22-33.html)
- Resultados:
  - La respuesta retardada de la presa es una defensa eficiente.
  - La confusión es importante para que evolucionen las tácticas compuestas.
  - Con confusión, el depredador que dispersa el grupo caza mucho mejor.
  — [research.rug.nl](https://research.rug.nl/en/publications/simulating-predator-attacks-on-schools-evolving-composite-tactics/)
- Trabajo previo relacionado: Demšar & Lebar Bajec (2014, Artificial Life), "Simulated predator attacks on flocks: a comparison of tactics". Según un snippet de búsqueda, el vuelo en bandada social es la respuesta óptima frente a depredadores que atacan sobre todo a individuos aislados. Solo vi el snippet, no lo verifiqué — [catálogo CAS](https://katalog.lib.cas.cz/KNAV/EdsRecord/edsair,edsair.doi.dedup.....92794c79af1f1547ebc416981b3ef751)

**Chen & Kolokolnikov (2014). "A minimal model of predator–swarm interactions." J. R. Soc. Interface 11: 20131208. arXiv:1403.3250. PMC3973366. [SOLO ABSTRACT/resúmenes]**
- Modelo de partículas de primer orden, sin inercia, en el que lo que se varía es la "fuerza" del depredador, no su radio de giro. Con un depredador débil, el enjambre escapa entero. Con fuerza intermedia, el depredador alcanza al enjambre pero no captura: las presas forman un anillo a su alrededor (el abstract lo describe como "confusión"). Con fuerza alta aparece una persecución compleja o caótica y hay capturas. La transición se da por una bifurcación de Hopf con umbral analítico — [arXiv 1403.3250](https://arxiv.org/pdf/1403.3250); [PMC3973366](https://pmc.ncbi.nlm.nih.gov/articles/PMC3973366)

**Kunz, Züblin & Hemelrijk (2006). "On prey grouping and predator confusion in artificial fish schools." Proc. 10th Int. Conf. Artificial Life (ALIFE X), MIT Press, pp. 365–371. [SOLO REGISTRO BIBLIOGRÁFICO]**
- El registro de la Universidad de Groningen confirma la conferencia y las páginas, pero el snippet no muestra los autores — [research.rug.nl](https://research.rug.nl/en/publications/on-prey-grouping-an-predator-confusion-in-artificial-fish-schools/)
- Un artículo posterior lo resume así: con redes neuronales evolucionadas, un depredador confundible puede bastar para que evolucione el comportamiento colectivo — [PMC5171647](https://pmc.ncbi.nlm.nih.gov/articles/PMC5171647)

**Zheng, Kashimori, Hoshino, Fujita & Kambara (2005). "Behavior pattern (innate action) of individuals in fish schools generating efficient collective evasion from predation." J. Theor. Biol. 235: 153–167. DOI 10.1016/j.jtbi.2004.12.025. [SOLO ABSTRACT]**
- Combina tres patrones de comportamiento componentes con pesos elegidos para minimizar la probabilidad de que cualquier miembro sea comido. Según un trabajo posterior, el cardumen resulta óptimo frente al comportamiento individualista. No pude confirmar si se varió la maniobrabilidad del depredador — [COMSES](https://catalog.comses.net/publications/87392); [ar5iv 2210.03989](https://ar5iv.labs.arxiv.org/html/2210.03989)

**Papadopoulou, Hildenbrandt & Hemelrijk: modelo StarEscape (bioRxiv 2024, "Starling murmurations under predation" / "Mechanisms driving collective escape patterns in starling flocks"). [SOLO SNIPPETS]**
- Modelo de estorninos con estados (flocking, alarma, escape, refracción), validado contra datos con el RobotFalcon. Según los snippets, **no simula capturas**, así que no estima el éxito de caza en función de la agilidad del depredador — [bioRxiv v3](https://www.biorxiv.org/content/10.1101/2024.10.27.620514v3.full.pdf)
- Marco relacionado: Papadopoulou, Hildenbrandt & Hemelrijk (2025), "A Data-Inspired Framework to Simulate Collective Behaviour of Predator-Prey Systems", Adaptive Behavior — [SAGE](https://journals.sagepub.com/doi/10.1177/10597123251364750)

**Hein, Rosenthal, Hagstrom, Berdahl, Torney & Couzin (2015). "The evolution of distributed sensing and collective computation in animal populations." eLife 4:e10955. DOI 10.7554/eLife.10955. [SOLO ABSTRACT]**
- **No es relevante para depredadores.** Trata la detección colectiva de gradientes de recursos (las presas no sienten el gradiente directamente, sino a través de las interacciones sociales). No incluye depredador — [PubMed](https://pubmed.ncbi.nlm.nih.gov/26652003/)

**Yang (2021). "Incorporating the confusion effect into the simulated evolution of crowded selfish herds." [SOLO REGISTRO]**
- La confusión se debilita al aumentar la densidad del grupo; una confusión fuerte favorece geometrías de enjambre estables y muy coordinadas — [XJTLU](https://scholar.xjtlu.edu.cn/en/publications/incorporating-the-confusion-effect-into-the-simulated-evolution-o/)

### Inferences
- La percepción del depredador sí se ha variado (ángulo de visión, retina gruesa, presas "visibles" en la confusión) y tiene un efecto fuerte. En Olson et al., el beneficio del enjambre **depende de que el depredador tenga percepción limitada o confundible**. Con un depredador "perfecto" (sin confusión) y ataques aleatorios dentro del campo visual, la presa evoluciona a dispersarse.
- Sin confusión, el agrupamiento puede seguir evolucionando por geometría de ataque (ataques desde fuera → *selfish herd*) o por dilución y depredación dependiente de la densidad. Esto exige un depredador **más rápido** que la presa. Es la única dependencia verificada respecto a un parámetro locomotor del depredador.
- En todos los modelos Olson el depredador gira menos que la presa (6° frente a 8° por paso). Nadie ha variado esa relación, así que el papel del radio de giro relativo sigue sin probarse en estos modelos evolutivos.

### Gaps
- No encontré ningún trabajo verificado que barra explícitamente el radio o la tasa de giro del depredador (o su aceleración) y mida el beneficio del agrupamiento.
- Faltan por verificar (no aparecieron en mis búsquedas o no pude acceder): Storms et al. 2019; Inada & Kawachi 2002 (una tesis cita un radio de giro mínimo de 2,88 BL que probablemente procede de ese trabajo: [Yang PhD, Birmingham](https://etheses.bham.ac.uk/7249/1/Yang17PhD.pdf)); Lee 2006; Bode/Faria; Lin & Abaid; Kolpas et al.
- El texto completo de Demšar 2015 y de Kunz 2006 no estaba accesible (core.ac.uk devolvió 403).

## 2. Trabajos de vida artificial y neuroevolución que coevolucionan persecución y evasión y reportan agrupamiento

### Takeaway
La única serie verificada con texto completo es la de Olson et al. (2013, 2016a, 2016b), resumida en la sección 1. Los clásicos (Werner & Dyer 1993; Reynolds; Cliff & Miller; Ward, Gobet & Kendall 2001) no los pude verificar en esta sesión.

### Cited Findings
- En la coevolución de Olson et al. con depredación dependiente de la densidad, el enjambre evoluciona solo si el depredador es más rápido que la presa — [ar5iv 1310.6012](https://ar5iv.labs.arxiv.org/html/1310.6012)
- En la coevolución con ángulo de visión evolucionable, el depredador reduce su campo visual cuando la presa se agrupa, y existe una correlación negativa entre el ángulo de visión y la densidad del enjambre — [ar5iv 1602.08802](https://ar5iv.arxiv.org/html/1602.08802)
- Existe un trabajo ALIFE VIII (2002), "Evolving Schooling Behaviors to Escape from Predator". Según el snippet de búsqueda, de él emergen comportamientos de evasión con ventaja de cardumen. No pude abrir el PDF (error de certificado), así que no conozco el modelo del depredador — [alife8 proceedings](http://alife8.alife.org/proceedings/sub3614.pdf)

### Inferences
- La coevolución tiende a producir una carrera armamentística en la percepción del depredador (estrechar el campo visual frente a la confusión), más que en su maniobrabilidad, al menos en los modelos donde la percepción es evolucionable.

### Gaps
- Werner & Dyer 1993 ("Evolution of herding behavior in artificial animals", SAB'92); Reynolds 1994 (coevolución de persecución y evasión en el "juego de tag"); Cliff & Miller 1995/1996; Ward, Gobet & Kendall 2001 (Artificial Life 7); Nolfi & Floreano (robots depredador-presa). **[NO VERIFICADOS]**: no los busqué ni los leí por el límite de llamadas. No deben citarse sin comprobación.

## 3. Teoría analítica: radio de giro del depredador frente al de la presa y su extensión a grupos

### Takeaway
Howland (1974) es la referencia base del "turning gambit": una presa más lenta pero más ágil puede escapar de un perseguidor más rápido con aceleración lateral limitada mediante un giro bien sincronizado. No encontré una extensión analítica verificada a grupos.

### Cited Findings
- Howland, H. C. (1974). "Optimal strategies for predator avoidance: the relative importance of speed and manoeuvrability." J. Theor. Biol. 47(2): 333–350 — [Scilit](https://scilit.net/publications/3367617f2a6d2601f0350720f16dd2e2) **[SOLO REGISTRO; contenido descrito por trabajos que lo citan]**
- Un trabajo de 2018 en Automatica (Princeton) resume a Howland así: un evasor más lento pero más ágil puede escapar de un perseguidor más rápido con aceleración lateral limitada — [ScoLeo Automatica 2018](https://naomi.princeton.edu/wp-content/uploads/sites/744/2021/03/ScoLeoAutomatica2018.pdf)
- Wilson et al. (eLife 2015), "Mass enhances speed but diminishes turn capacity in terrestrial pursuit predators", aporta la base empírica del compromiso entre velocidad y capacidad de giro en depredadores grandes (solo snippet) — [eLife 06487](https://elifesciences.org/articles/06487)
- Hay modelos geométricos de escape que incluyen el radio de giro mínimo del depredador. El modelo de Domenici es un caso especial del de Corcoran con radio de giro del depredador infinito — [PMC10065801](https://pmc.ncbi.nlm.nih.gov/articles/PMC10065801/)

### Inferences
- Combinando Howland con Olson et al.: en los modelos evolutivos el depredador ya es más rápido y menos ágil que la presa, que es justo el régimen de Howland. Que el enjambre no evolucione allí sin confusión ni geometría de ataque sugiere que la agilidad relativa favorece el escape individual (el "turning gambit") más que el agrupamiento. Esto es una hipótesis mía, no un resultado publicado.

### Gaps
- No pude leer Howland 1974 ni Weihs & Webb 1984 en texto completo.
- No encontré trabajos que extiendan analíticamente el "turning gambit" a grupos (por ejemplo, cómo cambia la ventaja del grupo según la relación entre los radios de giro del depredador y de la presa).
