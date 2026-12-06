#!/usr/bin/env python3
"""Analiza una corrida o un experimento completo (solo biblioteca estándar).

uso: python3 scripts/analyze.py runs/exp1            # todas las corridas debajo
     python3 scripts/analyze.py runs/test --burn 0.25 --link 10

Métricas por corrida (después del burn-in):
  - poblaciones medias y CV; fracción del tiempo con depredadores en el mínimo (rescate)
  - reinyecciones de depredadores y racha más larga sin rescate (persistencia real)
  - genes evolucionados al final (visión del depredador, armadura y cohesión de la presa, ...)
  - edad al morir por causa; mortalidad juvenil; latencia de la primera comida de los depredadores
  - agregación de presas: tamaño de grupo que experimenta cada individuo (crowding) contra dos
    modelos nulos: posiciones uniformes y "jitter" (cada presa desplazada al azar hasta J unidades,
    conserva la distribución por pastizal pero destruye el agrupamiento fino)
Salidas: <dir>/summary_runs.csv, <dir>/summary_conditions.csv, <dir>/summary.json
"""
import argparse
import csv
import json
import math
import os
import random
import statistics as st
from collections import defaultdict


def fnum(x):
    try:
        return float(x)
    except (TypeError, ValueError):
        return float("nan")


def mean(xs):
    xs = [x for x in xs if x == x]
    return st.mean(xs) if xs else float("nan")


def median(xs):
    xs = [x for x in xs if x == x]
    return st.median(xs) if xs else float("nan")


def read_params(run):
    p = {}
    for line in open(os.path.join(run, "params.cfg")):
        if "=" in line:
            k, v = line.split("=", 1)
            p[k.strip()] = v.strip()
    return p


# ---------------------------------------------------------------- agregación espacial
def crowding(points, link, L):
    """Tamaño medio del grupo (componente conexa con enlaces < link) visto por cada individuo."""
    n = len(points)
    if n == 0:
        return float("nan"), float("nan")
    parent = list(range(n))

    def find(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    cells = defaultdict(list)
    nc = max(1, int(L // link))
    cs = L / nc
    for i, (x, y) in enumerate(points):
        cells[(int(x / cs) % nc, int(y / cs) % nc)].append(i)
    l2 = link * link
    for (cx, cy), items in cells.items():
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                other = cells.get(((cx + dx) % nc, (cy + dy) % nc))
                if not other:
                    continue
                for i in items:
                    xi, yi = points[i]
                    for j in other:
                        if j <= i:
                            continue
                        ddx = abs(points[j][0] - xi)
                        ddy = abs(points[j][1] - yi)
                        ddx = min(ddx, L - ddx)
                        ddy = min(ddy, L - ddy)
                        if ddx * ddx + ddy * ddy < l2:
                            a, b = find(i), find(j)
                            if a != b:
                                parent[a] = b
    sizes = defaultdict(int)
    for i in range(n):
        sizes[find(i)] += 1
    crowd = sum(sizes[find(i)] for i in range(n)) / n
    return crowd, len(sizes)


def null_uniform(n, L, rng):
    return [(rng.random() * L, rng.random() * L) for _ in range(n)]


def null_jitter(points, J, L, rng):
    out = []
    for x, y in points:
        r = J * math.sqrt(rng.random())
        a = rng.random() * 2 * math.pi
        out.append(((x + r * math.cos(a)) % L, (y + r * math.sin(a)) % L))
    return out


# ---------------------------------------------------------------- una corrida
def analyze_run(run, burn, link, jitter):
    P = read_params(run)
    L = float(P.get("world", 2000))
    min_pred = int(float(P.get("min_pred", 0)))
    ticks = float(P.get("ticks", 1))
    rows = list(csv.DictReader(open(os.path.join(run, "census.csv"))))
    t_burn = ticks * burn
    post = [r for r in rows if fnum(r["t"]) >= t_burn] or rows
    tail = post[-max(1, len(post) // 10):]
    m = {"run": run, "ticks": int(fnum(rows[-1]["t"]))}

    prey = [fnum(r["n_prey"]) for r in post]
    pred = [fnum(r["n_pred"]) for r in post]
    m["prey_mean"] = mean(prey)
    m["pred_mean"] = mean(pred)
    m["prey_cv"] = st.pstdev(prey) / m["prey_mean"] if m["prey_mean"] else float("nan")
    m["pred_cv"] = st.pstdev(pred) / m["pred_mean"] if m["pred_mean"] else float("nan")
    m["pred_at_floor_frac"] = mean([1.0 if p <= min_pred else 0.0 for p in pred])
    m["pred_reinjections"] = sum(fnum(r["reinj_pred"]) for r in rows)
    m["prey_reinjections"] = sum(fnum(r["reinj_prey"]) for r in rows)
    m["maxgen_pred"] = fnum(rows[-1]["maxgen_pred"])
    m["maxgen_prey"] = fnum(rows[-1]["maxgen_prey"])
    att = sum(fnum(r["attacks"]) for r in post)
    m["attack_success"] = sum(fnum(r["kills"]) for r in post) / att if att else float("nan")
    m["fail_confused_frac"] = sum(fnum(r["fail_confused"]) for r in post) / att if att else float("nan")
    m["fail_armor_frac"] = sum(fnum(r["fail_armor"]) for r in post) / att if att else float("nan")
    for k, g in [("pred", "vangle"), ("pred", "vrange"), ("pred", "speed"), ("pred", "armor"), ("pred", "birth"),
                 ("pred", "coh"), ("prey", "vangle"), ("prey", "armor"), ("prey", "coh"), ("prey", "align"),
                 ("prey", "sep"), ("prey", "fleedist"), ("prey", "speed"), ("prey", "birth")]:
        m[f"end_{k}_{g}"] = mean([fnum(r[f"{k}_{g}"]) for r in tail])
    # proporción de presas en el pastizal húmedo (25% esperado por azar entre los 4 pastizales)
    wet, inpatch = 0.0, 0.0
    for r in post:
        s = int(fnum(r["season"]))
        counts = [fnum(r[f"prey_{n}"]) for n in ("N", "E", "S", "W")]
        wet += counts[s]
        inpatch += sum(counts)
    m["prey_wet_share"] = wet / inpatch if inpatch else float("nan")

    # eventos
    reinj_t, deaths, births_pred, first_meal = [], defaultdict(list), {}, {}
    juv_death = defaultdict(lambda: [0, 0])
    with open(os.path.join(run, "events.csv")) as f:
        for e in csv.DictReader(f):
            ev, kind, t = e["event"], e["kind"], fnum(e["t"])
            if ev.startswith("reinject") and kind == "pred":
                reinj_t.append(t)
            elif ev == "death" and t >= t_burn:
                deaths[(kind, e["cause"])].append(fnum(e["age"]))
                jd = juv_death[kind]
                jd[1] += 1
                jd[0] += fnum(e["size"]) < 1.0
            elif ev == "birth" and kind == "pred":
                births_pred[e["id"]] = t
            elif ev == "first_meal" and kind == "pred":
                first_meal[e["id"]] = t
    edges = [t_burn] + [t for t in reinj_t if t >= t_burn] + [m["ticks"]]
    m["pred_longest_unrescued"] = max(b - a for a, b in zip(edges, edges[1:]))
    m["pred_first_rescue_t"] = reinj_t[0] if reinj_t else float("nan")
    for kind in ("prey", "pred"):
        allages = [a for (k, c), v in deaths.items() if k == kind for a in v]
        m[f"{kind}_median_age_death"] = median(allages)
        jd = juv_death[kind]
        m[f"{kind}_juvenile_death_frac"] = jd[0] / jd[1] if jd[1] else float("nan")
        for c in ("starvation", "predation", "old_age"):
            m[f"{kind}_deaths_{c}"] = len(deaths.get((kind, c), []))
    post_births = [i for i, t in births_pred.items() if t >= t_burn]
    m["pred_birth_fed_frac"] = (sum(1 for i in post_births if i in first_meal) / len(post_births)
                                if post_births else float("nan"))
    m["pred_first_meal_latency"] = median([first_meal[i] - births_pred[i] for i in post_births if i in first_meal])

    # agregación
    snap = os.path.join(run, "snapshots.csv")
    if os.path.exists(snap):
        rng = random.Random(12345)
        by_t = defaultdict(list)
        with open(snap) as f:
            for r in csv.DictReader(f):
                if r["kind"] == "prey" and fnum(r["t"]) >= t_burn:
                    by_t[r["t"]].append((fnum(r["x"]), fnum(r["y"])))
        obs, nj, nu, ng = [], [], [], []
        for t, pts in by_t.items():
            if len(pts) < 10:
                continue
            c, groups = crowding(pts, link, L)
            obs.append(c)
            ng.append(len(pts) / groups)
            nj.append(mean([crowding(null_jitter(pts, jitter, L, rng), link, L)[0] for _ in range(3)]))
            nu.append(mean([crowding(null_uniform(len(pts), L, rng), link, L)[0] for _ in range(3)]))
        m["crowding_obs"] = mean(obs)
        m["crowding_null_jitter"] = mean(nj)
        m["crowding_null_uniform"] = mean(nu)
        m["aggregation_index"] = m["crowding_obs"] / m["crowding_null_jitter"] if nj else float("nan")
        m["mean_group_size"] = mean(ng)

    # series reducidas para tableros
    stride = max(1, len(rows) // 400)
    series = {k: [fnum(r[k]) for r in rows[::stride]] for k in
              ("t", "n_prey", "n_pred", "pred_vangle", "prey_armor", "prey_coh", "prey_align", "season")}
    return m, series


# ---------------------------------------------------------------- experimento
def find_runs(root):
    out = []
    for d, _, files in os.walk(root):
        if "census.csv" in files and "params.cfg" in files:
            out.append(d)
    return sorted(out)


KEY = ["pred_mean", "prey_mean", "pred_reinjections", "pred_longest_unrescued", "maxgen_pred",
       "end_pred_vangle", "end_prey_coh", "end_prey_align", "aggregation_index", "fail_confused_frac",
       "pred_juvenile_death_frac", "prey_wet_share"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--burn", type=float, default=0.25, help="fracción inicial descartada")
    ap.add_argument("--link", type=float, default=10.0, help="distancia de enlace para grupos")
    ap.add_argument("--jitter", type=float, default=100.0, help="radio del modelo nulo con jitter")
    args = ap.parse_args()

    runs = find_runs(args.root)
    if not runs:
        raise SystemExit(f"no hay corridas en {args.root}")
    results, series = [], {}
    for r in runs:
        m, s = analyze_run(r, args.burn, args.link, args.jitter)
        m["condition"] = os.path.relpath(os.path.dirname(r), args.root) if os.path.basename(r).startswith("seed") else os.path.relpath(r, args.root)
        results.append(m)
        series[os.path.relpath(r, args.root)] = s
        print(f"  ok {os.path.relpath(r, args.root)}", flush=True)

    cols = ["condition", "run"] + [k for k in results[0] if k not in ("condition", "run")]
    with open(os.path.join(args.root, "summary_runs.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=cols, extrasaction="ignore")
        w.writeheader()
        w.writerows(results)

    by_cond = defaultdict(list)
    for m in results:
        by_cond[m["condition"]].append(m)
    cond_rows = []
    for c, ms in sorted(by_cond.items()):
        row = {"condition": c, "n": len(ms)}
        for k in cols[2:]:
            vals = [x[k] for x in ms if isinstance(x.get(k), (int, float)) and x[k] == x[k]]
            row[k + "_mean"] = st.mean(vals) if vals else float("nan")
            row[k + "_sd"] = st.stdev(vals) if len(vals) > 1 else float("nan")
        cond_rows.append(row)
    with open(os.path.join(args.root, "summary_conditions.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(cond_rows[0].keys()))
        w.writeheader()
        w.writerows(cond_rows)
    json.dump({"runs": results, "conditions": cond_rows, "series": series},
              open(os.path.join(args.root, "summary.json"), "w"), default=lambda x: None)

    print()
    width = max(len(c["condition"]) for c in cond_rows)
    for k in KEY:
        print(f"{k}")
        for c in cond_rows:
            mu, sd = c.get(k + "_mean"), c.get(k + "_sd")
            print(f"   {c['condition']:<{width}}  {mu:10.3f} ± {sd:.3f}  (n={c['n']})")


if __name__ == "__main__":
    main()
