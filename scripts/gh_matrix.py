#!/usr/bin/env python3
"""Reparte un diseño de run_olson.py en trabajos de GitHub Actions: cada trabajo = una condición × un bloque de semillas.

uso: python3 scripts/gh_matrix.py experiments/olson_retina.json 4   -> imprime {"include": [...]} para la matriz
"""
import json
import sys

d = json.load(open(sys.argv[1]))
per = int(sys.argv[2]) if len(sys.argv) > 2 else 4
inc = []
for c in d["conditions"]:
    for a in range(1, d["replicates"] + 1, per):
        b = min(d["replicates"], a + per - 1)
        inc.append({"cond": c, "seeds": f"{a}-{b}"})
if len(inc) > 256:
    sys.exit(f"{len(inc)} trabajos: GitHub permite 256 por matriz; sube seeds_per_job")
print(json.dumps({"include": inc}))
