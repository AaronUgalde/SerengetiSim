#!/usr/bin/env bash
# Baja los resultados combinados de una corrida del workflow "olson" a runs/gh<id>/<diseño>/ y muestra los resúmenes.
# (carpeta aparte para no pisar corridas locales del mismo diseño)
# uso: scripts/gh_fetch.sh [run-id]     (sin id: la última corrida terminada)
set -euo pipefail
cd "$(dirname "$0")/.."
id="${1:-$(gh run list --workflow olson.yml --status completed --limit 1 --json databaseId -q '.[0].databaseId')}"
dest="runs/gh$id"
mkdir -p "$dest"
gh run download "$id" -n resultados -D "$dest"
for s in "$dest"/*/summary.txt; do echo "== $(basename "$(dirname "$s")")"; cat "$s"; done
echo "resultados en $dest"
