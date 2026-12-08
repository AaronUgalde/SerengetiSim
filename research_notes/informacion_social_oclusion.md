# Oclusión visual e información social sobre el depredador: revisión para el paper 2

> Informe del agente de investigación bibliográfica, 2026-12-08. Responde a `research_notes/prompt_informacion_social.md`.
> **Cómo se verificó:** cada trabajo marcado ✔ se leyó en texto completo (PMC/Europe PMC, arXiv, repositorio KOPS) o al menos en su resumen oficial (Europe PMC, arXiv, página de la revista); se indica cuál. Los números citados salen de esos textos. Lo marcado **(sin verificar)** no se pudo leer o la cita es dudosa.
> No se modificó código ni otros archivos del proyecto.

---

## 0. Correcciones a las pistas del prompt

| pista del prompt | lo que es en realidad |
|---|---|
| Strandburg-Peshkin et al. 2013, **PNAS** | Es *Current Biology* 23(17):R709–R711 (nota corta). |
| Poel et al. 2022, criticalidad en **molly sulfurosa** | Poel et al. 2022 (*Science Advances*) es con **golden shiners** (*Notemigonus crysoleucas*). Lo de la molly sulfurosa es Gómez-Nava et al. 2023 (*Nature Physics*) y Doran et al. 2022 (*Current Biology*). |
| Hein et al. 2015, **PNAS**, información colectiva sobre el depredador | Es *eLife* 4:e10955 y trata de **seguir gradientes de recurso**, no de depredadores. Sirve como precedente de "la detección social evoluciona", no de antidepredación. |
| Kunz y Hemelrijk | Kunz y Hemelrijk 2012, *Applied Animal Behaviour Science* 138:142–151 (cardúmenes de hasta 10 000 con percepción obstruida). |
| Collignon et al. | Collignon, Séguret y Halloy 2016, *R. Soc. Open Sci.* 3:150473. |
| Davidson et al. 2021 | *J. R. Soc. Interface* 18:20210142. |
| Monk et al.; "Kaiser / Ioannou" | **No encontré** ningún trabajo que encaje (evolución de dependencia social con oclusión). De Ioannou sí hay trabajos relacionados (Ioannou et al. 2012, 2019; MacGregor, Herbert-Read e Ioannou 2020). "Monk" y "Kaiser" quedan **sin verificar**; probablemente son recuerdos erróneos. |
| Proctor et al. | Proctor, Broom y Ruxton 2001, *J. Theor. Biol.* 211:409–417 (verificado el resumen). |

**Propuestas para `LITERATURA.md`** (no lo edité): añadir una sección "Paper 2" con las entradas ✔ de abajo. Las más importantes son Davidson et al. 2021, Poel et al. 2022, Klamser y Romanczuk 2021, Rosenthal et al. 2015 y Pita et al. 2015. Si en ESTADO.md §10 aparece "Strandburg-Peshkin 2013 (PNAS)", cambiarlo a *Current Biology*.

---

## 1. Redes visuales y oclusión en grupos reales

**Strandburg-Peshkin, Twomey, Bode, Kao, Katz, Ioannou, Rosenthal, Torney, Wu, Levin y Couzin (2013).** *Visual sensory networks and effective information transfer in animal groups.* Current Biology 23(17):R709–R711. [doi:10.1016/j.cub.2013.07.059](https://doi.org/10.1016/j.cub.2013.07.059) ✔ texto completo (KOPS)
- Grupos de 70 golden shiners, 25 eventos de liderazgo (unos pocos peces entrenados van hacia un estímulo). Reconstruyen el campo visual de cada pez cuadro a cuadro.
- Comparan redes métricas, topológicas, de Voronoi y **visuales**: un vecino cuenta si no está ocluido y su ángulo subtendido supera un umbral. La red visual es la que mejor explica cómo se propaga la respuesta; Voronoi queda segunda.
- Con el mismo grado medio, las redes visuales tienen eficiencia parecida pero **transitividad mucho menor**: cada vecino visible aporta información menos redundante.

**Rosenthal, Twomey, Hartnett, Wu y Couzin (2015).** *Revealing the hidden networks of interaction in mobile animal groups allows prediction of complex behavioral contagion.* PNAS 112(15):4690–4695. [doi:10.1073/pnas.1420068112](https://doi.org/10.1073/pnas.1420068112) ✔ texto completo (KOPS)
- 138 sobresaltos espontáneos en cardúmenes de unos 150 peces. Los peces no distinguen un sobresalto espontáneo de uno inducido por un estímulo real: la falsa alarma se propaga igual.
- **Si el iniciador está ocluido, el vecino casi nunca responde**, por cerca que esté. Los mejores predictores de respuesta son el log de la distancia métrica y el **rango del área angular** (ser el vecino más grande en la retina). El tamaño de la cascada sigue una distribución amplia y la ola viaja a unas dos veces la velocidad máxima de nado.
- Para nosotros, el canal social es la visibilidad y el tamaño angular del iniciador. Nuestra retina ya da ambos (cercanía por sector y oclusión), pero no da una señal de sobresalto saliente (ver §5).

**Sosna, Twomey, Bak-Coleman, Poel, Daniels, Romanczuk y Couzin (2019).** *Individual and collective encoding of risk in animal groups.* PNAS 116(41):20556–20561. [doi:10.1073/pnas.1905585116](https://doi.org/10.1073/pnas.1905585116) ✔ texto completo (KOPS)
- Con sustancia de alarma (Schreckstoff), los shiners se juntan (cae la distancia al vecino más cercano), **ven menos vecinos** y las cascadas crecen. Los umbrales individuales de respuesta no cambian.
- El riesgo queda "codificado" en la estructura espacial del grupo, no en reglas individuales nuevas. En nuestro modelo, la densidad es en sí misma una palanca de la transmisión.

**Poel, Daniels, Sosna, Twomey, Leblanc, Couzin y Romanczuk (2022).** *Subcritical escape waves in schooling fish.* Science Advances 8(25):eabm6385. [doi:10.1126/sciadv.abm6385](https://doi.org/10.1126/sciadv.abm6385), [arXiv:2108.05537](https://arxiv.org/abs/2108.05537) ✔ texto completo (Europe PMC)
- Grupos de 40 shiners; redes visuales con oclusión (cuerpos como elipses, umbral de 0,02 rad). **Al aumentar la densidad hay menos enlaces, pero más fuertes, por oclusión.**
- Los cardúmenes son subcríticos: distancia mediana al vecino de 1,23 cuerpos en condición basal y 0,68 en alarma, mientras que la máxima sensibilidad estaría en 0,3–0,4 cuerpos.
- Modelo de pagos: el número de peces que **ven directamente** a un depredador a 10 cuerpos del borde baja con la densidad, y la sensibilidad social sube. Hay dos óptimos: uno disperso (máximo acceso visual propio) y uno cerca de la criticalidad (máxima transmisión social). Cuál gana depende del costo relativo de falsas alarmas frente a no detectar.
- Es la formulación más cercana a nuestra pregunta: **la oclusión intercambia información propia por social**.

**Davidson, Sosna, Twomey, Sridhar, Leblanc y Couzin (2021).** *Collective detection based on visual information in animal groups.* J. R. Soc. Interface 18:20210142. [doi:10.1098/rsif.2021.0142](https://doi.org/10.1098/rsif.2021.0142) ✔ texto completo (Europe PMC)
- Grupos de 10, 30, 70 y 151 shiners. Miden la "cobertura de detección": la fracción de direcciones externas que cada pez ve sin que un vecino la tape. Usan un ángulo ciego trasero de 25°.
- **En grupos de 10 casi todos ven en casi todas las direcciones; al crecer el grupo, la cobertura media cae por oclusión y pasa a depender de la posición** (centro frente a borde). La varianza entre individuos crece con N.
- **El ángulo ciego pesa más en grupos pequeños**, porque en los grandes la vista hacia atrás ya está tapada por vecinos. Un modelo geométrico simple (bloqueo exponencial con la distancia al borde) reproduce el escalado con N. Por la forma alargada de los peces, se detecta mejor hacia el frente del grupo que hacia los lados.

**Pearce, Miller, Rowlands y Turner (2014).** *Role of projection in the control of bird flocks.* PNAS. [doi:10.1073/pnas.1402202111](https://doi.org/10.1073/pnas.1402202111), [arXiv:1407.2414](https://arxiv.org/abs/1407.2414) ✔ texto completo (arXiv); volumen y páginas sin comprobar.
- Las bandadas de estorninos son **marginalmente opacas**: desde el interior aún se ve cielo en muchas direcciones (opacidad media ≈ 0,41 en imágenes públicas).
- Argumento de campo medio: la probabilidad de que una línea de visión salga del grupo es aproximadamente exp(−ρ·b·R^(d−1)); en 2D, ≈ exp(−N·b/R). Una reducción pequeña de la separación lleva al grupo de "casi transparente" a "casi opaco".
- Para nosotros, esa fórmula da **la palanca cuantitativa** para decidir N, el radio corporal y la densidad.

**MacGregor, Herbert-Read e Ioannou (2020).** *Information can explain the dynamics of group order in animal collective behaviour.* Nat. Commun. 11:2737. [doi:10.1038/s41467-020-16578-x](https://doi.org/10.1038/s41467-020-16578-x) ✔ resumen
- En espinosos, los grupos **desordenados** cubren más campo visual y el primero en detectar comida llega antes (información propia). Los **ordenados** transmiten más rápido a los demás (información social).
- Es el mismo intercambio visto desde otro ángulo: la estructura del grupo decide cuánta información es propia y cuánta social.

**Gómez-Nava et al. (2023).** *Fish shoals resemble a stochastic excitable system driven by environmental perturbations.* Nature Physics 19:663–669. [doi:10.1038/s41567-022-01916-1](https://doi.org/10.1038/s41567-022-01916-1) ✔ resumen. **Doran et al. (2022).** *Fish waves as emergent collective antipredator behavior.* Current Biology 32(3):708–714. [doi:10.1016/j.cub.2021.11.068](https://doi.org/10.1016/j.cub.2021.11.068) ✔ resumen
- Son los trabajos con molly sulfurosa (*Poecilia sulphuraria*). Hay olas de buceo masivas tras ataques de aves, y las olas inducidas duplican el tiempo hasta el siguiente ataque. No miden oclusión.

**Respuesta a las preguntas del eje:**
- *¿Cómo se mide quién ve a quién?* Reconstrucción del campo visual por trazado de rayos con cuerpos opacos (elipses) y un umbral de ángulo subtendido (≈ 0,02 rad en Poel; umbral ajustado en Strandburg-Peshkin).
- *¿Qué fracción no ve al depredador?* Depende de N y de la posición. Con 10 peces casi nadie queda ciego al exterior; con 70–151 la cobertura cae y es mínima en el centro (Davidson). No encontré un número único tipo "el X % no ve al depredador": Poel lo modela como N_vis(densidad).
- *¿Cómo depende de densidad, tamaño y forma?* La oclusión crece con N y con la densidad (Pearce, Davidson, Poel, Sosna). Los grupos alargados ven más hacia el frente (Davidson). Los grupos desordenados ven más (MacGregor).

---

## 2. Modelos de enjambre basados solo en visión y con oclusión

**Bastien y Romanczuk (2020).** *A model of collective behavior based purely on vision.* Science Advances 6(6):eaay0792. [doi:10.1126/sciadv.aay0792](https://doi.org/10.1126/sciadv.aay0792) ✔ texto completo (Europe PMC)
- Cada agente recibe solo la proyección binaria 1D de los vecinos sobre su retina (con oclusión) y responde a esa proyección y a sus derivadas espaciales y temporales. Usan visión de **360° sin ángulo ciego**.
- Hay movimiento colectivo ordenado **sin derivadas temporales** (sin flujo óptico) y sin colisiones en ciertas regiones del diagrama de fases. Por la oclusión, cada agente percibe solo un subconjunto del grupo y la coordinación global baja con N.
- Precedente directo de nuestra retina sin rumbo ni velocidad de los vecinos. No incluye depredador ni evolución.

**Kunz y Hemelrijk (2012).** *Simulations of the social organization of large schools of fish whose perception is obstructed.* Applied Animal Behaviour Science 138:142–151. [doi:10.1016/j.applanim.2012.02.002](https://doi.org/10.1016/j.applanim.2012.02.002) ✔ solo resumen (vía buscador y CoMSES)
- Cardúmenes de hasta 10 000 con percepción obstruida. **Hasta unos 30 individuos casi no hay enmascaramiento** y el grupo se comporta igual que con percepción global. En cardúmenes grandes la oclusión vuelve local la interacción y da formas complejas.
- **Implicación directa:** con 50 presas en grupos flojos estamos cerca del régimen en que la oclusión apenas cambia nada.

**Collignon, Séguret y Halloy (2016).** *A stochastic vision-based model inspired by zebrafish collective behaviour in heterogeneous environments.* R. Soc. Open Sci. 3:150473. [doi:10.1098/rsos.150473](https://doi.org/10.1098/rsos.150473) ✔ texto completo (Europe PMC)
- Percepción por ángulo sólido con un campo de 270° y alcance infinito, calibrada con peces cebra (grupos de 10). No trata la oclusión de forma explícita (no la encontré en el texto) ni al depredador.

**Mezey, Deffner, Kurvers y Romanczuk (2024).** *Visual social information use in collective foraging.* PLOS Comput. Biol. 20(5):e1012087. [doi:10.1371/journal.pcbi.1012087](https://doi.org/10.1371/journal.pcbi.1012087) ✔ texto completo (revista)
- Forrajeo con proyección visual 1D de los agentes que explotan un parche; oclusión activable y campo visual variable de 0 a 360°.
- **La oclusión mejora la eficiencia colectiva**: evita que los agentes muy sociales se amontonen ("unirse capa por capa"). El campo visual óptimo suele ser intermedio y más amplio en grupos pequeños.
- No hay evolución, solo barridos de parámetros; los autores proponen evolucionarlo como trabajo futuro. Es el precedente más claro de "oclusión × campo visual × uso de información social", pero en forrajeo.

**Pearce et al. (2014):** ver eje 1. Es un modelo de proyección (bordes cielo–ave) que acelera la transferencia de información de largo alcance.

**Castro, Ruffier y Eloy (2024).** *Modeling collective behaviors from optic flow and retinal cues.* Physical Review Research. [arXiv:2305.06733](https://arxiv.org/abs/2305.06733) ✔ resumen; volumen sin verificar.
- Agentes guiados solo por flujo óptico y señales retinales reproducen enjambre, cardumen y remolino. Es la versión "con derivadas" del enfoque de Bastien y Romanczuk.

**¿Qué parámetros de visión cambian la dependencia de los vecinos?**
- **Campo visual:** con 360° (Bastien), el único límite es la oclusión. Con campos restringidos baja el orden (Mezey; seguimiento con robots de Mezey et al. 2024, [arXiv:2406.17106](https://arxiv.org/abs/2406.17106), solo resumen). Los modelos usan a menudo 300° (60° ciegos) para peces, pero el valor medido en shiners es 335° (Pita et al. 2015, eje 5).
- **Umbral o resolución angular:** controla cuántos vecinos cuentan (Strandburg-Peshkin, Poel).
- **Alcance:** en Collignon es infinito. En nuestro piloto, con alcance 25 a velocidad 1,5 no da tiempo a reaccionar.
- **N y densidad:** determinan la opacidad (Pearce, Kunz y Hemelrijk, Davidson).

---

## 3. Transferencia de información sobre el depredador y la "ola de Trafalgar"

**Treherne y Foster (1981).** *Group transmission of predator avoidance behaviour in a marine insect: the Trafalgar effect.* Animal Behaviour 29(3):911–917. [doi:10.1016/S0003-3472(81)80028-0](https://doi.org/10.1016/S0003-3472(81)80028-0) ✔ solo la cita; contenido por fuentes secundarias.
- *Halobates robustus* (Galápagos). Según quienes lo citan, la ola de alarma recorre el grupo **más rápido que el depredador que se acerca**, de modo que los individuos lejanos huyen antes de verlo. No pude leer el texto ni comprobar números.

**Couzin, Krause, Franks y Levin (2005).** *Effective leadership and decision-making in animal groups on the move.* Nature 433:513–516. [doi:10.1038/nature03236](https://doi.org/10.1038/nature03236) ✔ resumen
- Una minoría informada puede guiar al grupo sin señales explícitas, y cuanto más grande el grupo, menor la fracción informada necesaria. Es la base de "no hace falta que todos vean al depredador".

**Couzin (2009).** *Collective cognition in animal groups.* Trends Cogn. Sci. 13:36–43. [doi:10.1016/j.tics.2008.10.002](https://doi.org/10.1016/j.tics.2008.10.002) ✔ resumen. Revisión sobre amplificación y decaimiento de la información en grupos.

**Handegard, Boswell, Ioannou, Leblanc, Tjøstheim y Couzin (2012).** *The dynamics of coordinated group hunting and collective information transfer among schooling prey.* Current Biology 22(13):1213–1217. [doi:10.1016/j.cub.2012.04.050](https://doi.org/10.1016/j.cub.2012.04.050) ✔ resumen
- Con sonar en campo, los depredadores atacan en grupos coordinados, hasta 5 en fila. Fragmentar el cardumen sube el riesgo per cápita cuando los cardúmenes quedan por debajo de unos 2 m². Es relevante para la opción de "múltiples depredadores".

**Herbert-Read, Buhl, Hu, Ward y Sumpter (2015).** *Initiation and spread of escape waves within animal groups.* R. Soc. Open Sci. 2:140355. [doi:10.1098/rsos.140355](https://doi.org/10.1098/rsos.140355), [arXiv:1409.6750](https://arxiv.org/abs/1409.6750) ✔ texto completo (Europe PMC)
- Ataque simulado (una paleta que se lanza contra el frente del grupo) sobre *Pseudomugil signifer*. **Unos pocos que detectan el peligro** inician la ola: el 8,1 ± 11 % se mueve a más del doble de la velocidad media en el primer segundo.
- Modelo con un 10 % informado al frente: la densidad decide si el grupo gira a tiempo. **En grupos densos los no informados son los de mayor riesgo; en grupos dispersos, los informados.**
- El valor de la información social depende de la densidad, no solo de la oclusión.

**Ward, Herbert-Read, Sumpter y Krause (2011).** *Fast and accurate decisions through collective vigilance in fish shoals.* PNAS 108(6):2312–2315. [doi:10.1073/pnas.1007102108](https://doi.org/10.1073/pnas.1007102108) ✔ resumen
- La velocidad y la exactitud de las decisiones bajo amenaza **crecen con el tamaño del grupo**, por división de vigilancia más transmisión social, no porque haya mejores individuos.

**Sosna et al. (2019) y Poel et al. (2022):** ver eje 1. Son redes de sobresalto con falsas alarmas y criticalidad.

**Papadopoulou, Hildenbrandt, Sankey, Portugal y Hemelrijk (2022).** *Self-organization of collective escape in pigeon flocks.* PLOS Comput. Biol. 18(1):e1009772. [doi:10.1371/journal.pcbi.1009772](https://doi.org/10.1371/journal.pcbi.1009772) ✔ resumen
- Con palomas atacadas por un halcón robótico (GPS), el patrón de escape colectivo emerge de una regla de evitar al depredador **independiente de la distancia**. No modela oclusión.

**Kilpatrick (2026).** *Social discounting enables fast and reliable collective escape.* [arXiv:2608.14965](https://arxiv.org/abs/2608.14965) ✔ resumen (preprint, sin revisión por pares)
- Acumuladores de evidencia: tratar a un vecino quieto como evidencia de seguridad hace al grupo más rápido y más exacto que el individuo. Las cascadas son subcríticas en calma y supercríticas bajo amenaza. Se aplica a mollies sulfurosas.

**Marras y Domenici (2012), herring** *(sin verificar)*: el repositorio del CNR lista "Information transfer and antipredator maneuvers in schooling herring" (Marras y Domenici, 2012), pero no pude confirmar la revista ni si Batty es coautor.

**¿Cuándo es más rápida la información social que la detección propia, y cuánto vale reaccionar a tiempo?**
- **Cuando el individuo no puede ver al depredador:** por oclusión (centro del grupo grande; Davidson), por estar fuera del campo visual o por la distancia.
- **Cuando la ola es más rápida que el depredador.** Rosenthal mide unas 2 veces la velocidad máxima de nado; Treherne y Foster, por fuentes secundarias, la sitúan por encima de la velocidad del depredador. Eso exige una respuesta de sobresalto **saliente** y rápida.
- **Cuando reaccionar a tiempo cambia el resultado.** Herbert-Read lo muestra con la densidad y el riesgo según estar informado o no. Si el depredador es tanto más rápido que la presa que la huida no sirve (nuestro piloto 1), la información no vale nada.
- Ninguno de los trabajos leídos da una fórmula general del "valor de reaccionar a tiempo"; Poel lo formaliza como costo de falsos negativos frente a falsos positivos.

---

## 4. Evolución de la vigilancia y del uso de información social

**Lima (1995).** *Back to the basics of anti-predatory vigilance: the group-size effect.* Animal Behaviour 49(1):11–20. [doi:10.1016/0003-3472(95)80149-9](https://doi.org/10.1016/0003-3472(95)80149-9) ✔ solo la cita. Según fuentes secundarias, critica el supuesto de detección colectiva perfecta (que todos se enteran cuando uno detecta).

**Lima y Zollner (1996).** *Anti-predatory vigilance and the limits to collective detection: visual and spatial separation between foragers.* Behav. Ecol. Sociobiol. 38:355–363. [doi:10.1007/s002650050252](https://doi.org/10.1007/s002650050252) ✔ resumen
- En bandadas de gorriones, **pequeñas separaciones visuales** entre individuos limitan mucho la detección colectiva y debilitan el efecto del tamaño del grupo sobre la vigilancia.
- Es la evidencia empírica clásica de que la **obstrucción visual** cambia el valor de la información social, aunque en el sentido de reducir la transmisión, no de crear dependencia.

**Olson, Haley, Dyer y Adami (2015).** *Exploring the evolution of a trade-off between vigilance and foraging in group-living organisms.* R. Soc. Open Sci. 2:150135. [doi:10.1098/rsos.150135](https://doi.org/10.1098/rsos.150135), [arXiv:1408.1906](https://arxiv.org/abs/1408.1906) ✔ texto completo (ar5iv)
- Redes de Markov que eligen entre vigilar y comer, **sin sensores**. La transmisión social está **impuesta**: si el blanco vigila, la captura tiene éxito un 10 % de las veces; si vigila otro del grupo, un 30 %; si nadie, un 100 %.
- La vigilancia colectiva basta para seleccionar el forrajeo en grupo cuando hay alto parentesco y semelparidad.
- Es del mismo grupo que Olson 2013, pero la información social está puesta a mano. **Es justo lo que nuestro diseño evita.**

**Guttal y Couzin (2010).** *Social interactions, information use, and the evolution of collective migration.* PNAS 107(37):16172–16177. [doi:10.1073/pnas.1006874107](https://doi.org/10.1073/pnas.1006874107) ✔ resumen
- Cuando obtener información del ambiente es **costoso**, evoluciona una minoría que la adquiere y una mayoría que se guía socialmente. Es el ejemplo canónico de **evolución de la dependencia social**, pero por costo de información, no por oclusión.

**Hein, Rosenthal, Hagstrom, Berdahl, Torney y Couzin (2015).** *The evolution of distributed sensing and collective computation in animal populations.* eLife 4:e10955. [doi:10.7554/eLife.10955](https://doi.org/10.7554/eLife.10955) ✔ texto completo (PDF de eLife)
- Individuos egoístas evolucionan una velocidad base y una sensibilidad a un recurso. La población evolucionada **percibe el gradiente vía interacciones sociales** y queda cerca de transiciones abruptas de estado colectivo.
- No hay depredador ni visión.

**Klamser y Romanczuk (2021).** *Collective predator evasion: putting the criticality hypothesis to the test.* PLOS Comput. Biol. 17(3):e1008832. [doi:10.1371/journal.pcbi.1008832](https://doi.org/10.1371/journal.pcbi.1008832), [arXiv:2009.02079](https://arxiv.org/abs/2009.02079) ✔ texto completo (revista, primeros 100 000 caracteres)
- Es el **trabajo más cercano al nuestro**. N = 400 presas con interacción por vecinos de Voronoi. **La presa solo siente al depredador si este es su vecino de Voronoi**, lo que es oclusión implícita.
- El depredador arranca fuera del grupo, a 2 veces la velocidad de la presa, y se dirige al centro de masas.
- Evolucionan la fuerza de alineamiento. El ESS acaba en la fase ordenada, lejos de la criticalidad, y **crece linealmente con la fuerza de huida**. Los autores lo explican como equilibrio entre información social (ayuda a quien no siente al depredador) e información propia (los vecinos no informados frenan a quien sí lo siente).
- La captura está fuertemente anticorrelacionada con la distancia entre individuos (R ≈ −0,69).
- **Diferencias con nosotros:** la oclusión no se manipula como factor, el fenotipo es un parámetro (alineamiento) y no una red neuronal, y la percepción es Voronoi, no rayos.

**Wood y Ackland (2007).** *Evolving the selfish herd: emergence of distinct aggregating strategies in an individual-based model.* Proc. R. Soc. B 274:1637–1642. [doi:10.1098/rspb.2007.0306](https://doi.org/10.1098/rspb.2007.0306) ✔ resumen
- Agregación evolucionada por GA bajo depredación y forrajeo, con dos tipos de grupo estables. Es la fuente del campo de 300° y 60° ciegos que muchos modelos copian (según Pita et al. 2015).

**Witkowski e Ikegami (2016).** *Emergence of swarming behavior: foraging agents evolve collective motion based on signaling.* PLoS ONE 11(4):e0152756. [doi:10.1371/journal.pone.0152756](https://doi.org/10.1371/journal.pone.0152756) ✔ resumen
- Redes neuronales evolucionadas que solo oyen señales de otros (no detectan el recurso). El enjambre aparece con la comunicación y se rompe al apagarla. Es un buen modelo de **lesión como prueba causal** en ALIFE.

**Gray y Webster (2023).** *False alarms and information transmission in grouping animals.* Biological Reviews 98(3):833–848. ✔ resumen (repositorio de St Andrews); DOI sin comprobar.
- Las falsas alarmas son frecuentes y costosas en muchos taxones. Proponen un marco en dos etapas: percepción individual y procesamiento grupal.

**Pilgrim et al. (2025).** *Many-eyes and sentinels in selfish and cooperative groups.* [arXiv:2511.19093](https://arxiv.org/abs/2511.19093) ✔ resumen (preprint). Modelo analítico de vigilancia colectiva; no modela oclusión.

**Ioannou, Rocque, Herbert-Read, Duffield y Firth (2019).** *Predators attacking virtual prey reveal the costs and benefits of leadership.* PNAS 116:8925–8930. [doi:10.1073/pnas.1816323116](https://doi.org/10.1073/pnas.1816323116) ✔ resumen. Liderar al frente cuesta riesgo de depredación, pero menos que estar solo.

**Proctor, Broom y Ruxton (2001).** *Modelling antipredator vigilance and flight response in group foragers when warning signals are ambiguous.* J. Theor. Biol. 211:409–417. [doi:10.1006/jtbi.2001.2353](https://doi.org/10.1006/jtbi.2001.2353) ✔ resumen
- Cuando las señales son ambiguas (hay falsas alarmas) y huir es costoso, en la mayoría de los casos conviene responder a **detecciones múltiples** y no a una sola. Las aves que responden a todo vigilan menos y sobreviven peor.
- Es una regla de quórum; predice que con ruido y costo nuestra presa debería integrar a varios vecinos (cambio 5).

**¿Alguien ha mostrado que la oclusión *cause* la evolución de la dependencia social?** **No lo encontré** (ver §8).
- Lo más cercano es Klamser y Romanczuk 2021: la detección limitada a vecinos de Voronoi hace que evolucione un acoplamiento social que crece con el valor de la huida, pero no comparan con y sin oclusión.
- Mezey et al. 2024 manipula la oclusión, pero sin evolución y en forrajeo.
- Olson et al. 2015 impone la transmisión.
- Guttal y Couzin 2010 crea dependencia por costo, no por oclusión.

---

## 5. Cómo detectan las presas al depredador

**Dunn, Gebhardt, Naumann, Riegler, Ahrens, Engert y Del Bene (2016).** *Neural circuits underlying visually evoked escapes in larval zebrafish.* Neuron 89:613–628. [doi:10.1016/j.neuron.2015.12.021](https://doi.org/10.1016/j.neuron.2015.12.021) ✔ resumen
- Las larvas escapan de estímulos que se agrandan (looming) **cuando la imagen alcanza un tamaño crítico**. El tectum óptico codifica ese tamaño crítico, y la vía visual y la mecanosensorial comparten la salida premotora.

**Preuss, Osei-Bonsu, Weiss, Wang y Faber (2006).** *Neural representation of object approach in a decision-making motor circuit.* J. Neurosci. 26(13):3454–3464. [doi:10.1523/JNEUROSCI.5259-05.2006](https://doi.org/10.1523/JNEUROSCI.5259-05.2006) ✔ resumen
- En el pez dorado, la célula de Mauthner dispara el escape ante el looming con un umbral que es función (escalada dinámicamente) del **tamaño angular** θ(t) de la imagen.

**Temizer, Donovan, Baier y Semmelhack (2015).** *A visual pathway for looming-evoked escape in larval zebrafish.* Current Biology 25:1823–1834. [doi:10.1016/j.cub.2015.06.002](https://doi.org/10.1016/j.cub.2015.06.002) ✔ resumen
- Un disco oscuro que se expande provoca escapes rápidos; atenuarse, alejarse o un looming claro son mucho menos eficaces. **El tamaño angular es determinante para iniciar el escape.**

**Bhattacharyya, McLean y MacIver (2017).** *Visual threat assessment and reticulospinal encoding of calibrated responses in larval zebrafish.* Current Biology 27:2751–2762. [doi:10.1016/j.cub.2017.08.012](https://doi.org/10.1016/j.cub.2017.08.012) ✔ resumen
- Todas las larvas escapan al **mismo ángulo subtendido**, pero la velocidad de aproximación modula el tipo de escape. Las aproximaciones rápidas dan escapes cortos y estereotipados con reclutamiento de Mauthner; las lentas, escapes más lentos y variables.

**Domenici y Hale (2019).** *Escape responses of fish: a review of the diversity in motor control, kinematics and behaviour.* J. Exp. Biol. 222:jeb166009. [doi:10.1242/jeb.166009](https://doi.org/10.1242/jeb.166009) ✔ resumen
- Revisión: el escape (C-start) no es un todo o nada estereotipado, sino que varía con el contexto. También hay movimientos "tipo escape" sin amenaza, que son una fuente natural de falsas alarmas.

**Pita, Moore, Tyrrell y Fernández-Juricic (2015).** *Vision in two cyprinid fish: implications for collective behavior.* PeerJ 3:e1113. [doi:10.7717/peerj.1113](https://doi.org/10.7717/peerj.1113) ✔ texto completo (Europe PMC)
- Área ciega trasera en el plano horizontal: **25 ± 1,2° en golden shiner** y 21 ± 2,3° en pez cebra. La cobertura visual es de **335°** y 339°, y la binocular de unos 31–33°.
- Los modelos suelen suponer 300° (60° ciegos) siguiendo a Wood y Ackland 2007, un valor que viene de una sola especie.
- **Nuestra presa ve 180°, es decir, tiene 180° ciegos: siete veces más que un pez real.**

**Lemasson, Anderson y Goodwin (2013).** *Motion-guided attention promotes adaptive communications during social navigation.* Proc. R. Soc. B 280:20122003. [doi:10.1098/rspb.2012.2003](https://doi.org/10.1098/rspb.2012.2003) ✔ resumen
- Atender a los vecinos según su **movimiento** (y no a un número fijo de vecinos) hace que un individuo sobresaltado se convierta al instante en un nodo de información. Ajustando umbrales de movimiento, el grupo amortigua o amplifica la información social.

**Rosenthal et al. (2015):** ver eje 1. El sobresalto es un evento de alta velocidad (un "fast start"); lo predicen la distancia y el rango de área angular.

**Bastien y Romanczuk (2020); Castro, Ruffier y Eloy (2024):** ver eje 2. Las derivadas temporales de la retina (flujo óptico) dan alineamiento; sin ellas solo hay atracción y repulsión.

**¿Qué entrada mínima hace aprendible la reacción a un vecino que se sobresalta?**
- En la literatura, la señal social eficaz es un **cambio brusco** en la retina: un vecino que acelera al doble o más y cuyo tamaño angular o posición cambia rápido. Los modelos la introducen con una derivada temporal (flujo óptico, looming) o con atención guiada por el movimiento.
- En nuestro modelo, la red recurrente tiene que calcular esa derivada desde la cercanía por sector. Además, el vecino solo puede **girar 8°/paso o acelerar 0,05**, y en los pilotos va casi siempre a velocidad máxima (0,99). Es decir, **el sobresalto de un vecino casi no cambia nada en la retina del observador.**

---

## 6. Factores que podrían faltarnos (resumen de lo leído)

| factor | lo que dice la literatura | ¿lo tenemos? |
|---|---|---|
| Tamaño del grupo | La oclusión crece con N; con ≲ 30 casi no hay enmascaramiento (Kunz y Hemelrijk); con 10 todos ven casi todo (Davidson) | 50 presas, pero en grupos flojos que se reducen por la depredación: régimen de poca oclusión |
| Densidad | Más densidad → menos vecinos visibles, menos detección propia y más transmisión social (Poel, Sosna, Herbert-Read) | Densidad 1,3–7 en las presas que usan al depredador: grupos flojos |
| Forma y orden del grupo | Los grupos alargados detectan más al frente; los desordenados ven más (Davidson, MacGregor) | No controlado |
| Campo visual | Pez real: 335° (Pita); modelos: 300° o 360° | **180°: el punto ciego domina** |
| Señal de sobresalto | Fast start de unas 2 veces la velocidad de crucero (Rosenthal, Herbert-Read) | Giro de 8° y aceleración de 0,05: señal débil |
| Ataque | Desde fuera del grupo hacia el centro (Klamser), embestida corta (Herbert-Read), en fila con varios depredadores (Handegard) | Perseguidor boids continuo, en toro, con arranque agrupado |
| Valor de reaccionar | Hace falta que la huida cambie el desenlace; la velocidad del depredador es de unas 2 veces la de la presa en Klamser | A 3× no paga; a 1,5× sí, en 3/10 réplicas |
| Ruido y falsas alarmas | Las falsas alarmas son frecuentes y costosas; la subcriticalidad es un compromiso (Poel, Gray y Webster, Kilpatrick) | Sin ruido sensorial ni costo de reaccionar |
| Costo de la información propia | La dependencia social evoluciona cuando informarse cuesta (Guttal y Couzin) | La información propia es gratuita |

---

## 7. Qué hace falta para que la oclusión cree dependencia social

Condiciones necesarias según la literatura leída (de más a menos establecida):

1. **Que detectar al depredador pague.** Si la defensa es solo la dilución y el agrupamiento, no hay nada que transmitir (Klamser: la captura depende sobre todo de la distancia entre presas; nuestro piloto 1). Hace falta una relación de velocidades y una geometría de ataque en que reaccionar antes cambie el desenlace (Herbert-Read; Treherne y Foster por fuentes secundarias).
2. **Que la oclusión sea la causa principal de "no ver".** Con un campo de 180°, el punto ciego trasero crea por sí solo una enorme fracción de "no veo al depredador", y la oclusión añade poco (Davidson: el ángulo ciego domina en grupos pequeños y la oclusión en grandes). Hace falta un campo realista (≈ 335°) o panorámico, y un grupo lo bastante grande y denso.
3. **Opacidad intermedia del grupo.** Si es casi transparente, todos ven al depredador; si es casi opaco, casi nadie lo ve y tampoco ve a los vecinos que lo ven (Poel: con la densidad hay menos enlaces). El régimen interesante es el de "opacidad marginal" (Pearce), que en 2D se controla con N·b/R.
4. **Un canal social saliente y rápido.** La respuesta del vecino debe ser visible (no ocluida), cercana y grande en la retina (Rosenthal), y producir un cambio brusco (sobresalto; Lemasson; looming en Dunn y Preuss). Si no, la ola es más lenta que el depredador.
5. **El ataque viene de fuera del grupo** (Klamser, Herbert-Read, Davidson). Así quedan presas "de borde" que ven y presas "de centro" ocluidas.
6. *(Probablemente necesaria para que el resultado sea robusto, aunque no para que aparezca)* **algo de costo o de ruido** en la detección propia o en reaccionar. Guttal y Couzin muestran que el costo de informarse produce especialistas sociales, y Poel y Gray y Webster que las falsas alarmas moldean cuánta información social conviene usar. Sin costo, la presa que ve al depredador nunca necesita a los vecinos, y eso está bien para nuestro contraste, pero el efecto puede ser pequeño.

---

## 8. Diagnóstico de nuestros pilotos

1. **Depredador de Olson (velocidad 3, giro 6°): la presa solo se agrupa y cortar las entradas del depredador no cambia nada.**
   - Con un depredador tres veces más rápido, reaccionar no saca a la presa de su alcance; lo único que reduce la captura es la estructura del grupo (dilución y egoísmo del rebaño). Es exactamente el resultado de Klamser y Romanczuk: la captura está dominada por la distancia entre presas.
   - Si la detección no tiene valor, tampoco lo tiene la detección social (condición 1). Es coherente con que las presas del paper 1 no huyan.
2. **Depredador muy ágil (36–45°): exterminio sin gradiente.** Ninguna información compensa. El valor de reaccionar es cero en ambos extremos de agilidad, por razones opuestas.
3. **Depredador lento (1,5×, 6°): en 3/10 réplicas la presa usa al depredador y gira hacia él para escapar por dentro de su curva.**
   - Es el primer régimen donde la información paga. La relación de velocidades queda cerca del 2× de Klamser.
   - La maniobra es relativa al grupo (desaparece sin congéneres), coherente con Herbert-Read: la respuesta útil es colectiva.
   - Que solo 3/10 la encuentren sugiere que el paisaje de aptitud es plano: la ganancia de usar al depredador es grande cuando se encuentra, pero la estrategia de agruparse ya da una aptitud parecida.
4. **La dependencia social para el depredador no visto aparece igual con oclusión que sin ella.**
   - Con 180° de campo, la mitad del entorno es invisible en las dos condiciones.
   - Además, con grupos flojos (densidad 1,3–7) y pocas presas restantes, la probabilidad de que un cuerpo tape al depredador es baja (Pearce: P_cielo ≈ exp(−N·b/R); Kunz y Hemelrijk: con ≲ 30 casi no hay enmascaramiento; Davidson: en grupos pequeños domina el ángulo ciego).
   - Así, la fracción de pasos "cerca y oculto" que se deben a oclusión es seguramente pequeña frente a "cerca y detrás". **El contraste oclusión frente a transparente con 180° casi no manipula nada.** Esto es una predicción comprobable: medir en `build/eval` qué fracción de los pasos "cerca sin verlo" se debe a la oclusión y cuál al campo visual.
   - El resultado en sí (el ángulo ciego basta para crear dependencia social) es coherente con la literatura y vale la pena reportarlo.
5. **16 ocultas peor que 8 en 1200 generaciones.**
   - No hay nada en la literatura específico. Lo esperable es que el doble de pesos con la misma mutación y las mismas generaciones vaya más lento.
   - Además, si la señal social es débil (§5), más capacidad no ayuda: el límite es la **saliencia de la señal**, no la red. Esto apoya invertir en el canal (sobresalto o derivada) antes que en neuronas.

---

## 9. Cambios de diseño recomendados (en orden de prioridad)

### 1. Campo visual realista o panorámico, con el contraste oclusión × transparente encima

- **Qué:** un parámetro para el semiángulo de visión de la presa `rays`. Probar 360° (contraste limpio) y 335° (25° ciegos, como el golden shiner), manteniendo 24 rayos o subiendo a unos 48 para conservar la resolución angular.
- **Justificación:** Pita et al. 2015 (335°); Davidson et al. 2021 (el ángulo ciego domina en grupos pequeños y la oclusión en grandes); Bastien y Romanczuk 2020 (360° sin ángulo ciego como caso base).
- **Predicción:** en transparente-360° la lesión `near1` no daña (nunca hay depredador cercano y oculto); en oclusión-360° sí, y el índice social es negativo solo con oclusión. Con 335° debe salir un efecto intermedio: el ángulo ciego residual da algo de dependencia en ambas condiciones.
- **Medición con lesiones:**
  - `ray_lesion_near=1` (cortar congéneres solo con el depredador cerca y oculto) frente a `ray_lesion_near=2` (solo cuando lo ve), en las dos condiciones de oclusión.
  - Índice social con `ray_lesion 2` para separar la memoria.
  - Reportar la **fracción de pasos cerca-y-oculto** por condición: en transparente-360° debe ser 0, lo que hace del contraste un control válido.
  - Control positivo: el depredador invisible para la focal y visible para las demás.

### 2. Subir la opacidad del grupo de forma controlada (dosis–respuesta)

- **Qué:** barrer el radio corporal de la presa (su ángulo subtendido asin(r/d)) o N (50 → 100–200), apuntando a una fracción de rayos ocluidos dentro del grupo de 0,3–0,6, es decir, "opacidad marginal".
- **Justificación:** Pearce et al. 2014 (P_cielo ≈ exp(−N·b/R) en 2D); Kunz y Hemelrijk 2012 (sin enmascaramiento por debajo de unos 30); Davidson et al. 2021 (la cobertura decae con N); Poel et al. 2022 (menos enlaces con más densidad).
- **Predicción:** con oclusión, el índice social y el daño de `near1` crecen con la opacidad; en transparente, al mismo radio o N, no cambian. Una **pendiente dosis–respuesta** que solo aparece con oclusión es el argumento causal más fuerte que podemos dar. Ojo: si la opacidad es excesiva (cerca de 1), la presa tampoco ve a los vecinos que ven al depredador, y el efecto debería volver a caer (U invertida).
- **Medición:** la misma lesión fina y la fracción de pasos cerca-y-oculto, ahora como covariable continua. Conviene medir la opacidad del grupo (fracción de rayos que tocan a un congénere) y regresar el índice social sobre ella, por condición.
- **Coste:** subir N encarece; cambiar el radio es más barato, pero también cambia la dilución. Por eso el control transparente al mismo radio es imprescindible.

### 3. Ataque desde fuera del grupo con una relación de velocidades donde reaccionar pague

- **Qué:**
  - El depredador aparece fuera del grupo, a una distancia mayor que el alcance de visión de la presa, y se dirige al centro de masas o a la presa más cercana del borde (como en Klamser).
  - Relación de velocidades de unas 1,5–2× (la región de nuestro piloto 4 y de Klamser).
  - Opcional: una **embestida** (aceleración corta al final, como el "stalk and lunge" de Herbert-Read) en lugar de una persecución continua.
- **Justificación:** Klamser y Romanczuk 2021 (depredador desde fuera a 2v; la evolución del acoplamiento social depende de cuánto vale huir); Herbert-Read et al. 2015 (ataque al frente; quien no está informado corre más riesgo en grupos densos); Davidson et al. 2021 (detección por posición).
- **Predicción:** aparecen sistemáticamente presas "de borde", que ven al depredador, y presas "de centro", ocluidas. Más réplicas (de 3/10 hacia arriba) usarán al depredador, porque la ventaja de reaccionar se concentra en los primeros pasos del ataque.
- **Medición:**
  - `ray_lesion 2` frente a intacta (¿usa al depredador?).
  - **Latencia de reacción en función de la posición** (borde o centro) y de la visibilidad, en oclusión y en transparente.
  - Velocidad de la ola de giro frente a la velocidad del depredador.
  - La lesión fina `near1` aplicada solo a las presas del centro.

### 4. Hacer saliente el sobresalto: acción de arranque rápido y/o canal de cambio por rayo

- **Qué:**
  - (a) Una acción de **fast start**: ráfaga de velocidad de unas 2× durante pocos pasos, con un costo (energía o un periodo refractario) para que no se use siempre.
  - (b) La variante ya propuesta en ESTADO.md §10: un canal Δ por rayo (cambio de cercanía respecto al paso anterior), que funciona como detector de looming o de movimiento.
- **Justificación:** Rosenthal et al. 2015 (los fast starts, a unas 2 veces la velocidad de nado, propagan la ola; la respuesta depende de la distancia y del tamaño angular); Herbert-Read et al. 2015 (un 8 % sale disparado en el primer segundo); Lemasson et al. 2013 (la atención al movimiento convierte al sobresaltado en nodo de información); Dunn et al. 2016 y Preuss et al. 2006 (umbral de tamaño angular y looming); Bastien y Romanczuk 2020 y Castro et al. 2024 (derivadas temporales).
- **Predicción:** la señal social se vuelve aprendible más a menudo y más rápido, y la ola de reacción viaja más rápido que el depredador. Con el canal Δ, la red de 8 ocultas no tiene que inventar la derivada.
- **Medición:**
  - Lesionar **solo el canal Δ de congéneres**, o solo el de depredador, y comparar con la lesión de cercanía. Si la dependencia social pasa por el Δ de congéneres, cortarlo debe reproducir el daño de `near1`.
  - Para la acción de sobresalto: medir cascadas (cuántas presas disparan tras la primera y a qué distancia) y su tamaño por condición de oclusión.
  - Importante: el canal Δ y la acción deben estar **igual** en oclusión y en transparente, para que no se confundan con el factor.

### 5. (Secundario) Ruido en la detección propia o costo de reaccionar

- **Qué:** ruido en las entradas de depredador (falsos positivos y negativos) y/o costo de los arranques. Es un factor que conviene tener listo, no el primero en probar.
- **Justificación:** Poel et al. 2022 (compromiso sensibilidad–falsas alarmas; dos óptimos de densidad); Gray y Webster 2023; Kilpatrick 2026 (preprint); Guttal y Couzin 2010 (el costo de informarse hace evolucionar dependientes sociales).
- **Predicción:** con ruido, integrar a varios vecinos vale más que la propia lectura ruidosa, de modo que la dependencia social crece incluso en presas que ven al depredador. Esto **confunde** el contraste de oclusión, así que hay que usarlo como factor cruzado, no como fondo.
- **Medición:** `near2` (cortar congéneres cuando sí lo ve) debería empezar a dañar con ruido. La tasa de falsas alarmas (arranques sin depredador cerca) es la métrica nueva.

**Notas de diseño estadístico:** con 3/10 réplicas que usan al depredador, se necesitan al menos 20–30 por condición para comparar frecuencias. Conviene fijar de antemano la métrica principal: el índice social de la lesión fina en presas que usan al depredador, más la fracción de pasos cerca-y-oculto como verificación de la manipulación. Todas las funciones nuevas van detrás de un parámetro apagado por defecto, según las reglas del proyecto.

---

## 10. Novedad

**Ya publicado:**
- La oclusión determina quién ve a quién y cómo se propagan los sobresaltos en cardúmenes reales (Strandburg-Peshkin 2013; Rosenthal 2015; Sosna 2019; Poel 2022; Davidson 2021).
- La oclusión y el campo visual cambian la eficiencia del uso de información social, en modelos no evolutivos (Mezey et al. 2024, forrajeo; Bastien y Romanczuk 2020; Kunz y Hemelrijk 2012; Pearce 2014).
- La dependencia social evoluciona por costo de información (Guttal y Couzin 2010), en seguimiento de recursos (Hein et al. 2015) o en evasión con detección limitada a vecinos de Voronoi (Klamser y Romanczuk 2021).
- Hay vigilancia colectiva evolucionada con transmisión impuesta (Olson et al. 2015) y enjambre evolucionado dependiente de señales (Witkowski e Ikegami 2016).

**No encontrado:** un modelo evolutivo con agentes de percepción visual de bajo nivel (sin rumbo de vecinos impuesto) donde la **oclusión se manipule como factor experimental** y se muestre con lesiones que **causa** la dependencia de la información social para detectar al depredador. Klamser y Romanczuk es lo más cercano: incluye oclusión implícita y evolución del acoplamiento social, pero no hay contraste con y sin oclusión, el fenotipo es un parámetro y no una red, y no hay lesiones.

**Hallazgo secundario reportable:** que el **ángulo ciego basta** para crear dependencia social (nuestro resultado 4). No encontré ningún modelo evolutivo que lo muestre. Encaja con Davidson et al. (el ángulo ciego domina la cobertura en grupos pequeños) y podría ser parte del mensaje: "la dependencia social evoluciona dondequiera que haya puntos ciegos; la oclusión es una fuente que escala con el tamaño del grupo".

**Búsquedas hechas (2026-12-08):**
- **Buscador web general** (equivalente parcial a Google Scholar; **no tuve acceso directo a Google Scholar ni a Web of Science**):
  - "evolved neural network prey agents visual occlusion social information predator detection evolutionary simulation";
  - "occlusion evolution social information OR collective vigilance agent-based model predator detection evolve dependence on neighbours";
  - "evolution of social information use predator escape evolving agents blind angle OR field of view collective escape simulation";
  - "ALIFE conference evolved prey ray-casting vision occlusion predator neuroevolution swarm information transfer";
  - "Google Scholar occlusion evolution social information predator detection model groups dependence on social information evolve";
  - "model blind angle fish school information transfer rear predator attack from behind";
  - más búsquedas por título de cada pista.
- **API de arXiv** (título y resumen):
  - `occlusion AND prey` → 0 resultados; `occlusion AND predator` → 0;
  - `abs:"social information" AND abs:predator` → 2, ninguno pertinente;
  - `abs:occlusion AND abs:flock` → 5, todos de visión por computadora;
  - `abs:"escape waves"` → Herbert-Read 2015 y Poel 2021;
  - `abs:vigilance AND abs:evolution` → solo Olson et al. 2015 es pertinente;
  - `abs:startle AND abs:collective` → Wu, Zheng y Romanczuk 2024 ([arXiv:2408.05096](https://arxiv.org/abs/2408.05096): cascadas con red adaptativa, sin oclusión) y Herbert-Read 2015;
  - `abs:"collective detection"` → nada pertinente.
- **Europe PMC** (búsqueda por título y DOI): usado para verificar resúmenes y textos completos.
- **bioRxiv:** solo vía buscador (Davidson 2021, Bastien 2019); la web de bioRxiv devolvió 403.
- **Actas de ALIFE (MIT Press Direct):** solo vía buscador. Aparecieron Olson et al. 2016 (ALIFE, coevolución de visión del depredador) y la coevolución de camuflaje (ISAL 2023), ninguno con oclusión × información social. Ivanov y Palamas 2022 ([arXiv:2209.06338](https://arxiv.org/abs/2209.06338), aprendizaje por refuerzo, confusión) modela la observación local frente a global, no la oclusión. **No revisé las actas a mano.**
- **Antes de afirmar novedad en el manuscrito** falta: Google Scholar y Web of Science directos con "occlusion" + "evolution" + "predator", las citas hacia Klamser y Romanczuk 2021 y hacia Davidson et al. 2021 (quién los cita), y las actas de ALIFE y GECCO 2020–2026.

---

## 11. Lo que no pude verificar

- **Treherne y Foster 1981:** solo la cita; el contenido (la ola más rápida que el depredador) viene de fuentes secundarias.
- **Lima 1995:** solo la cita.
- **Marras y Domenici 2012** (arenque): revista y coautores sin confirmar.
- **"Monk et al."** y **"Kaiser"**: no encontré trabajos que encajen.
- **Pearce et al. 2014:** volumen y páginas no comprobados (sí el DOI y el texto de arXiv).
- **Castro et al. 2024:** volumen no comprobado.
- **Gray y Webster 2023:** DOI no comprobado.
- **Kunz y Hemelrijk 2012:** solo el resumen.
- **Klamser y Romanczuk 2021:** se leyeron los primeros 100 000 caracteres del texto; el resto (métodos finales y suplemento) no.
- No accedí a Google Scholar ni a Web of Science (ver §10).
