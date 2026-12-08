# Lesión fina (ray_lesion_near) sobre las presas "rays" de un diseño: ¿la reacción al depredador cercano que la presa
# no ve depende de los vecinos? Compara, con y sin las entradas del depredador (ray_lesion 2), cuánto cambia esa
# reacción al cortar los congéneres solo en esos pasos (near=1) o solo cuando lo ve (near=2, control).
# índice social = [noVe(intacta) − noVe(near1)] − [noVe(les2) − noVe(les2+near1)]  (grados por paso)
# uso: python3 scripts/eval_lesion_fina.py experiments/<diseño>.json [cond:semilla ...]
import json, subprocess, re, sys, glob, os
D = json.load(open(sys.argv[1])); root = 'runs/' + D['name']
rx = re.compile(r'(cerca y lo ve|cerca sin verlo|lejos): giro de huida ([+-][\d.]+)° · Δvelocidad [+-][\d.]+ \(n=(\d+)\)')
pick = sys.argv[2:]
cases = []
for c, spec in D['conditions'].items():
    for p in sorted(glob.glob(f'{root}/{c}/seed*')):
        s = p.rsplit('seed', 1)[1]
        if os.path.exists(p + '/done') and (not pick or f'{c}:{s}' in pick): cases.append((c, s, spec))
def ev(d, base, les, near):
    out = subprocess.run(['./build/eval', d+'/best_prey.txt', d+'/best_pred.txt', '--reps', '10'] + base +
                         ['ray_lesion', str(les), 'ray_lesion_near', str(near)], capture_output=True, text=True).stdout
    f = rx.findall(out); m = dict((g, float(a)) for g, a, n in f); nn = dict((g, int(n)) for g, a, n in f)
    sup = float(re.search(r'supervivientes ([\d.]+)', out).group(1))
    oc = nn['cerca sin verlo'] / max(1, nn['cerca sin verlo'] + nn['cerca y lo ve'])
    return sup, m['cerca y lo ve'], m['cerca sin verlo'], oc
print('condición       sem | superv: int near1 near2 les2 les2+n1 | noVe: int near1 les2 les2+n1 | ve: int near2 les2 | índice social | frac. cerca-oculto')
for c, s, spec in cases:
    base = sum(([k, str(v)] for k, v in spec['set'].items()), []); d = f'{root}/{c}/seed{s}'
    r = {k: ev(d, base, *k) for k in ((0, 0), (0, 1), (0, 2), (2, 0), (2, 1))}
    idx = (r[0, 0][2] - r[0, 1][2]) - (r[2, 0][2] - r[2, 1][2])
    print(f'{c:15s} s{s:<2s}| {r[0,0][0]:5.1f} {r[0,1][0]:5.1f} {r[0,2][0]:5.1f} {r[2,0][0]:5.1f} {r[2,1][0]:5.1f} '
          f'| {r[0,0][2]:+5.2f} {r[0,1][2]:+5.2f} {r[2,0][2]:+5.2f} {r[2,1][2]:+5.2f} | {r[0,0][1]:+5.2f} {r[0,2][1]:+5.2f} {r[2,0][1]:+5.2f} | {idx:+5.2f}° | {r[0,0][3]:.2f}', flush=True)
