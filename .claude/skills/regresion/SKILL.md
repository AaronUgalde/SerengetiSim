---
name: regresion
description: Comprueba bit a bit que un cambio en src/ no altera ninguna corrida existente, comparando el árbol de trabajo contra un commit en 11 configuraciones cortas. Úsala antes de hacer commit de cualquier cambio al motor (src/), al agregar un parámetro o un controlador, o cuando el usuario pida verificar la reproducibilidad.
---

# Regresión bit a bit

**Regla del proyecto:** toda función nueva va detrás de un parámetro apagado por defecto. Con el parámetro apagado, el motor debe producir **exactamente** los mismos bits que antes.

## Correr

```bash
TMPDIR=<scratchpad> scripts/regresion.sh          # contra HEAD
TMPDIR=<scratchpad> scripts/regresion.sh <commit> # contra otro commit
```

**Qué hace el script:**

1. Crea un `git worktree` temporal del commit de referencia.
2. Compila el viejo y el nuevo en `$TMPDIR` con `clang++` directo. No toca `build/`, así que es seguro aunque haya corridas locales.
3. Corre las 11 configuraciones con `--gens 6 --pop 12 --seed 3`, en paralelo.
4. Compara con `cmp`:
   - `olson.csv`, solo en las columnas que ya tenía el viejo (las columnas nuevas al final se permiten);
   - `best_prey.txt`;
   - `best_pred.txt`.
5. Imprime `11/11 idénticas` y sale con código 0, o marca `DISTINTA` y sale con 1.

**Configuraciones cubiertas:**

- retina con y sin confusión;
- neural contra depredador boids;
- todo boids;
- `prey_accel` y `prey_stop`;
- depredador exacto con `pred_const`;
- depredador fijo de 24°;
- paredes;
- depredador neural con retina;
- 3 depredadores lentos.

## Si sale DISTINTA

1. **Lo habitual:** el código nuevo consume números aleatorios, cambia el orden de una suma en punto flotante o reordena operaciones aun con el parámetro apagado.
   - Vigila los `if (P.nuevo)` que no envuelven todo.
   - Vigila los `rng` llamados fuera del `if`.
   - Vigila las inicializaciones que cambian valores por defecto.
2. **Compara los archivos:** `diff "$TMPDIR"/swarm_regresion_*/viejo/<i>/olson.csv .../nuevo/<i>/olson.csv | head`. Si diverge desde la generación 0, el cambio afecta la inicialización.
3. **Arreglarlo es obligatorio.** No hagas commit con una regresión rota sin que el usuario lo apruebe explícitamente.

## Agregar configuraciones

Si el cambio introduce un modo nuevo (por ejemplo `controller=rays`):

- **Para probar que el modo funciona:** córrelo aparte unas generaciones. No se compara contra el commit viejo, porque ahí no existe.
- **Para cubrirlo en adelante:** una vez en `main`, agrégalo al arreglo `CFGS` de `scripts/regresion.sh`, y así lo protege la siguiente regresión.

## Recordatorios

- **La igualdad bit a bit solo vale en la misma máquina,** porque la libm cambia entre Mac, Linux de GitHub y WASM.
- **Si cambias `wasm_api.cpp`,** recompila con `make wasm` y prueba el visor.
- **Anota en el mensaje de commit:** "regresión 11/11 idéntica".
