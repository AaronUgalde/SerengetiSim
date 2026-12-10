# Prueba de invasión: una fracción (inv_frac) de presas mutantes con una regla social puesta a mano (copiar el giro del
# vecino visible que más giró) frente a las residentes evolucionadas, en las mismas partidas. Si la regla paga, la
# fracción superviviente de las mutantes supera a la de las residentes. Regla 0 = mutantes sin regla (control).
# uso: python3 scripts/eval_invasion.py experiments/<diseño>.json cond1,cond2 [reps] [regla:umbral,...]
import json, subprocess, re, sys, glob, os
from concurrent.futures import ThreadPoolExecutor
D = json.load(open(sys.argv[1])); root = 'runs/' + D['name']; conds = sys.argv[2].split(',')
reps = sys.argv[3] if len(sys.argv) > 3 else '20'
VAR = [(0, 0.08), (1, 0.04), (1, 0.08), (1, 0.12), (2, 0.04), (2, 0.08), (2, 0.12)]
if len(sys.argv) > 4: VAR = [(int(v.split(':')[0]), float(v.split(':')[1])) for v in sys.argv[4].split(',')]
rx = re.compile(r'mutantes ([\d.]+) · residentes ([\d.]+)')
def ev(job):
    d, base, (rule, th) = job
    out = subprocess.run(['./build/eval', d+'/best_prey.txt', d+'/best_pred.txt', '--reps', reps] + base +
                         ['inv_frac', '0.2', 'inv_rule', str(rule), 'inv_thresh', str(th)], capture_output=True, text=True).stdout
    m = rx.search(out); return float(m.group(1)), float(m.group(2))
jobs, keys = [], []
for c in conds:
    base = sum(([k, str(v)] for k, v in D['conditions'][c]['set'].items()), [])
    for p in sorted(glob.glob(f'{root}/{c}/seed*'), key=lambda p: int(p.rsplit('seed', 1)[1])):
        if not os.path.exists(p + '/done'): continue
        for v in VAR: jobs.append((p, base, v)); keys.append((c, p.rsplit('seed', 1)[1], v))
with ThreadPoolExecutor(os.cpu_count()) as ex: res = list(ex.map(ev, jobs))
R = dict(zip(keys, res))
print('ventaja de la mutante = fracción superviviente mutante − residente (mismas partidas)')
print('cond          sem | ' + ' | '.join(f'r{r} {t:.2f}' for r, t in VAR))
for c in conds:
    seeds = sorted({k[1] for k in keys if k[0] == c}, key=int)
    for s in seeds: print(f'{c:13s} s{s:<2s} | ' + ' | '.join(f'{R[c, s, v][0] - R[c, s, v][1]:+.3f}' for v in VAR))
    print(f'{c:13s} media | ' + ' | '.join(f'{sum(R[c, s, v][0] - R[c, s, v][1] for s in seeds) / len(seeds):+.3f}' for v in VAR))
