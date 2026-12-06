#!/usr/bin/env python3
"""Gradientes de selección (Lande & Arnold 1983) sobre los genes de la presa, por componente de aptitud.

uso: python3 scripts/selection.py runs/exp4_seleccion [--burn 0.25] [--kind prey]

Para cada corrida: cohorte de individuos nacidos (no inmigrantes) después del burn-in y con tiempo de
morir antes del final (nacidos <= ticks - maxage), unidos a su evento de muerte. Rasgos estandarizados
dentro de la corrida. Para cada resultado y se ajusta y ~ z(rasgos) por mínimos cuadrados; el
coeficiente es el gradiente β (efecto directo de un rasgo con los demás fijos).

Resultados:
  w          crías / media de la corrida (aptitud relativa total)
  madura     1 si llegó a adulto (tamaño 1 al morir)
  comida     1 si murió depredada
  hambre     1 si murió de hambre
  w|adulto   aptitud relativa solo entre los que maduraron (fecundidad)
Mediadores (¿por qué camino actúa el rasgo?):
  vecinos    congéneres visibles en promedio durante la vida
  enemigo    fracción de ticks viendo un depredador
  ingesta    energía ingerida por tick
y el modelo "comida ~ mediadores" para ver qué exposición predice morir depredada.

El gen `chase` no tiene efecto en la presa: sirve de control negativo (su β debería ser ~0).
Unidad de réplica = corrida; se reporta media ± DE entre corridas y t = media / (DE/√n).
"""
import argparse
import csv
import math
import os
import statistics as st
from collections import defaultdict

PREY_TRAITS = ["vrange", "vangle", "speed", "birth", "armor", "coh", "align", "sep", "sepdist", "food",
               "fleedist", "flee", "cruise", "chase"]
PRED_TRAITS = ["vrange", "vangle", "speed", "birth", "armor", "coh", "align", "sep", "sepdist", "chase",
               "cruise", "food"]
SHOW = ["coh", "align", "sep", "sepdist", "fleedist", "flee", "cruise", "food", "vangle", "armor", "chase"]


def ols(X, y):
    """Mínimos cuadrados con intercepto; X lista de filas. Devuelve coeficientes sin el intercepto."""
    k = len(X[0]) + 1
    A = [[0.0] * k for _ in range(k)]
    b = [0.0] * k
    for row, yi in zip(X, y):
        r = [1.0] + row
        for i in range(k):
            ri = r[i]
            b[i] += ri * yi
            Ai = A[i]
            for j in range(i, k):
                Ai[j] += ri * r[j]
    for i in range(k):
        for j in range(i):
            A[i][j] = A[j][i]
        A[i][i] += 1e-9
    # Gauss-Jordan con pivoteo parcial
    M = [A[i] + [b[i]] for i in range(k)]
    for c in range(k):
        p = max(range(c, k), key=lambda r: abs(M[r][c]))
        M[c], M[p] = M[p], M[c]
        piv = M[c][c]
        if abs(piv) < 1e-12:
            continue
        for j in range(c, k + 1):
            M[c][j] /= piv
        for r in range(k):
            if r != c and M[r][c] != 0:
                f = M[r][c]
                for j in range(c, k + 1):
                    M[r][j] -= f * M[c][j]
    return [M[i][k] for i in range(1, k)]


def zcols(rows):
    cols = list(zip(*rows))
    out = []
    for col in cols:
        mu = st.mean(col)
        sd = st.pstdev(col) or 1.0
        out.append([(v - mu) / sd for v in col])
    return [list(r) for r in zip(*out)]


def read_params(run):
    p = {}
    for line in open(os.path.join(run, "params.cfg")):
        if "=" in line:
            k, v = line.split("=", 1)
            p[k.strip()] = v.strip()
    return p


def analyze_run(run, burn, kind, until=1.0):
    P = read_params(run)
    ticks = float(P["ticks"])
    maxage = float(P["prey_maxage" if kind == "prey" else "pred_maxage"])
    traits = PREY_TRAITS if kind == "prey" else PRED_TRAITS
    genes = {}
    with open(os.path.join(run, "genomes.csv")) as f:
        for r in csv.DictReader(f):
            t = float(r["t"])
            if r["kind"] == kind and r["immigrant"] == "0" and burn * ticks <= t <= min(ticks - maxage, until * ticks):
                genes[r["id"]] = [float(r[g]) for g in traits]
    recs = []
    with open(os.path.join(run, "events.csv")) as f:
        for e in csv.DictReader(f):
            if e["event"] == "death" and e["kind"] == kind and e["id"] in genes:
                recs.append((genes[e["id"]], e))
    if len(recs) < 50:
        return None
    Z = zcols([g for g, _ in recs])
    ch = [float(e["children"]) for _, e in recs]
    mw = st.mean(ch) or 1.0
    y = {
        "w": [c / mw for c in ch],
        "madura": [1.0 if float(e["size"]) >= 0.999 else 0.0 for _, e in recs],
        "comida": [1.0 if e["cause"] == "predation" else 0.0 for _, e in recs],
        "hambre": [1.0 if e["cause"] == "starvation" else 0.0 for _, e in recs],
    }
    med = {
        "vecinos": [float(e["mean_kin"]) for _, e in recs],
        "enemigo": [float(e["enemy_frac"]) for _, e in recs],
        "ingesta": [float(e["intake_rate"]) for _, e in recs],
    }
    res = {"n": len(recs), "frac_comida": st.mean(y["comida"]), "frac_hambre": st.mean(y["hambre"]),
           "frac_madura": st.mean(y["madura"])}
    for name, yy in list(y.items()) + list(med.items()):
        beta = ols(Z, yy)
        for t, b in zip(traits, beta):
            res[f"{name}:{t}"] = b
    # fecundidad entre adultos
    idx = [i for i, v in enumerate(y["madura"]) if v]
    if len(idx) > 30:
        chm = [ch[i] for i in idx]
        m = st.mean(chm) or 1.0
        beta = ols([Z[i] for i in idx], [c / m for c in chm])
        for t, b in zip(traits, beta):
            res[f"w|adulto:{t}"] = b
    # ¿qué exposición predice morir depredada? (mediadores estandarizados)
    M = zcols([[med["vecinos"][i], med["enemigo"][i], med["ingesta"][i]] for i in range(len(recs))])
    for t, b in zip(["vecinos", "enemigo", "ingesta"], ols(M, y["comida"])):
        res[f"comida~{t}"] = b
    for t, b in zip(["vecinos", "enemigo", "ingesta"], ols(M, y["hambre"])):
        res[f"hambre~{t}"] = b
    return res


def find_runs(root):
    return sorted(d for d, _, f in os.walk(root) if "genomes.csv" in f and "events.csv" in f)


def summarize(vals):
    vals = [v for v in vals if v is not None and v == v]
    if not vals:
        return float("nan"), float("nan"), float("nan")
    m = st.mean(vals)
    sd = st.stdev(vals) if len(vals) > 1 else float("nan")
    t = m / (sd / math.sqrt(len(vals))) if sd and sd == sd and sd > 0 else float("nan")
    return m, sd, t


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--burn", type=float, default=0.25)
    ap.add_argument("--until", type=float, default=1.0, help="solo nacidos antes de esta fracción")
    ap.add_argument("--kind", default="prey", choices=["prey", "pred"])
    args = ap.parse_args()
    runs = find_runs(args.root)
    if not runs:
        raise SystemExit("no hay corridas con genomes.csv (¿se corrió con log_genomes=1?)")
    by_cond = defaultdict(list)
    for r in runs:
        res = analyze_run(r, args.burn, args.kind, args.until)
        if res is None:
            print(f"  (pocos datos) {r}")
            continue
        cond = os.path.relpath(os.path.dirname(r), args.root) if os.path.basename(r).startswith("seed") else "."
        by_cond[cond].append(res)
        print(f"  ok {os.path.relpath(r, args.root)}  n={res['n']}", flush=True)

    keys = sorted({k for rs in by_cond.values() for r in rs for k in r})
    out = os.path.join(args.root, f"selection_{args.kind}_{args.burn:g}-{args.until:g}.csv")
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["condition", "metric", "mean", "sd", "t", "n_runs"])
        for c, rs in sorted(by_cond.items()):
            for k in keys:
                m, sd, t = summarize([r.get(k) for r in rs])
                w.writerow([c, k, m, sd, t, len(rs)])

    show = SHOW if args.kind == "prey" else ["vangle", "vrange", "speed", "chase", "coh", "birth", "armor"]
    for c, rs in sorted(by_cond.items()):
        print(f"\n=== {c}  ({len(rs)} corridas, ~{int(st.mean(r['n'] for r in rs))} individuos/corrida; "
              f"comidas {st.mean(r['frac_comida'] for r in rs):.0%}, hambre {st.mean(r['frac_hambre'] for r in rs):.0%}, "
              f"maduran {st.mean(r['frac_madura'] for r in rs):.0%})")
        comps = ["w", "madura", "comida", "hambre", "w|adulto", "vecinos", "enemigo", "ingesta"]
        print("gradiente β (media entre corridas; * si |t|>2.78, p<.05 con 4 gl)")
        print(f"{'rasgo':<9}" + "".join(f"{x:>11}" for x in comps))
        for t in show:
            cells = []
            for comp in comps:
                m, sd, tt = summarize([r.get(f"{comp}:{t}") for r in rs])
                star = "*" if tt == tt and abs(tt) > 2.78 else " "
                cells.append(f"{m:>10.3f}{star}")
            print(f"{t:<9}" + "".join(cells))
        print("exposición → muerte (β con mediadores estandarizados)")
        for y in ("comida", "hambre"):
            parts = []
            for t in ("vecinos", "enemigo", "ingesta"):
                m, sd, tt = summarize([r.get(f"{y}~{t}") for r in rs])
                parts.append(f"{t} {m:+.3f}{'*' if tt == tt and abs(tt) > 2.78 else ''}")
            print(f"   {y:<7} ~ " + ", ".join(parts))
    print(f"\nescrito {out}")


if __name__ == "__main__":
    main()
