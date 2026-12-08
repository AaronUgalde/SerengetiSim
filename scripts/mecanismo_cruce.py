#!/usr/bin/env python3
"""Prueba de cruce del mecanismo (paper 1): ¿cuánto paga agruparse ante cada depredador, sin confusión?

Enfrenta cada genoma de presa del barrido (viewer/genomes/rnbar_*_prey.txt: medianas de cada celda, con y sin enjambre)
con el depredador evolucionado sin confusión de cada celda (rnbar_<info>_<giro>_sin_pred.txt), con los parámetros de
esa celda (viewer/genomes/barrido.json) y confusion=0. Usa build/eval --ataques para registrar los ataques.

Salida: un CSV con una fila por par (depredador, presa): densidad y supervivientes de la presa, y las métricas de ataque
sumadas sobre las partidas.

uso: python3 scripts/mecanismo_cruce.py [--eval build/eval] [--reps 20] [--jobs 4] [--out runs/mecanismo/cruce.csv]
"""
import argparse
import csv
import glob
import json
import os
import re
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument("--eval", default="build/eval")
ap.add_argument("--reps", type=int, default=20)
ap.add_argument("--jobs", type=int, default=4)
ap.add_argument("--out", default="runs/mecanismo/cruce.csv")
ap.add_argument("--filtro", default="", help="solo depredadores cuyo nombre contenga este texto")
a = ap.parse_args()

G = "viewer/genomes"
B = json.load(open(os.path.join(G, "barrido.json")))
presas = sorted(os.path.basename(p)[len("rnbar_"):-len("_prey.txt")] for p in glob.glob(G + "/rnbar_*_prey.txt"))
deps = []
for cond, c in sorted(B.items()):
    if c["confusion"] or a.filtro not in cond:
        continue
    nom = "%s_%d_sin" % (c["info"], c["giro"])
    if os.path.exists(os.path.join(G, "rnbar_%s_pred.txt" % nom)):
        deps.append((cond, nom, c))

METR = ["capturas", "ataques", "acercamientos", "acerc_captura", "acerc_grupo", "acerc_grupo_captura", "cambios",
        "cambios_grupo", "pasos_con_blanco", "pasos_blanco_grupo", "victima_sola", "victima_borde", "victima_centro",
        "victima_vecinos", "poblacion_vecinos"]


def corre(dep, presa):
    cond, nom, c = dep
    with tempfile.NamedTemporaryFile(suffix=".csv", delete=False) as f:
        tmp = f.name
    args = [a.eval, "%s/rnbar_%s_prey.txt" % (G, presa), "%s/rnbar_%s_pred.txt" % (G, nom), "--reps", str(a.reps),
            "--ataques", tmp, "confusion", "0"]
    for k, v in c["params"].items():
        args += [k, str(v)]
    out = subprocess.run(args, capture_output=True, text=True, check=True).stdout
    m = re.search(r"densidad ([\d.]+)\s+supervivientes ([\d.]+)", out)
    filas = list(csv.DictReader(open(tmp)))
    os.unlink(tmp)
    r = {"depredador": nom, "info": c["info"], "giro": c["giro"], "presa": presa,
         "densidad": float(m.group(1)), "supervivientes": float(m.group(2)), "partidas": len(filas)}
    for k in METR:
        r[k] = sum(float(x[k]) for x in filas)
    r["persecucion_suma"] = sum(float(x["persecucion_media"]) * float(x["capturas"]) for x in filas)
    return r


pares = [(d, p) for d in deps for p in presas]
print("%d depredadores × %d presas = %d pares, %d partidas cada uno" % (len(deps), len(presas), len(pares), a.reps))
os.makedirs(os.path.dirname(a.out) or ".", exist_ok=True)
with ThreadPoolExecutor(a.jobs) as ex:
    res = list(ex.map(lambda x: corre(*x), pares))
cols = list(res[0].keys())
with open(a.out, "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=cols)
    w.writeheader()
    w.writerows(res)
print("escrito", a.out)
