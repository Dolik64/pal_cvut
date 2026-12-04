#!/usr/bin/env python3
"""Dva velke strukturovane vstupy s analyticky znamou odpovedi (kapitoly 3 a 5)."""
from pathlib import Path
import hashlib,json,subprocess,time
ROOT=Path(__file__).resolve().parents[1]
BUILD=ROOT/'build/skripta';BUILD.mkdir(parents=True,exist_ok=True)
results=[]

def check(name,input_path,expected,description):
    start=time.monotonic()
    with input_path.open() as inp:
        run=subprocess.run([str(BUILD/name)],stdin=inp,text=True,capture_output=True,check=True,timeout=60)
    assert run.stdout.strip()==str(expected),(name,run.stdout,expected)
    result={'task':name,'description':description,'expected':expected,'seconds':round(time.monotonic()-start,3),'result':'PASS',
            'source_sha256':hashlib.sha256((ROOT/'skripta/cpp'/f'{name}.cpp').read_bytes()).hexdigest()}
    results.append(result);print(result)

n=30000;groups=(n-2)//2
p=BUILD/'stress_gravitace.in'
with p.open('w') as f:
    f.write(f'{n} {n-1+2*groups}\n')
    for i in range(n-1):f.write(f'{i+1} {i+2} {i+1}\n')
    for i in range(groups):
        f.write(f'1 {2*i+3} {100000+i}\n2 {2*i+4} {100000+i}\n')
# Zaklad je retezova MST. Kazda dvojice vynucenych hran nahradi dve
# nejdrazsi hrany prislusne casti retezce: vahy 2i+2 a 2i+3.
expected=n*(n-1)//2+2*(100000+groups-1)-(4*(groups-1)+5)
check('03_gravitacni_vlny',p,expected,f'N={n}, M={n-1+2*groups}, {groups} kandidátních skupin')
n=1000000;a=1000
p=BUILD/'stress_horizon.in'
with p.open('w') as f:
    f.write(f'{n} {n-1} {a} {n}\n'+' '.join(map(str,range(1,a+1)))+'\n')
    for i in range(1,n):f.write(f'{i} {i+1}\n')
check('05_horizon',p,n-a+1,'Milion vrcholů v řetězu, 1000 různých startů, bez rekurzivního DFS')
(ROOT/'overeni/skripta_stress.json').write_text(json.dumps({'scope':'Místní měření těchto dvou tvarů, nikoli školní hardware ani všechny nejhorší případy.','results':results},ensure_ascii=False,indent=2)+'\n')
