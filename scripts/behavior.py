#!/usr/bin/env python3
"""Conducta colectiva medida desde las trayectorias (sirve igual para boids y neural) y, si hay
neural.csv, las "reglas efectivas" que usa la red.

uso: python3 scripts/behavior.py runs/exp7_neural [--burn 0.25]

Desde snapshots.csv (presas, después del burn-in):
  nn_ratio       distancia al vecino más cercano observada / modelo nulo con jitter (100 u).
                 < 1 = más juntas de lo que explica la distribución de la comida. No depende de la densidad
                 como el índice de crowding porque el nulo tiene la misma N y la misma escala.
  pol_excess     polarización local (|rumbo medio| propio + vecinos a < 20 u) menos la de un nulo con los
                 rumbos barajados entre individuos. > 0 = alineación real.
  threat_nn      vecino más cercano de las presas a < 60 u de un depredador / el de las demás.
                 < 1 = se juntan ante la amenaza.
Desde neural.csv (si existe): regresión de las salidas sobre las entradas = reglas efectivas.
  turn ~ kin_sin (cohesión), kin_align (alineación), near_sin (separación, < 0 = alejarse),
         enemy_sin (huida, < 0 = alejarse), food_lr (pasto)
  el mismo modelo solo con depredador visible (¿cambia la regla ante la amenaza?)
  throttle ~ enemy, food_here, energy
Con exactamente dos condiciones se agrega una prueba de permutación entre ellas.
"""
import argparse
import csv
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


def read_params(run):
    p = {}
    for line in open(os.path.join(run, "params.cfg")):
        if "=" in line:
            k, v = line.split("=", 1)
            p[k.strip()] = v.strip()
    return p


def ols(X, y):
    k = len(X[0]) + 1
    A = [[0.0] * (k + 1) for _ in range(k)]
    for row, yi in zip(X, y):
        r = [1.0] + row
        for i in range(k):
            for j in range(k):
                A[i][j] += r[i] * r[j]
            A[i][k] += r[i] * yi
    for i in range(k):
        A[i][i] += 1e-9
    for c in range(k):
        p = max(range(c, k), key=lambda r: abs(A[r][c]))
        A[c], A[p] = A[p], A[c]
        piv = A[c][c]
        if abs(piv) < 1e-12:
            continue
        A[c] = [v / piv for v in A[c]]
        for r in range(k):
            if r != c and A[r][c]:
                f = A[r][c]
                A[r] = [a - f * b for a, b in zip(A[r], A[c])]
    return [A[i][k] for i in range(1, k)]


class Grid:
    def __init__(self, pts, cell, L):
        self.L, self.n = L, max(1, int(L // cell))
        self.cs = L / self.n
        self.cells = defaultdict(list)
        self.pts = pts
        for i, (x, y) in enumerate(pts):
            self.cells[(int(x / self.cs) % self.n, int(y / self.cs) % self.n)].append(i)

    def near(self, x, y, r, span=None):
        span = span or max(1, math.ceil(r / self.cs))
        cx, cy = int(x / self.cs) % self.n, int(y / self.cs) % self.n
        L = self.L
        for dx in range(-span, span + 1):
            for dy in range(-span, span + 1):
                for j in self.cells.get(((cx + dx) % self.n, (cy + dy) % self.n), ()):
                    ex = abs(self.pts[j][0] - x)
                    ey = abs(self.pts[j][1] - y)
                    ex, ey = min(ex, L - ex), min(ey, L - ey)
                    d = math.hypot(ex, ey)
                    if d <= r:
                        yield j, d


def nn_dist(pts, L, cell=25.0):
    g = Grid(pts, cell, L)
    out = []
    for i, (x, y) in enumerate(pts):
        best = None
        for r in (cell, 2 * cell, 4 * cell, 8 * cell):
            ds = [d for j, d in g.near(x, y, r) if j != i]
            if ds:
                best = min(ds)
                break
        out.append(best if best is not None else 8 * cell)
    return out


def polarization(pts, hs, L, r=20.0):
    g = Grid(pts, r, L)
    vals = []
    for i, (x, y) in enumerate(pts):
        sx = sy = 0.0
        k = 0
        for j, _ in g.near(x, y, r, 1):
            sx += math.cos(hs[j])
            sy += math.sin(hs[j])
            k += 1
        if k >= 2:  # incluye a sí mismo
            vals.append(math.hypot(sx, sy) / k)
    return st.mean(vals) if vals else float("nan")


def jitter(pts, J, L, rng):
    out = []
    for x, y in pts:
        r = J * math.sqrt(rng.random())
        a = rng.random() * 2 * math.pi
        out.append(((x + r * math.cos(a)) % L, (y + r * math.sin(a)) % L))
    return out


def analyze_run(run, burn):
    P = read_params(run)
    L, ticks = float(P["world"]), float(P["ticks"])
    rng = random.Random(7)
    snaps = defaultdict(lambda: {"prey": [], "pred": []})
    with open(os.path.join(run, "snapshots.csv")) as f:
        for r in csv.DictReader(f):
            if fnum(r["t"]) >= burn * ticks:
                snaps[r["t"]][r["kind"]].append((fnum(r["x"]), fnum(r["y"]), fnum(r["h"])))
    nr, pe, tr = [], [], []
    for t, d in snaps.items():
        prey = d["prey"]
        if len(prey) < 20:
            continue
        pts = [(x, y) for x, y, _ in prey]
        hs = [h for _, _, h in prey]
        obs = nn_dist(pts, L)
        null = nn_dist(jitter(pts, 100.0, L, rng), L)
        nr.append(st.mean(obs) / st.mean(null))
        sh = hs[:]
        rng.shuffle(sh)
        pe.append(polarization(pts, hs, L) - polarization(pts, sh, L))
        if d["pred"]:
            gp = Grid([(x, y) for x, y, _ in d["pred"]], 60.0, L)
            near = [o for (x, y), o in zip(pts, obs) if any(True for _ in gp.near(x, y, 60.0))]
            far = [o for (x, y), o in zip(pts, obs) if not any(True for _ in gp.near(x, y, 60.0))]
            if len(near) >= 5 and far:
                tr.append(st.mean(near) / st.mean(far))
    m = {"nn_ratio": st.mean(nr) if nr else float("nan"),
         "pol_excess": st.mean(pe) if pe else float("nan"),
         "threat_nn": st.mean(tr) if tr else float("nan")}

    npath = os.path.join(run, "neural.csv")
    if os.path.exists(npath):
        X, Y, Xt, Yt, Xs, Ys = [], [], [], [], [], []
        PX, PY = [], []
        with open(npath) as f:
            for r in csv.DictReader(f):
                if fnum(r["t"]) < burn * ticks:
                    continue
                if r["kind"] == "prey":
                    row = [fnum(r["in_kin_sin"]), fnum(r["in_kin_align"]), fnum(r["in_near_sin"]),
                           fnum(r["in_enemy_sin"]), fnum(r["in_food_lr"])]
                    X.append(row)
                    Y.append(fnum(r["out_turn"]))
                    if fnum(r["in_enemy"]) > 0:
                        Xt.append(row)
                        Yt.append(fnum(r["out_turn"]))
                    Xs.append([fnum(r["in_enemy"]), fnum(r["in_food_here"]), fnum(r["in_energy"])])
                    Ys.append(fnum(r["out_throttle"]))
                else:
                    PX.append([fnum(r["in_enemy_sin"]), fnum(r["in_kin_sin"])])
                    PY.append(fnum(r["out_turn"]))
        names = ["cohesion", "alignment", "separation", "flee", "food"]
        if len(X) > 50:
            for n, b in zip(names, ols(X, Y)):
                m[f"rule_{n}"] = b
        if len(Xt) > 50:
            for n, b in zip(names, ols(Xt, Yt)):
                m[f"rule_threat_{n}"] = b
        if len(Xs) > 50:
            for n, b in zip(["throttle_enemy", "throttle_food_here", "throttle_energy"], ols(Xs, Ys)):
                m[n] = b
        if len(PX) > 50:
            for n, b in zip(["pred_chase", "pred_cohesion"], ols(PX, PY)):
                m[n] = b
    rows = list(csv.DictReader(open(os.path.join(run, "census.csv"))))
    tail = rows[-max(1, len(rows) // 10):]
    for k in ("prey_nn_conn", "pred_nn_conn"):
        if k in tail[0]:
            m[k] = st.mean(fnum(r[k]) for r in tail)
    return m


def perm_p(a, b, rng, N=10000):
    d = st.mean(b) - st.mean(a)
    pool, n, c = a + b, len(a), 0
    for _ in range(N):
        rng.shuffle(pool)
        if abs(st.mean(pool[n:]) - st.mean(pool[:n])) >= abs(d):
            c += 1
    return c / N


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--burn", type=float, default=0.25)
    args = ap.parse_args()
    runs = sorted(d for d, _, f in os.walk(args.root) if "snapshots.csv" in f)
    by = defaultdict(list)
    for r in runs:
        cond = os.path.relpath(os.path.dirname(r), args.root) if os.path.basename(r).startswith("seed") else "."
        by[cond].append(analyze_run(r, args.burn))
        print(f"  ok {os.path.relpath(r, args.root)}", flush=True)
    conds = sorted(by)
    keys = sorted({k for v in by.values() for m in v for k in m})
    out = os.path.join(args.root, "behavior.csv")
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["condition", "metric", "mean", "sd", "n"])
        for c in conds:
            for k in keys:
                v = [m[k] for m in by[c] if k in m and m[k] == m[k]]
                if v:
                    w.writerow([c, k, st.mean(v), st.stdev(v) if len(v) > 1 else "", len(v)])
    rng = random.Random(3)
    print("\n" + f"{'métrica':<26}" + "".join(f"{c:>24}" for c in conds) + ("        p_perm" if len(conds) == 2 else ""))
    for k in keys:
        vals = [[m[k] for m in by[c] if k in m and m[k] == m[k]] for c in conds]
        if not all(vals):
            continue
        cells = "".join(f"{st.mean(v):>14.3f} ± {(st.stdev(v) if len(v) > 1 else 0):<7.3f}" for v in vals)
        p = f"   {perm_p(vals[0], vals[1], rng):.4f}" if len(conds) == 2 else ""
        print(f"{k:<26}{cells}{p}")
    print(f"\nescrito {out}")


if __name__ == "__main__":
    main()
