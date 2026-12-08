# Aprendizaje

Bitácora de lo que el usuario va aprendiendo con la skill `tutor`. Cada sesión agrega una entrada. El estado por tema se actualiza al final.

## Estado por tema

| tema | estado | notas |
|---|---|---|
| Algoritmo genético (ruleta, clones, aptitud de grupo) | por ver | |
| Coevolución | por ver | |
| Redes recurrentes pequeñas | por ver | |
| Confusión vs dilución vs muchos ojos | por ver | |
| Maniobrabilidad e información del depredador | por ver | |
| Estadística de proporciones (Wilson, Fisher, permutaciones, logística) | por ver | |
| Diseño experimental (control positivo, lesión, factorial) | en curso | ya se explicaron rayos, `ray_pred_range` y lesión (2026-12-08) |
| Simulación determinista y regresión | por ver | |
| Oclusión, ángulo subtendido y *ray casting* | en curso | se vio con un widget interactivo (2026-12-08) |

Estados: por ver · en curso · claro · flojo (repasar).

## Sesiones

### 2026-12-08: rayos, control positivo y lesión (antes de existir la skill)

- **Visto:**
  - cada rayo reporta la distancia y el tipo del objeto más cercano en su sector, y la red recurrente infiere el movimiento;
  - `ray_pred_range` es un control positivo: si la presa casi no ve al depredador, avisarse entre vecinos debería valer mucho;
  - una lesión apaga a propósito un grupo de entradas para medir cuánto dependía el cerebro de ellas.
- **Por comprobar:** aún no hubo preguntas de comprobación.
