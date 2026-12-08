---
name: bajar-resultados
description: Descarga los resultados de una corrida de GitHub Actions (artefacto "resultados"), los fusiona en runs/ sin pisar nada, saca la tabla de enjambres y actualiza RESULTADOS.md y ESTADO.md. Úsala cuando una corrida termine o el usuario pida bajar, descargar o revisar resultados.
---

# Bajar y fusionar resultados

## 1. ¿Terminó?

```bash
gh run list --workflow olson.yml --limit 10 --json databaseId,displayTitle,status,conclusion,createdAt
gh run view <id> --json status,conclusion,jobs -q '.status, .conclusion, ([.jobs[].conclusion] | group_by(.) | map({(.[0]|tostring): length}) | add)'
```

- **Corridas por etapas:** el título dice "etapa N". Cada etapa relanza el workflow, y el artefacto `resultados` **completo** está en la **última** etapa. Busca la corrida más nueva con el mismo diseño y con `status = completed`.
- **Trabajos fallidos:** si alguno falló, dilo al usuario antes de seguir. Las semillas sin `done` están incompletas.

## 2. Descargar a una carpeta nueva

Nunca descargues directo a `runs/<nombre>`. El artefacto trae `<nombre>/<cond>/seedN/` y `summary.txt`.

```bash
D=runs/gh_dl/<id>; mkdir -p "$D"
gh run download <id> -n resultados -D "$D"
ls "$D"; cat "$D"/*/summary.txt
```

(`scripts/gh_fetch.sh <id>` hace lo mismo hacia `runs/gh<id>/`.)

## 3. Fusionar sin pisar

Copia por semilla, sin sobrescribir (`cp -Rn`), para no destruir semillas de otras corridas del mismo diseño. Por ejemplo, las del barrido vienen de varias rondas.

```bash
for c in "$D"/<nombre>/*/; do mkdir -p "runs/<nombre>/$(basename "$c")"; cp -Rn "$c"seed* "runs/<nombre>/$(basename "$c")/"; done
```

- **Semillas que ya existían:** compara el `olson.csv` del artefacto con el local (`cmp`). Si difieren, **no las mezcles**: avisa al usuario.
- **`summary.txt` y `olson_summary.csv`:** no copies los del artefacto encima de los locales, porque solo cubren esa corrida. Regenera el resumen global:

  ```bash
  python3 scripts/run_olson.py experiments/<nombre>.json --summary-only
  ```

  Si el diseño se partió en varios archivos JSON con el mismo `name`, usa la tabla del paso 4.

## 4. Tabla de enjambres

```bash
python3 scripts/tabla_enjambres.py runs/<nombre>                 # todas las condiciones
python3 scripts/tabla_enjambres.py runs/<nombre> --filtro g03    # solo algunas
```

- **Qué mide:** el promedio del último 10 % de generaciones por semilla. Una semilla cuenta como enjambre si su densidad es ≥ 5.
- **`gen≥`:** indica la generación mínima alcanzada; si es menor que `gens`, hay semillas incompletas.
- **Proporciones:** reporta k/n y su IC (Wilson) cuando compares condiciones. No declares diferencias con n pequeño sin prueba: exacta de Fisher o permutación, escrita con la biblioteca estándar.

## 5. Dejar constancia

- **RESULTADOS.md:**
  - abre una sección con fecha, pregunta, diseño, id de corrida y tabla;
  - escribe una interpretación breve que distinga lo seguro de lo tentativo;
  - quita la entrada de "En curso".
- **ESTADO.md:** actualiza §5 (resultados) si cambia el panorama, §9 (plan) y la fecha del encabezado.
- **Al terminar:** commit y push sin atribución. `runs/` no está en git.

Si el resultado merece verse, ofrece la skill `genomas-visor`.
