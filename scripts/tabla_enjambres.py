#!/usr/bin/env python3
"""Tabla de enjambres por condición de un experimento.

Para cada carpeta de condición en runs/<experimento>/ promedia el último 10 % de
generaciones de cada semilla (olson.csv) y cuenta como enjambre la réplica con
densidad >= umbral (5 por defecto).

uso: python3 scripts/tabla_enjambres.py runs/barrido_giro_info [--umbral 5] [--filtro exacta_g3]
"""
import argparse
import csv
import glob
import os
import statistics as st

ap = argparse.ArgumentParser()
ap.add_argument("raiz")
ap.add_argument("--umbral", type=float, default=5.0)
ap.add_argument("--filtro", default="", help="solo condiciones que contengan este texto")
a = ap.parse_args()

for c in sorted(os.listdir(a.raiz)):
    d = os.path.join(a.raiz, c)
    if not os.path.isdir(d) or a.filtro not in c:
        continue
    v = []
    for p in sorted(glob.glob(d + "/seed*/olson.csv")):
        r = list(csv.DictReader(open(p)))
        if not r:
            continue
        t = r[-max(1, len(r) // 10):]
        v.append((st.mean(float(x["density_mean"]) for x in t),
                  st.mean(float(x["survivors_mean"]) for x in t),
                  int(r[-1]["gen"]) if "gen" in r[-1] else len(r)))
    if not v:
        continue
    dens = [x[0] for x in v]
    k = sum(x >= a.umbral for x in dens)
    ee = st.stdev(dens) / len(dens) ** .5 if len(dens) > 1 else 0.0
    gmin = min(x[2] for x in v)
    print(f"{c:26s} n={len(v):2d} enjambre={k:2d}/{len(v):<2d} ({100*k/len(v):3.0f}%)"
          f"  dens={st.mean(dens):6.2f}±{ee:5.2f}  superv={st.mean(x[1] for x in v):5.1f}  gen≥{gmin}")
