#!/usr/bin/env python3
"""Vetsi tvary pro dalsi reseni, s analyticky nebo nezavisle odvozenou odpovedi."""
import json
import math
from pathlib import Path
import subprocess
import tempfile
import time
from test import ROOT, compile_solution
from random_more import factors

def pools(file):
    n=3000;step=333;file.write(f'{n} {n*step}\n')
    for u in range(n):
        for d in range(1,step+1):file.write(f'{u} {(u+d)%n}\n')
    distance=sum((d+step-1)//step for d in range(1,n))
    return f'{n} {n-1} {3*distance}'

def border(file):
    half=1500000;certificate=('0'*half+'1'*half)*2
    file.write('1 10000 0 1000\n'+certificate+'\n'+certificate+'\n')
    return '2002'

def nonoverlap(file):
    n=1100000;m=180;d=23
    file.write('a'*n+'\n'+'a'*m+f'\n{d}\n')
    return f'{n//(m-d)} 0'

def network(file):
    n=9;h=26
    file.write(f'{n} {n*(n-1)//2}\n')
    for u in range(n):
        for v in range(u+1,n):file.write(f'{u} {v}\n')
    file.write(f'{h} {h*(h-1)//2} {h}\n'+' '.join(map(str,range(h)))+'\n')
    for u in range(h):
        for v in range(u+1,h):file.write(f'{u} {v} 1\n')
    return '9 36'

def counting(file):
    a=20000000000;file.write(f'{a} {a}\n1 1\n2 {a}\n2\n')
    # A-1 musi byt delitelne M. M je soucin presne dvou ruznych prvocisel.
    return str(math.comb(len(factors(a-1)),2))

def main():
    report=[]
    cases=[('swimming_pools','3000 vrcholu a 999000 hran',pools),
           ('border_networks','dva stromy po 3000000 vrcholech',border),
           ('nonoverlap','1100000 znaku, vzor 180, D 23, vse a',nonoverlap),
           ('network_transfer','klika 9 vrcholu v klice 26 vrcholu',network),
           ('counting_lcg','Mmax 20000000000, pevne A a C',counting)]
    for slug,description,generate in cases:
        exe=ROOT/'build'/slug
        if not exe.exists() or exe.stat().st_mtime<(ROOT/'reseni'/f'{slug}.cpp').stat().st_mtime:exe=compile_solution(slug)
        with tempfile.TemporaryDirectory(prefix='pal_more_') as temp:
            temp=Path(temp);inp=temp/'input.txt';mem=temp/'rss.txt'
            with inp.open('w') as file:expected=generate(file)
            command=[str(exe)]
            if Path('/usr/bin/time').exists():command=['/usr/bin/time','-f','%M','-o',str(mem),*command]
            started=time.perf_counter()
            with inp.open() as file:result=subprocess.run(command,stdin=file,capture_output=True,text=True,timeout=60)
            elapsed=time.perf_counter()-started
            assert result.returncode==0,result.stderr
            assert result.stdout.split()==expected.split(),(slug,expected,result.stdout)
            item=dict(task=slug,shape=description,seconds=round(elapsed,3),peak_rss_kib=int(mem.read_text().strip()) if mem.exists() else None)
            report.append(item);print(json.dumps(item,ensure_ascii=False),flush=True)
        (ROOT/'build'/'stress_more.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
if __name__=='__main__':main()
