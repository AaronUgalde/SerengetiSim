#!/usr/bin/env python3
"""Corre la réplica de Olson (build/olson) en paralelo y resume.

uso: python3 scripts/run_olson.py experiments/olson_replica.json [--jobs 9]
     [--conditions a,b] [--seeds 1-4]   # solo una parte del diseño (p. ej. un trabajo de GitHub Actions)
     [--summary-only]                   # no corre nada: resume lo que haya en runs/<name>/
     [--max-minutes M]                  # cada corrida se pausa tras M minutos (código 3) y se retoma al relanzar
Diseño: {"name", "config", "replicates", "gens", "pop", "conditions": {"nombre": {"set": {...}, "evolve_pred_angle": 0}}}
       opcional "first_seed" (por defecto 1): semillas first_seed..first_seed+replicates-1, para ampliar un diseño
       con más réplicas bajo el mismo "name". El resumen toma todas las carpetas seedN que existan.
Salida: runs/<name>/<condición>/seedN/olson.csv y runs/<name>/olson_summary.csv
"""
import argparse
import csv
import json
import math
import os
import random
import statistics as st
import subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("design")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--conditions", help="lista separada por comas (por defecto, todas)")
    ap.add_argument("--seeds", help="rango a-b (por defecto, 1..replicates)")
    ap.add_argument("--summary-only", action="store_true")
    ap.add_argument("--no-summary", action="store_true")
    ap.add_argument("--max-minutes", type=float, default=0,
                    help="pausa cada corrida tras M minutos; relanzar el mismo comando la continúa desde su punto de control")
    args = ap.parse_args()
    d = json.load(open(args.design))
    root = os.path.join(ROOT, "runs", d["name"])
    if args.summary_only:
        summarize(d, root)
        return
    subprocess.run(["make", "-C", ROOT, "build/olson"], check=True, capture_output=True)
    conds = args.conditions.split(",") if args.conditions else list(d["conditions"])
    first = d.get("first_seed", 1)
    lo, hi = (map(int, args.seeds.split("-")) if args.seeds else (first, first + d["replicates"] - 1))
    jobs = []
    for cname in conds:
        c = d["conditions"][cname]
        for s in range(lo, hi + 1):
            out = os.path.join(root, cname, f"seed{s}")
            if os.path.exists(os.path.join(out, "done")):
                continue
            cmd = [os.path.join(ROOT, "build", "olson"), "--config", os.path.join(ROOT, d["config"]),
                   "--gens", str(d["gens"]), "--pop", str(d["pop"]), "--seed", str(s), "--out", out,
                   "--evolve-pred-angle", str(c.get("evolve_pred_angle", 0))]
            if args.max_minutes > 0:
                cmd += ["--max-minutes", str(args.max_minutes)]
            for k, v in c.get("set", {}).items():
                cmd += ["--set", f"{k}={v}"]
            jobs.append((out, cmd))
    print(f"pendientes {len(jobs)}", flush=True)

    def run(j):
        os.makedirs(j[0], exist_ok=True)
        with open(os.path.join(j[0], "stderr.log"), "w") as e:
            return subprocess.run(j[1], stderr=e).returncode

    failed = paused = 0
    with ThreadPoolExecutor(args.jobs) as ex:
        for i, rc in enumerate(ex.map(run, jobs)):
            print(f"[{i + 1}/{len(jobs)}] rc={rc}{' (pausada: falta terminar)' if rc == 3 else ''}", flush=True)
            paused += rc == 3
            failed += rc not in (0, 3)
    if paused:
        print(f"{paused} corridas pausadas por tiempo; relanzar para continuarlas", flush=True)
    if not args.no_summary:
        summarize(d, root)
    if failed:
        raise SystemExit(f"{failed} corridas fallaron")


def summarize(d, root):
    # resumen: media de las últimas 10% generaciones de cada réplica
    rows, final = [], {}
    for cname in d["conditions"]:
        vals = []
        cdir = os.path.join(root, cname)
        seeds = sorted(int(x[4:]) for x in os.listdir(cdir) if x.startswith("seed")) if os.path.isdir(cdir) else []
        for s in seeds:
            p = os.path.join(root, cname, f"seed{s}", "olson.csv")
            if not os.path.exists(p):
                continue
            r = list(csv.DictReader(open(p)))
            tail = r[-max(1, len(r) // 10):]
            vals.append({k: st.mean(float(x[k]) for x in tail) for k in r[0] if k != "gen"})
        if not vals:
            continue
        final[cname] = vals
        for k in vals[0]:
            v = [x[k] for x in vals]
            rows.append({"condition": cname, "metric": k, "mean": st.mean(v),
                         "se": st.stdev(v) / math.sqrt(len(v)) if len(v) > 1 else 0, "n": len(v)})
    with open(os.path.join(root, "olson_summary.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["condition", "metric", "mean", "se", "n"])
        w.writeheader()
        w.writerows(rows)
    names = list(final)
    keys = ["survivors_mean", "density_mean", "nn_mean", "pred_vangle_deg", "prey_coh", "prey_align", "prey_sep",
            "prey_sepdist", "prey_fleedist", "prey_flee", "prey_cruise", "prey_still", "cap_victim_nb", "cap_pop_nb",
            "prey_speed", "speed_alone", "speed_group", "prey_wall"]
    keys = [k for k in keys if all(k in final[n][0] for n in names)]  # las corridas viejas no tienen las últimas
    print("\nmedia ± EE (último 10% de generaciones)")
    print(f"{'métrica':<18}" + "".join(f"{n:>26}" for n in names))
    for k in keys:
        print(f"{k:<18}" + "".join(
            f"{st.mean(x[k] for x in final[n]):>16.2f} ± {se([x[k] for x in final[n]]):<7.2f}"
            for n in names))
    print("réplicas con enjambre (densidad final >= 5, umbral de 'agrupamiento laxo' en Olson 2014):")
    for n in names:
        print(f"   {n}: {sum(x['density_mean'] >= 5 for x in final[n])}/{len(final[n])}")
    if len(names) >= 2:
        rng = random.Random(1)
        a, b = [x["density_mean"] for x in final[names[0]]], [x["density_mean"] for x in final[names[1]]]
        dd = st.mean(b) - st.mean(a)
        pool, c = a + b, 0
        for _ in range(10000):
            rng.shuffle(pool)
            c += abs(st.mean(pool[len(a):]) - st.mean(pool[:len(a)])) >= abs(dd)
        print(f"densidad {names[1]} vs {names[0]}: p_perm = {c / 10000:.4f}")


def se(v):
    return st.stdev(v) / math.sqrt(len(v)) if len(v) > 1 else 0.0


if __name__ == "__main__":
    main()
