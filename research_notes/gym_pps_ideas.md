# Ideas de Gym-PPS (Li, Li y Zhao 2023, NJP 25:092001) para el paper 2

Fuente: paper (iopscience 10.1088/1367-2630/acf33a) y código `github.com/WindyLab/Gym-PPS` (`gym/envs/pps/pps.py`, `putils/param.py`), leídos el 2026-12-09.

## Qué hace su modelo (del código)

- **Dinámica por fuerzas (modo `Polar`).** La acción es [giro, empuje]. El rumbo cambia al instante (`theta += a0`, máx. 0,5 rad por paso), pero la **velocidad** tiene inercia: `F = empuje·rumbo + contactos − c_aero·v`, `v += F/m·dt`, con `c_aero = 2`, `dt = 0,1` y velocidad tope 0,5. La constante de tiempo es m/c_aero, así que un agente puede apuntar a otro lado y seguir derrapando en la dirección vieja.
- **El depredador es más pesado y más grande** (`m_p = 3`, `m_e = 1`; radio 0,06 frente a 0,035): tarda 3 veces más en cambiar de velocidad. Es por defecto, no un experimento.
- **Cuerpos blandos:** los choques empujan (resorte `k_ball = 50`). La captura es el contacto.
- **Percepción topológica y métrica, sin oclusión, a 360°:** cada presa ve a los 2 depredadores y las 5 presas más cercanas dentro de un radio (por defecto todo el mundo), con **posición relativa y rumbo** de cada uno.
- **Costo de moverse:** la recompensa de la presa resta 0,1·|giro| + 0,01·|empuje| (`penalize_control_effort`).
- **Energía:** la rapidez gasta energía y estar quieto la repone (+0,1 por paso con rapidez < 0,01); sin energía el agente se detiene. Con el tope de 1000 casi nunca se agota en episodios de 100 pasos.
- 3 depredadores, 10 presas al entrenar (50 al probar), política compartida por especie (MADDPG), recompensa individual (−1 por captura).

## Por qué ahí tampoco hay información social

La presa ve a los depredadores en todo el mundo, sin oclusión ni ruido. Nunca necesita a un vecino para saber dónde está el depredador. Es el mismo diagnóstico que nuestros pilotos: mientras ver al depredador sea gratis y casi siempre posible, el aviso social no vale nada.

## Ideas para nosotros, en orden de prioridad

1. **Ver el movimiento de los vecinos, no solo su distancia.** Ellos dan el rumbo de cada vecino. Nuestros rayos dan la cercanía (y con `ray_delta`, su cambio, que es solo la componente radial). Un vecino que da media vuelta sin acercarse ni alejarse es casi invisible para nuestra presa. Para que un sobresalto se propague (efecto Trafalgar), la presa tiene que ver que el vecino se movió. Propuesta: `ray_vel`, por sector el rumbo relativo (cos, sin) o la velocidad tangencial del congénere más cercano.
2. **Costo de moverse en el fitness.** Ellos penalizan el giro y el empuje. Con costo, la presa deja de ir siempre a tope, y enterarse antes (por los vecinos) vale para acelerar a tiempo. Propuesta: `prey_speed_cost` (y quizá `prey_turn_cost`).
3. **Inercia de la velocidad (derrape), no solo del giro.** Su depredador pesado puede girar, pero su velocidad tarda en seguir el rumbo: se pasa de largo. Nuestro `pred_mass` retrasa la tasa de giro. El derrape es más físico y premia el quiebre de último momento de la presa. Alternativa a `pred_mass`.
4. **Depredador más pesado y más grande que la presa** (3:1 en masa). Confirma la idea de masa asimétrica (`oclusion_masa_asim`). Un depredador más grande también tapa más y es más fácil de ver, lo que juega en contra de la oclusión.
5. **Varios depredadores** (ellos usan 3). Más ataques desde direcciones distintas, más ocasiones de que uno quede tapado por el grupo.
6. **Percepción limitada a k vecinos** (atención limitada). Con pocas ranuras para depredadores y congéneres, la presa no puede vigilar todo; no es oclusión pero crea dependencia de lo que hacen los demás.
7. **Energía que se agota y se repone en reposo.** Versión más fuerte del costo: obliga a descansar y a decidir cuándo huir. Más complejo; después de 2.
