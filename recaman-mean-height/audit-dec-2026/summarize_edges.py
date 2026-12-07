import subprocess
from pathlib import Path
def pairs(x):
    return dict(zip(x[::2],x[1::2]))
results=[]
for line in Path('edge_controls_100m.txt').read_text().splitlines():
    if not line.startswith('g '):continue
    r={k:int(v) for k,v in pairs(line.split()).items()}
    if not r['corridor'] or r['edge']!=r['B']+3:continue
    out=subprocess.check_output(['./break_edge_first',*map(str,[r['t'],r['P'],r['g'],r['h'],r['K']+1])],text=True)
    incident=pairs(out.splitlines()[0].split())
    if 'block' not in incident: continue
    w={int(x['x']):x for l in out.splitlines() if l.startswith('source ') for x in [pairs(l.split()[1:])]}
    b=r['B']; proof=w[b+3]
    if proof['mode']=='L' and int(proof['lo'])==b+3 and r['sweep_A']-r['sweep_s']-1<=int(proof['hi']):
        assert incident['corridor']=='1' and incident['h_unseen']=='1'
        gap=int(incident['c'])-int(proof['c'])
        results.append((gap,r['g'],r['h'],r['t'],r['K'],int(proof['block']),int(proof['lo']),int(proof['hi']),out))
results.sort(reverse=True)
for r in results:print(*r[:-1])
print('one older lower interval covers entire sweep, leaving on earliest edge:',len(results))
if results: Path('edge_strongest_first.txt').write_text(results[0][-1])
