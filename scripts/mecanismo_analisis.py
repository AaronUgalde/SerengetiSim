#!/usr/bin/env python3
"""Resume la prueba de cruce (scripts/mecanismo_cruce.py): por depredador, cuánto paga agruparse y cómo caza.

Para cada depredador separa las presas del panel en agrupadas (densidad >= umbral en esas partidas) y dispersas, y da:
  superv. agrup./disp.  supervivientes medios de 50 de cada grupo de presas, y su diferencia (lo que paga agruparse)
  r                     correlación de Pearson entre densidad y supervivientes en el panel
  eficacia agrup./disp. capturas por acercamiento (< 10 del blanco); 1 - eficacia = pasadas de largo
  cambios/captura       cambios de blanco sin capturar por cada captura
  persec.               pasos con el mismo blanco antes de capturarlo
  víctimas              vecinos de la víctima / media de la población, y % de víctimas solas, de borde y de centro

uso: python3 scripts/mecanismo_analisis.py runs/mecanismo/cruce.csv [--umbral 5]
"""
import argparse
import csv
import statistics as st
from collections import defaultdict

ap = argparse.ArgumentParser()
ap.add_argument("csv")
ap.add_argument("--umbral", type=float, default=5.0)
a = ap.parse_args()

filas = list(csv.DictReader(open(a.csv)))
por = defaultdict(list)
for f in filas:
    for k, v in f.items():
        if k not in ("depredador", "info", "presa"):
            f[k] = float(v)
    por[(f["info"], f["giro"])].append(f)


def pearson(x, y):
    if len(x) < 3 or st.pstdev(x) == 0 or st.pstdev(y) == 0:
        return float("nan")
    mx, my = st.mean(x), st.mean(y)
    return sum((u - mx) * (v - my) for u, v in zip(x, y)) / (len(x) * st.pstdev(x) * st.pstdev(y))


def suma(fs, k):
    return sum(f[k] for f in fs)


def div(p, q):
    return p / q if q else float("nan")


print("%-7s %4s | %5s %5s %6s %5s | %5s %5s | %5s %5s | %6s %5s | %5s %4s %4s %4s" % (
    "info", "giro", "s.agr", "s.dis", "paga", "r", "n.agr", "n.dis", "ef.ag", "ef.di", "camb/c", "pers",
    "v/pob", "sola", "bord", "cent"))
for (info, giro), fs in sorted(por.items(), key=lambda x: ({"exacta": 0, "fija": 1, "retina": 2}[x[0][0]], x[0][1])):
    ag = [f for f in fs if f["densidad"] >= a.umbral]
    di = [f for f in fs if f["densidad"] < a.umbral]
    sa = st.mean(f["supervivientes"] for f in ag) if ag else float("nan")
    sd = st.mean(f["supervivientes"] for f in di) if di else float("nan")
    r = pearson([f["densidad"] for f in fs], [f["supervivientes"] for f in fs])
    efa = div(suma(ag, "acerc_captura"), suma(ag, "acercamientos"))
    efd = div(suma(di, "acerc_captura"), suma(di, "acercamientos"))
    cap = suma(fs, "capturas")
    vic = suma(fs, "victima_sola") + suma(fs, "victima_borde") + suma(fs, "victima_centro")
    print("%-7s %4d | %5.1f %5.1f %+6.1f %+5.2f | %5d %5d | %5.2f %5.2f | %6.1f %5.1f | %5.2f %4.0f %4.0f %4.0f" % (
        info, giro, sa, sd, sa - sd, r, len(ag), len(di), efa, efd,
        div(suma(fs, "cambios"), cap), div(suma(fs, "persecucion_suma"), cap),
        div(suma(fs, "victima_vecinos"), suma(fs, "poblacion_vecinos")),
        100 * div(suma(fs, "victima_sola"), vic), 100 * div(suma(fs, "victima_borde"), vic),
        100 * div(suma(fs, "victima_centro"), vic)))
