# Prompt para un agente de investigación: oclusión visual e información social sobre el depredador

> Úsalo tal cual con un agente que pueda buscar en la web y leer artículos (por ejemplo, la skill `deep-research`).
> Escrito el 2026-12-08 por la sesión Motor, tras los pilotos 1–5 de `oclusion_piloto*` y la lesión fina.

---

## Contexto (léelo entero antes de buscar)

Trabajo en un simulador evolutivo de presa–depredador que extiende a Olson et al. (2013, 2016). Las presas tienen una red neuronal recurrente pequeña (8 ocultas) que evoluciona por algoritmo genético; el depredador es un perseguidor fijo (boids), sin regla de confusión. Mundo toroidal, 50 presas, arranque agrupado.

**Pregunta del paper 2:** ¿puede la **oclusión visual** (los cuerpos de los congéneres tapan la vista) crear, por sí sola, una **dependencia evolucionada de la información social** para detectar al depredador? Es decir: que la presa que no ve al depredador reaccione porque ve reaccionar a sus vecinos (transmisión de información tipo "ola de Trafalgar" o cascada de sobresalto), y que eso evolucione **porque** hay oclusión.

**Percepción de la presa ("rays"):** 24 sectores sobre 180° de campo visual. Por sector recibe la cercanía (1 − d/R) del congénere y del depredador más próximos, ocupando los sectores que cubre su ángulo subtendido asin(r/d). Con oclusión, cada sector solo reporta el objeto más cercano. Nada de rumbo ni velocidad de los vecinos: la red debe inferir el movimiento de la secuencia de distancias. La presa gira (8°/paso) y acelera/frena.

**Lo que encontramos hasta ahora (pilotos locales, n pequeño):**
1. Con el depredador de Olson (velocidad 3 frente a 1 de la presa, giro 6°), la presa sobrevive solo **agrupándose**: cortar las entradas del depredador no cambia nada. Detectar al depredador no paga, así que no hay nada que transmitir socialmente. Lo mismo vimos en las presas del paper 1: no huyen del depredador.
2. Con el depredador más ágil (36°–45°) la presa queda casi exterminada: no hay gradiente.
3. Con un depredador más lento (velocidad 1,5, giro 6°), en 3/10 réplicas la presa sí usa al depredador: forma grupos flojos y gira **hacia** él para escaparse por dentro de su curva (parecido al "efecto fuente").
4. Una lesión fina (cortar las entradas de congéneres **solo** cuando el depredador está cerca y oculto) muestra que esas presas **sí dependen de sus vecinos** para el depredador que no ven… pero **igual con oclusión que sin ella**. Sin oclusión, "no verlo" ocurre porque el depredador está detrás, fuera de los 180°: el **punto ciego trasero ya basta** para crear dependencia social.
5. Una red de 16 ocultas evoluciona peor que una de 8 en 1200 generaciones.

**Nuestra hipótesis de trabajo:** la oclusión es la clave, pero la estamos aplicando mal o en el régimen equivocado. Candidatos: campo visual de 360° (para que la oclusión sea la única fuente de puntos ciegos), grupos más densos o más grandes, otra geometría de ataque, otra forma de percibir (detección de movimiento o de objetos que se acercan), costo de vigilancia, ruido sensorial, etc.

## Qué quiero que investigues

Los autores y años que aparecen abajo son **pistas de memoria, sin verificar**: compruébalos, corrígelos o descártalos. Busca y **lee** (no cites de memoria) literatura empírica y de modelado sobre estos ejes. Para cada uno, dime qué se sabe, qué condiciones hacen falta y qué implica para nuestro diseño.

1. **Redes visuales y oclusión en grupos reales.** Strandburg-Peshkin et al. 2013 (PNAS, redes visuales en cardúmenes), Rosenthal, Twomey, Hartnett, Wu y Couzin 2015 (PNAS, cascadas de sobresalto), Davidson et al. 2021, Poel et al. 2022 (criticalidad en cardúmenes de molly sulfurosa), Lemasson et al. ¿Cómo se mide quién ve a quién? ¿Qué fracción del grupo no ve al depredador? ¿Cómo depende de la densidad, el tamaño del grupo y la forma?
2. **Modelos de enjambre basados solo en visión y con oclusión.** Bastien y Romanczuk 2020 (Science Advances), Pearce et al. 2014 (PNAS, oclusión y densidad en bandadas de estorninos), Kunz y Hemelrijk, Collignon et al. ¿Qué parámetros de visión (campo, resolución, alcance) cambian la dependencia de los vecinos?
3. **Transferencia de información sobre el depredador y la "ola de Trafalgar".** Treherne y Foster 1981, Couzin 2005/2009 (liderazgo e información), Handegard et al. 2012, Herbert-Read et al. 2015, Sosna et al. 2019 (redes de sobresalto). ¿Bajo qué condiciones es más rápida la información social que la detección propia? ¿Cuánto vale reaccionar a tiempo?
4. **Evolución de la vigilancia y uso de información social.** Efecto de los muchos ojos, compromiso vigilancia–alimentación, falsas alarmas (Lima, Beauchamp, Proctor et al.), y **modelos evolutivos** donde la dependencia social *evoluciona* (Hein et al. 2015 PNAS sobre información colectiva; Olson et al.; Monk et al.; Wood y Ackland; Kaiser / Ioannou; trabajos de ALIFE/GECCO con agentes visuales y oclusión). ¿Alguien ha mostrado que la oclusión **cause** la evolución de la dependencia social? Esto define nuestra novedad.
5. **Cómo detectan las presas al depredador.** Detección de objetos que se acercan (looming), flujo óptico, umbrales de sobresalto en peces (célula de Mauthner), punto ciego y campos visuales reales de peces y aves. ¿Qué entrada mínima de bajo nivel usan los modelos para que la reacción a un vecino que se sobresalta sea aprendible?
6. **Factores que podrían faltarnos:** tamaño del grupo, densidad, forma del grupo, ruido sensorial, costo de energía o de vigilancia, tiempo de reacción, latencia, depredador que ataca desde fuera o desde atrás, múltiples depredadores, emboscada frente a persecución, y si la información social es "barata" (sin costo) o "cara".

## Qué necesito de vuelta

- **Un informe en español** (`research_notes/informacion_social_oclusion.md`) con:
  - por eje, 3–8 trabajos clave **verificados**: cita completa, enlace (DOI o arXiv) y 2–4 líneas de qué hicieron y qué encontraron, con el número o condición relevante;
  - una sección **"Qué hace falta para que la oclusión cree dependencia social"**: condiciones necesarias según la literatura (densidad, campo visual, tamaño del grupo, valor de la detección temprana, tipo de ataque…);
  - una sección **"Diagnóstico de nuestros pilotos"**: por qué, a la luz de lo leído, obtuvimos los resultados 1–5 de arriba;
  - **3–5 cambios de diseño concretos y priorizados** para nuestro simulador, cada uno con su justificación bibliográfica, lo que predice y cómo medirlo con lesiones (el control correcto para cada uno);
  - una sección **"Novedad"**: qué está publicado y qué no, con las búsquedas que hiciste (términos y bases: Google Scholar, Web of Science, arXiv, bioRxiv, actas de ALIFE).
- Marca explícitamente lo que **no pudiste verificar** (sin acceso al texto completo, cita dudosa). No inventes referencias ni números; si dudas de un año o de un autor, dilo.
- No modifiques código del proyecto. Si encuentras algo que confirma o corrige `LITERATURA.md`, propón el cambio en el informe en vez de editarlo.
