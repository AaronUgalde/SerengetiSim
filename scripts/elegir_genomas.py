#!/usr/bin/env python3
"""Elige genomas representativos de un experimento para el visor.

Evalúa el par best_prey/best_pred de cada semilla con build/eval (20 partidas),
separa las réplicas en enjambre (densidad >= umbral) y no enjambre, y propone la
mediana de cada grupo. El primero que se muestre en el visor debe ser el del grupo
mayoritario.

uso: python3 scripts/elegir_genomas.py experiments/<diseño>.json [cond ...] [--reps 20] [--umbral 5] [--json salida.json]
(los resultados se buscan en runs/<name>/<cond>/seedN)
"""
import argparse
import glob
import json
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument("diseno")
ap.add_argument("conds", nargs="*")
ap.add_argument("--reps", type=int, default=20)
ap.add_argument("--umbral", type=float, default=5.0)
ap.add_argument("--json", default="")
a = ap.parse_args()

D = json.load(open(a.diseno))
conds = a.conds or list(D["conditions"])
out = {}


def evalua(d, kv):
    o = subprocess.run(["build/eval", d + "/best_prey.txt", d + "/best_pred.txt", "--reps", str(a.reps)] + kv,
                       capture_output=True, text=True)
    m = re.search(r"densidad ([\d.]+)\s+supervivientes ([\d.]+)", o.stdout)
    if not m:
        raise SystemExit(f"build/eval falló en {d}: {o.stderr.strip()}")
    return float(m.group(1)), float(m.group(2)), d


for c in conds:
    P = dict(D["conditions"][c].get("set", {}))
    kv = []
    for k, v in P.items():
        kv += [k, str(v)]
    dirs = sorted(x for x in glob.glob(f"runs/{D['name']}/{c}/seed*") if os.path.exists(x + "/best_prey.txt"))
    if not dirs:
        print(f"{c}: sin semillas terminadas")
        continue
    with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        res = sorted(ex.map(lambda d: evalua(d, kv), dirs))
    sw = [r for r in res if r[0] >= a.umbral]
    ns = [r for r in res if r[0] < a.umbral]
    med = lambda L: L[len(L) // 2] if L else None
    out[c] = {"n": len(res), "enjambres": len(sw), "params": P,
              "mediana_enjambre": med(sw), "mediana_no_enjambre": med(ns)}
    fmt = lambda r: f"{os.path.basename(r[2])} dens {r[0]:.2f} superv {r[1]:.1f}" if r else "—"
    print(f"{c:26s} {len(sw):2d}/{len(res):<2d} enjambre · mediana enjambre: {fmt(med(sw))} · mediana no enjambre: {fmt(med(ns))}",
          flush=True)

if a.json:
    json.dump(out, open(a.json, "w"), indent=1, ensure_ascii=False)
