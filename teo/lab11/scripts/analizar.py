#!/usr/bin/env python3
"""Resume resultados reales; no modifica datos. Solo biblioteca estándar de Python."""
import csv, math, statistics, sys
from pathlib import Path
p=Path(sys.argv[1] if len(sys.argv)>1 else 'data/resultados_referencia')
rows=list(csv.DictReader((p/'resultados.csv').open(encoding='utf-8')))
assert len(rows)==60 and len({(r['escenario'],r['metodo']) for r in rows})==60
keys=['aprovechamiento_pct','desperdicio_pct','cobertura_pct','distancia_km','jain','tiempo_ms']
def mean(xs):
    v=[float(x) for x in xs if math.isfinite(float(x))]
    return statistics.mean(v) if v else float('nan')
print('Medias por escenario. Delta = multicriterio - FIFO. %: puntos porcentuales.')
out=[]
for nivel in ('total','baja','media','alta'):
    grupos={m:[r for r in rows if r['metodo']==m and (nivel=='total' or r['demanda']==nivel)] for m in ('FIFO','Multicriterio')}
    print('\n'+nivel.upper())
    for k in keys:
        a,b=(mean(r[k] for r in grupos[m]) for m in ('FIFO','Multicriterio'))
        print(f'{k:23} FIFO={a:10.4f} MULTI={b:10.4f} Delta={b-a:+10.4f}')
        out.append([nivel,k,a,b,b-a])
with (p/'resumen.csv').open('w',newline='',encoding='utf-8') as f:
    w=csv.writer(f);w.writerow(['demanda','indicador','fifo','multicriterio','delta']);w.writerows(out)
t=list(csv.DictReader((p/'concurrencia.csv').open(encoding='utf-8')))
med={h:statistics.median(float(r['tiempo_ms']) for r in t if r['hilos']==h) for h in sorted({r['hilos'] for r in t})}
print('\nConcurrencia (medianas ms):',med)
for h,v in med.items():
    if h!='1': print(f'Speedup {h} hilos: {med["1"]/v:.4f}')
