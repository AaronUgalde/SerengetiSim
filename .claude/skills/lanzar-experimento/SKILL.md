---
name: lanzar-experimento
description: Valida un diseño JSON de experiments/ y lo lanza en GitHub Actions (workflow olson.yml). Úsala cuando el usuario quiera correr, lanzar o mandar un experimento, agregar réplicas o dejar algo corriendo en la noche.
---

# Lanzar un experimento en GitHub Actions

Todo se corre en GitHub; ia-lab está apagada y queda solo de respaldo. Lanzar gasta horas de cómputo, así que **confirma con el usuario** el diseño, el número de trabajos y el tiempo estimado antes del `gh workflow run`, salvo que ya lo haya aprobado en esta conversación.

## 1. Diseño

`experiments/<nombre>.json`:

```json
{"name": "...", "_nota": "pregunta, diseño y medida, en español",
 "config": "configs/olson.cfg", "replicates": 20, "gens": 1200, "pop": 60,
 "first_seed": 1,
 "conditions": {"cond_a": {"set": {"controller": "retina", "confusion": 1}}}}
```

- No hay sección `base`: cada condición lleva su `set` completo.
- **Réplicas extra:** usa el mismo `name` y un `first_seed` nuevo. Caen en la misma carpeta y no pisan semillas existentes.
- **Comprueba cada parámetro de `set`.** Debe existir en `src/params.cpp` (`grep -n "R(<param>)" src/params.cpp`); un nombre mal escrito se ignora en silencio. Convierte los ángulos a radianes: 3° = 0.05236, 24° = 0.418879.
- **Si el diseño usa un parámetro nuevo del motor,** primero haz commit del motor con su regresión (skill `regresion`), o los trabajos de GitHub correrán el código viejo.

## 2. Validar y contar trabajos

```bash
python3 -c "import json,sys; d=json.load(open(sys.argv[1])); print(d['name'], len(d['conditions']), 'condiciones ×', d['replicates'], 'réplicas')" experiments/<nombre>.json
python3 scripts/gh_matrix.py experiments/<nombre>.json 4 | python3 -c "import json,sys; print(len(json.load(sys.stdin)['include']), 'trabajos')"
```

Para una prueba local de humo (unos segundos), corre una condición con pocas generaciones en otra ruta:

```bash
build/olson --config configs/olson.cfg --gens 3 --pop 8 --seed 1 --out "$TMPDIR/humo" --set controller=... --set ...
```

**Estimación de tiempo:**

- Un trabajo de 4 semillas, 1200 generaciones y población 60 tarda unas 2–2,5 h; el tiempo escala con las generaciones.
- Hay **20 trabajos a la vez por cuenta**, compartidos con otras corridas en curso (`gh run list --workflow olson.yml --status in_progress`), y la cola no es FIFO entre corridas.
- Tiempo total ≈ ⌈trabajos / 20⌉ × duración de un trabajo.
- Arriba de ~320 min por etapa, el workflow encadena etapas solo, con checkpoint bit a bit.

## 3. Commit, push y lanzar

```bash
git add experiments/<nombre>.json && git commit -m "Diseño <nombre>: <qué pregunta>" && git push
gh workflow run olson.yml -f designs=experiments/<nombre>.json -f seeds_per_job=4
gh run list --workflow olson.yml --limit 3 --json databaseId,displayTitle,status,createdAt
```

- Sin atribución en el commit.
- Varios diseños se lanzan juntos separándolos con comas en `designs`.
- `-f gens=N` sobrescribe las generaciones.

## 4. Dejar constancia

Anota en **ESTADO.md §9** ("En curso") y en **RESULTADOS.md** ("En curso"):

- id y enlace (`https://github.com/AaronUgalde/SwarmConfusion/actions/runs/<id>`);
- diseño, condiciones, réplicas y trabajos;
- hora UTC de lanzamiento y estimación de fin.

Haz commit y push de ese cambio.

**Vigilar:**

```bash
gh run view <id> --json status,jobs -q '.status, ([.jobs[].status] | group_by(.) | map({(.[0]): length}) | add)'
```

No uses `gh run watch`: se corta.
