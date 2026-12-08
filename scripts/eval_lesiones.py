# Evalúa con build/eval el mejor genoma de cada semilla de un diseño de presa "rays", intacta y con ray_lesion 1 y 2.
# uso: python3 scripts/eval_lesiones.py experiments/<diseño>.json   (giro = intacta − ray_lesion 2)
import json, subprocess, re, sys
D = json.load(open(sys.argv[1])); root = 'runs/' + D['name']
rx = re.compile(r'(cerca y lo ve|cerca sin verlo|lejos): giro de huida ([+-][\d.]+)° · Δvelocidad ([+-][\d.]+) \(n=(\d+)\)')
print(f"{'condición':16s} sem | dens/sup intacta | sin congén. | sin depred. | giro ve (int−les2) | giro noVe (int−les2)")
for c, spec in D['conditions'].items():
    base = sum(([k, str(v)] for k, v in spec['set'].items()), [])
    import glob, os
    for s in sorted(int(p.rsplit('seed',1)[1]) for p in glob.glob(f'{root}/{c}/seed*') if os.path.exists(p+'/done')):
        d = f'{root}/{c}/seed{s}'; R = {}
        for les in (0, 1, 2):
            out = subprocess.run(['./build/eval', d+'/best_prey.txt', d+'/best_pred.txt', '--reps', '10'] + base + ['ray_lesion', str(les)], capture_output=True, text=True).stdout
            m = {g: float(a) for g, a, b, n in rx.findall(out)}
            dn = re.search(r'densidad ([\d.]+)\s+supervivientes ([\d.]+)', out)
            R[les] = (float(dn.group(1)), float(dn.group(2)), m)
        f = lambda l: f'{R[l][0]:5.2f}/{R[l][1]:4.1f}'
        ve = R[0][2]['cerca y lo ve'] - R[2][2]['cerca y lo ve']; nv = R[0][2]['cerca sin verlo'] - R[2][2]['cerca sin verlo']
        print(f'{c:16s} s{s}  | {f(0)}       | {f(1)}  | {f(2)}  | {ve:+6.2f}°            | {nv:+6.2f}°', flush=True)
