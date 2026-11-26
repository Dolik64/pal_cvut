#!/usr/bin/env python3
"""Vetsi vstupy se znamym vysledkem; meri konkretni tvary, ne nejhorsi pripad."""
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
from test import ROOT, compile_solution

def chain_file(file, n, conveyors=False):
    file.write(f"{n} {n-1}" + (' 0' if conveyors else '') + '\n')
    for v in range(1,n): file.write(f"{v} {v-1}\n" if conveyors else f"{v-1} {v}\n")
    return str(n-1 if conveyors else 0)

def dense_file(file, n, laser=False):
    file.write(f"{n} {n*100}" + (' 0' if laser else '') + '\n')
    for u in range(n):
        for delta in range(1,101): file.write(f"{u} {(u+delta)%n} 1\n")
    if not laser: file.write('1\n0\n')
    return str(n-1) if laser else f"{n-1} 0"

def matching_file(file):
    n, length, k = 2000, 500, 1
    file.write(f"1 {length} {k}\n"+'a'*n+'\n')
    gap = n-length-(length-k)
    return str((gap+1)*(gap+2))

def nfa_chain(file, n, pattern):
    file.write(f"{n} 2\n")
    for u in range(n):
        file.write(f"{u} {'F' if u == n-1 else '-'} a" + (f' {u+1}' if u+1<n else '') + ' b\n')
    file.write(pattern+'\n')

def lexical_file(file):
    nfa_chain(file,2000,'a'*10); return 'a'*1999

def prefix_file(file):
    nfa_chain(file,1000,'a'*500); return '999 999'

def incomplete_file(file):
    # Maximalni pocty a delky prikladu. Vsech 300 kandidatu zustava platnych.
    n, p, neg, length = 300, 2000, 5000, 30000
    file.write(f"{n} 2 1 {p} {neg} {length}\n")
    for u in range(n): file.write(f"{u} {(u+1)%n} {u}\n")
    for _ in range(p): file.write('a'*length+'\n')
    for _ in range(neg): file.write('a'*(length-1)+'b\n')
    return '\n'.join(f'{u} {u}' for u in range(n))

def main():
    cases = [
        ('minibus', 'retez 1000000 vrcholu', lambda f: chain_file(f, 1000000)),
        ('conveyors', 'obraceny retez 1000000 vrcholu', lambda f: chain_file(f, 1000000, True)),
        ('utility_pipes', '10000 vrcholu a 1000000 hran vahy 1', lambda f: dense_file(f, 10000)),
        ('laser_highways', '20000 vrcholu a 2000000 hran vahy 1', lambda f: dense_file(f, 20000, True)),
        ('matching_pairs', '2000 stejnych znaku', matching_file),
        ('lexicographic_word', '2000 stavu na retezci', lexical_file),
        ('words_prefix', '1000 stavu a prefix delky 500', prefix_file),
        ('incomplete_automaton', '300 stavu, 7000 slov delky 30000, dlouhe behy a', incomplete_file),
    ]
    report=[]
    for slug, description, generate in cases:
        exe=ROOT/'build'/slug
        if not exe.exists() or exe.stat().st_mtime < (ROOT/'reseni'/f'{slug}.cpp').stat().st_mtime:
            exe=compile_solution(slug)
        with tempfile.TemporaryDirectory(prefix='pal_stress_') as temp:
            temp=Path(temp); input_path=temp/'input.txt'; memory_path=temp/'rss.txt'
            with input_path.open('w') as file: expected=generate(file)
            command=[str(exe)]
            if Path('/usr/bin/time').exists():
                command=['/usr/bin/time','-f','%M','-o',str(memory_path),*command]
            started=time.perf_counter()
            with input_path.open() as file:
                result=subprocess.run(command,stdin=file,capture_output=True,text=True,timeout=60)
            elapsed=time.perf_counter()-started
            assert result.returncode==0, result.stderr
            assert result.stdout.split()==expected.split(), slug+' chybny vysledek'
            rss=int(memory_path.read_text().strip()) if memory_path.exists() else None
            record=dict(task=slug,shape=description,seconds=round(elapsed,3),peak_rss_kib=rss,input_bytes=input_path.stat().st_size)
            report.append(record); print(json.dumps(record,ensure_ascii=False),flush=True)
    (ROOT/'build'/'stress.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')

if __name__=='__main__': main()
