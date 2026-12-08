---
name: genomas-visor
description: Elige genomas representativos (mediana de las réplicas con y sin enjambre) de un experimento, los copia a viewer/genomes, los agrega al catálogo del visor y audita que el navegador coincida con el binario nativo. Úsala cuando el usuario quiera ver resultados nuevos en el visor o la UI.
---

# Llevar genomas al visor

**Visor:** `viewer/index.html` (un solo archivo) más `viewer/genomes/`. Se sirve con `make serve` o con la launch config `swarmconfusion-viewer`, en http://localhost:8790.

## 1. Elegir genomas representativos

Nunca elijas el "mejor" genoma: elige el **típico**.

```bash
make build/eval      # solo si no hay corridas locales usando build/ (si las hay, compila en otra ruta)
python3 scripts/elegir_genomas.py experiments/<diseño>.json [cond ...] --reps 20 --json $TMPDIR/picks.json
```

**Qué hace el script:**

- evalúa el par `best_prey`/`best_pred` de cada semilla con `build/eval` (20 partidas, con los parámetros de la condición);
- separa las réplicas en enjambre (densidad ≥ 5) y no enjambre;
- propone la mediana de cada grupo.

**Cómo mostrarlos en el visor:**

- el **primero** es el del grupo mayoritario;
- el del grupo minoritario va como variante `_alt`, si existe y aporta.

## 2. Copiar

Nombres: `viewer/genomes/<clave>_prey.txt` y `<clave>_pred.txt`.

- **Prefijos usados:** `rnbar_` (barrido), `rn2013_`, `rn2016_`, `rnstop_`, `retina*`.
- **Elige un prefijo nuevo y corto** por experimento, en minúsculas y sin acentos.

```bash
cp runs/<nombre>/<cond>/seedN/best_prey.txt viewer/genomes/<clave>_prey.txt
cp runs/<nombre>/<cond>/seedN/best_pred.txt viewer/genomes/<clave>_pred.txt
```

## 3. Catálogo

Hay dos casos:

- **Experimento nuevo:** agrega una entrada a `EXPERIMENTS` en `viewer/index.html`:
  - `id`, `titulo`, `pregunta` y `montaje`;
  - `params`: los parámetros comunes del `set`, por ejemplo `RET`;
  - `variantes`, cada una con:
    - `g` (clave del genoma);
    - `conf`;
    - `nombre`;
    - `resultado`: k/n enjambres o una descripción;
    - `dens`: la densidad nativa de `build/eval`.

  Mira cómo están `olson2013` o `stop`.
- **Celdas del barrido:** actualiza `viewer/genomes/barrido.json`. Cada celda lleva `info`, `giro`, `confusion`, `n`, `enjambres`, `densidad`, `params` y `variantes: [{genoma, tipo, densidad, supervivientes, semilla}]`, con la mayoritaria primero.

**Reglas del catálogo:**

- **Etiquetas honestas:** "enjambre" solo si la densidad nativa es ≥ 5; si queda entre 2 y 5, "agrupamiento débil".
- **Redes nuevas:** si la arquitectura es nueva (por ejemplo `controller=rays`), el visor no la reconoce. Hay que:
  - agregar su forma a `LAYOUTS` (se distingue por el número de pesos);
  - enseñar a dibujar sus entradas;
  - exportar lo que haga falta en `src/wasm_api.cpp` y correr `make wasm`.

  Eso es trabajo de la sesión del visor: avisa al usuario.

## 4. Auditar navegador vs nativo

Las libm difieren, así que no se espera igualdad por partida, sino **medias compatibles en 20 partidas**.

1. Abre el visor con preview_start `swarmconfusion-viewer` y carga cada variante nueva.
2. En la consola del visor, corre 20 partidas con los mismos parámetros y compara la densidad media y los supervivientes con los de `build/eval`. La auditoría anterior se hizo así, con los 75 pares sin discrepancias.
3. Revisa a ojo:
   - que el panel "Configuración en uso" muestre los parámetros correctos;
   - que el campo de visión de la presa y del depredador corresponda al controlador (por ejemplo, un depredador exacto no dibuja sectores de retina).

## 5. Cerrar

- **Recarga sin caché** (Cmd+Shift+R) si el visor no toma los cambios.
- **Toma una captura** como prueba para el usuario.
- **Commit y push** sin atribución: genomas, `barrido.json` e `index.html`. Ni `sim.js` ni `sim.wasm` van en git.
- **Anota en ESTADO.md** (descripción del visor) qué experimentos muestra.
