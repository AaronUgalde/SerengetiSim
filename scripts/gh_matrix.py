#!/usr/bin/env python3
"""Reparte uno o varios diseños de run_olson.py en trabajos de GitHub Actions.
Cada trabajo = un diseño × una condición × un bloque de semillas.

uso: python3 scripts/gh_matrix.py "experiments/a.json,experiments/b.json" 4   -> {"include": [...]}
"""
import json
import sys

designs = [p.strip() for p in sys.argv[1].split(",") if p.strip()]
per = int(sys.argv[2]) if len(sys.argv) > 2 else 4
inc = []
for path in designs:
    d = json.load(open(path))
    for c in d["conditions"]:
        first = d.get("first_seed", 1)
        last = first + d["replicates"] - 1
        for a in range(first, last + 1, per):
            b = min(last, a + per - 1)
            inc.append({"design": path, "name": d["name"], "cond": c, "seeds": f"{a}-{b}"})
if len(inc) > 256:
    sys.exit(f"{len(inc)} trabajos: GitHub permite 256 por matriz; sube seeds_per_job")
print(json.dumps({"include": inc}))
