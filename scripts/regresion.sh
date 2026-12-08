#!/usr/bin/env bash
# Regresión bit a bit: compara el árbol de trabajo actual contra un commit (por defecto HEAD).
# Compila los dos en carpetas aparte (no toca build/, así no mata corridas locales) y corre
# las 11 configuraciones cortas. Pasa si olson.csv (columnas viejas) y best_prey.txt/best_pred.txt
# son idénticos. Solo vale en la misma máquina (otra libm da otros bits).
# uso: scripts/regresion.sh [commit]        resultado: "11/11 idénticas" y código 0
set -euo pipefail
cd "$(dirname "$0")/.."
REF="${1:-HEAD}"
TMP="${TMPDIR:-/tmp}/swarm_regresion_$$"
mkdir -p "$TMP"
trap 'git worktree remove --force "$TMP/viejo" >/dev/null 2>&1 || true' EXIT

git worktree add --detach "$TMP/viejo" "$REF" >/dev/null 2>&1
CORE="src/params.cpp src/genome.cpp src/controller.cpp src/world.cpp src/olson_main.cpp"
FLAGS="-std=c++17 -O3 -Wall -Wextra -Wno-unused-parameter"
( cd "$TMP/viejo" && clang++ $FLAGS $CORE -o "$TMP/olson_viejo" )
clang++ $FLAGS $CORE -o "$TMP/olson_nuevo"

# Las 11 configuraciones (base: olson.cfg = presa boids, confusión 1)
CFGS=(
  "controller=retina pred_controller=retina"
  "controller=retina pred_controller=retina confusion=0"
  "controller=neural pred_controller=boids"
  "controller=boids"
  "controller=retina pred_controller=retina prey_accel=0.05"
  "controller=retina pred_controller=retina prey_stop=1"
  "controller=retina spawn_frac=0.6 pred_controller=neural pred_const=1 pred_seed_brain=0"
  "controller=retina spawn_frac=0.6 pred_max_turn=0.418879 pred_controller=boids pred_const=1"
  "controller=retina pred_controller=retina world=500 walls=1"
  "controller=neural pred_controller=neural pred_retina=1"
  "controller=retina init_pred=3 pred_controller=neural pred_retina=1 pred_speed=1"
)

ok=0
for i in "${!CFGS[@]}"; do
  args=()
  for kv in ${CFGS[$i]}; do args+=(--set "$kv"); done
  for v in viejo nuevo; do
    "$TMP/olson_$v" --config configs/olson.cfg --gens 6 --pop 12 --seed 3 --out "$TMP/$v/$i" "${args[@]}" >/dev/null 2>&1 &
  done
done
wait

for i in "${!CFGS[@]}"; do
  a="$TMP/viejo/$i"; b="$TMP/nuevo/$i"
  n=$(head -1 "$a/olson.csv" | tr ',' '\n' | wc -l | tr -d ' ')
  if cmp -s <(cut -d, -f1-"$n" "$a/olson.csv") <(cut -d, -f1-"$n" "$b/olson.csv") \
     && cmp -s "$a/best_prey.txt" "$b/best_prey.txt" && cmp -s "$a/best_pred.txt" "$b/best_pred.txt"; then
    ok=$((ok+1)); echo "  $i idéntica   ${CFGS[$i]}"
  else
    echo "  $i DISTINTA   ${CFGS[$i]}"
  fi
done
echo "$ok/${#CFGS[@]} idénticas (contra $REF; salidas en $TMP)"
[ "$ok" -eq "${#CFGS[@]}" ]
