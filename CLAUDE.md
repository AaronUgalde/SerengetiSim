# SwarmConfusion: instrucciones para Claude

Simulador en C++17 de coevolución presa–depredador, que replica y extiende a Olson et al. (2013, 2016). Hay dos papers:

- **Paper 1:** ¿hace falta la confusión para que evolucione el enjambre? Depende de la información y del giro del depredador.
- **Paper 2:** ¿puede la oclusión visual crear, por sí sola, dependencia de la información social para detectar al depredador?

## Antes de cualquier cosa

1. **Lee `ESTADO.md`:** estado actual, comandos, trampas (§8) y plan (§9–10). `RESULTADOS.md` es la bitácora de experimentos y `LITERATURA.md` la literatura verificada.
2. **Los .md son la memoria compartida entre sesiones.** Al terminar algo que cambie el estado (un experimento lanzado o descargado, un resultado, una decisión), actualiza ESTADO.md y RESULTADOS.md con fecha e ids de corrida. Lo que no quede ahí se pierde.

## Reglas

- **Todo en español:** conversación, documentos, comentarios, visor y mensajes de commit.
- **Commits sin atribución:** nunca agregues `Co-Authored-By`, "Generated with" ni nada parecido, en commits ni en PRs.
- **El usuario aprueba los pasos grandes** (lanzar experimentos largos, cambiar el diseño, gastar horas de cómputo). Una vez aprobados, haz commit y push a `main` tras revisar.
- **Reproducibilidad:**
  - toda función nueva del motor va detrás de un parámetro apagado por defecto;
  - antes del commit corre `scripts/regresion.sh` (skill `regresion`), que debe dar 11/11 idénticas.
- **Python solo con la biblioteca estándar**, sin numpy, pandas ni scipy. Las estadísticas se escriben a mano.
- **No recompiles `build/olson` mientras haya corridas locales** con ese binario (`pgrep -fl build/olson`). Para probar, compila en otra ruta.

## Trampas

- **zsh no separa `$VAR` en palabras.** Las listas de argumentos van con `${=VAR}`, en arreglos o dentro de `bash -c`. Tampoco existe `time` como prefijo dentro de `;` compuestos: usa `/usr/bin/time`.
- **`make` a veces no recompila.** Ante la duda: `touch src/*.cpp`, o comprueba con `strings build/olson | grep <parámetro nuevo>`.
- **Los bits dependen de la plataforma:** Mac, Linux de GitHub y el navegador (WASM) usan libm distintas. La igualdad bit a bit solo se exige en la misma máquina; entre plataformas se compara estadísticamente.
- **El visor reconoce la red por el número de pesos** (`LAYOUTS` en `viewer/index.html`). Una arquitectura nueva hay que agregarla ahí.

## Skills del proyecto (`.claude/skills/`)

| skill | para qué |
|---|---|
| `lanzar-experimento` | validar un diseño JSON y lanzarlo en GitHub Actions |
| `bajar-resultados` | descargar una corrida, fusionarla en `runs/` sin pisar y tabular |
| `regresion` | comprobar bit a bit que un cambio al motor no altera nada |
| `genomas-visor` | elegir genomas representativos y cargarlos al visor |
| `tutor` | explicar conceptos al usuario y registrar su avance en `APRENDIZAJE.md` |

## Sesiones sugeridas por frente

Conviene una sesión por frente para que el contexto no se llene de cosas ajenas. Cada sesión empieza leyendo ESTADO.md y termina actualizándolo.

| sesión | qué hace |
|---|---|
| **Experimentos** | lanzar, vigilar y bajar corridas; tablas de enjambres |
| **Motor** | cambios en `src/` con su parámetro y regresión |
| **Visor** | `viewer/index.html`, genomas y auditoría navegador vs nativo |
| **Análisis y escritura** | estadísticas, figuras y texto de los papers |
| **Tutor** | aprender conceptos; no toca código |
