#!/usr/bin/env python3
"""Corre un diseño factorial con réplicas en paralelo y luego lo analiza.

uso: python3 scripts/run_experiment.py experiments/exp1_confusion_parches.json [--jobs 9] [--dry]

El JSON del diseño:
  {
    "name": "exp1",                       # carpeta runs/<name>/
    "base": "configs/base.cfg",
    "replicates": 5,                      # semillas 1..5, las mismas en cada condición (números aleatorios comunes)
    "factors": {"confusion": [0, 1], "patchy": [0, 1]},
    "set": {"ticks": 200000}              # cambios comunes a todas las condiciones
  }
Un nivel puede cambiar varios parámetros a la vez: {"pasto": [{"label": "fino", "grass_cell": 20}, ...]}.
Las corridas ya terminadas (archivo `done`) se saltan, así que se puede interrumpir y reanudar.
"""
import argparse
import itertools
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def level_label(v):
    # un nivel puede ser un valor o un dict de varios parámetros con "label" opcional
    if isinstance(v, dict):
        return v.get("label") or "+".join(f"{k}{x}" for k, x in v.items())
    return v


def expand(combo):
    out = {}
    for k, v in combo.items():
        if isinstance(v, dict):
            out.update({kk: vv for kk, vv in v.items() if kk != "label"})
        else:
            out[k] = v
    return out


def cond_name(combo):
    return "_".join(f"{k}={level_label(v)}" for k, v in combo.items()) or "base"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("design")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--dry", action="store_true", help="solo imprime los comandos")
    args = ap.parse_args()

    d = json.load(open(args.design))
    sim = os.path.join(ROOT, "build", "sim")
    if not os.path.exists(sim):
        subprocess.run(["make", "-C", ROOT], check=True)
    keys = list(d.get("factors", {}).keys())
    combos = [dict(zip(keys, vals)) for vals in itertools.product(*(d["factors"][k] for k in keys))] or [{}]
    outroot = os.path.join(ROOT, "runs", d["name"])
    os.makedirs(outroot, exist_ok=True)
    json.dump(d, open(os.path.join(outroot, "design.json"), "w"), indent=2)

    jobs = []
    for combo in combos:
        for seed in range(1, d.get("replicates", 5) + 1):
            out = os.path.join(outroot, cond_name(combo), f"seed{seed}")
            if os.path.exists(os.path.join(out, "done")):
                continue
            cmd = [sim, "--config", os.path.join(ROOT, d.get("base", "configs/base.cfg")), "--seed", str(seed),
                   "--out", out, "--set", "quiet=1"]
            for k, v in {**d.get("set", {}), **expand(combo)}.items():
                cmd += ["--set", f"{k}={v}"]
            jobs.append((out, cmd))

    print(f"{len(combos)} condiciones × {d.get('replicates', 5)} réplicas; pendientes: {len(jobs)}; jobs={args.jobs}")
    if args.dry:
        for _, c in jobs:
            print(" ".join(c))
        return

    t0 = time.time()
    done = 0

    def run(job):
        out, cmd = job
        os.makedirs(out, exist_ok=True)
        with open(os.path.join(out, "stderr.log"), "w") as err:
            r = subprocess.run(cmd, stderr=err)
        return out, r.returncode

    with ThreadPoolExecutor(args.jobs) as ex:
        for out, rc in ex.map(run, jobs):
            done += 1
            print(f"[{done}/{len(jobs)}] {os.path.relpath(out, ROOT)} rc={rc}  {time.time() - t0:.0f}s", flush=True)

    subprocess.run([sys.executable, os.path.join(ROOT, "scripts", "analyze.py"), outroot])


if __name__ == "__main__":
    main()
