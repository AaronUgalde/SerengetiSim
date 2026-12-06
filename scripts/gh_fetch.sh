#!/usr/bin/env bash
# Baja los resultados combinados de una corrida del workflow "olson" a runs/<name>/ y muestra el resumen.
# uso: scripts/gh_fetch.sh [run-id]     (sin id: la última corrida terminada)
set -euo pipefail
cd "$(dirname "$0")/.."
id="${1:-$(gh run list --workflow olson.yml --status completed --limit 1 --json databaseId -q '.[0].databaseId')}"
name="$(gh api "repos/{owner}/{repo}/actions/runs/$id/artifacts" -q '.artifacts[] | select(.name | startswith("part-") | not) | .name' | head -1)"
[ -n "$name" ] || { echo "la corrida $id no tiene artefacto combinado"; exit 1; }
mkdir -p "runs/$name"
gh run download "$id" -n "$name" -D "runs/$name"
cat "runs/$name/summary.txt"
