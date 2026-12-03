#!/usr/bin/env python3
"""Prelozi a overi vsech 16 samostatnych C++ programu ze skript.
Pouziti: python3 tools/test_skripta.py [--sanitize] [--random] [--only ID]
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time
ROOT=Path(__file__).resolve().parents[1]

def main():
    p=argparse.ArgumentParser();p.add_argument('--sanitize',action='store_true');p.add_argument('--random',action='store_true');p.add_argument('--only');args=p.parse_args()
    meta=json.loads((ROOT/'skripta/manifest.json').read_text())
    chapters=[c for c in meta['chapters'] if not args.only or c['id']==args.only]
    if not chapters:raise SystemExit('Neznamy identifikator ulohy')
    build=ROOT/'build'/('skripta_san' if args.sanitize else 'skripta');build.mkdir(exist_ok=True,parents=True)
    compiler=os.environ.get('CXX','g++')
    flags=['-std=c++17','-Wall','-Wextra','-Werror']+(['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if args.sanitize else ['-O2'])
    env=os.environ.copy()
    if args.sanitize:env['ASAN_OPTIONS']='detect_leaks=0'
    def compile_one(c):
        source=ROOT/'skripta/cpp'/f'{c["id"]}.cpp'
        subprocess.run([compiler,*flags,str(source),'-o',str(build/c['id'])],check=True,capture_output=True,text=True)
    try:
        with ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(compile_one,chapters))
    except subprocess.CalledProcessError as e:raise SystemExit(e.stderr)
    records=[];start=time.monotonic()
    for c in chapters:
        paths=sorted((ROOT/'skripta/tests'/c['id']).glob('*.in'))
        assert len([p for p in paths if p.name.startswith('sample')])==c['samples'],c['id']
        for f in paths:
            expected=f.with_suffix('.out').read_text()
            result=subprocess.run([str(build/c['id'])],input=f.read_text(),text=True,capture_output=True,env=env,timeout=60)
            if result.returncode or result.stdout.split()!=expected.split():
                raise SystemExit(f'FAIL {c["id"]}/{f.name}\nOcekavano: {expected!r}\nVystup: {result.stdout!r}\n{result.stderr}')
            records.append({'task':c['id'],'case':f.name,'result':'PASS'})
        print(f'OK {c["id"]}: {len(paths)} testu')
    random=[]
    if args.random:
        if args.only:raise SystemExit('--random vyzaduje vsechny kapitoly (bez --only).')
        for group in ['grafy','site_text','automaty_cisla']:
            script=ROOT/'skripta/tests'/f'check_{group}.py'
            if not script.is_file():raise SystemExit(f'Chybi oracle {script}')
            result=subprocess.run(['python3',str(script),'--bin-dir',str(build)],check=True,text=True,capture_output=True,env=env,timeout=240)
            print(result.stdout.strip());random.append({'script':str(script.relative_to(ROOT)),'result':result.stdout.strip()})
    inputs=list((ROOT/'skripta/cpp').glob('*.cpp'))+list((ROOT/'skripta/tests').rglob('*.in'))+list((ROOT/'skripta/tests').rglob('*.out'))+list((ROOT/'skripta/tests').glob('check_*.py'))
    report={'run_at':datetime.now().astimezone().isoformat(),'sanitizers':args.sanitize,'leak_detection':False if args.sanitize else None,
            'compiler':subprocess.check_output([compiler,'--version'],text=True).splitlines()[0],'flags':flags,
            'tasks':len(chapters),'case_count':len(records),'cases':records,'random_oracles':random,'seconds_without_compile':round(time.monotonic()-start,3),
            'pdf_sha256':hashlib.sha256((ROOT.parent/'pal_skripta.pdf').read_bytes()).hexdigest(),
            'sha256':{str(f.relative_to(ROOT)):hashlib.sha256(f.read_bytes()).hexdigest() for f in sorted(inputs)}}
    name='skripta_sanitize.json' if args.sanitize else 'skripta.json'
    if args.only:name='skripta_'+args.only+('_sanitize' if args.sanitize else '')+'.json'
    (ROOT/'overeni'/name).write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
    print(f'PASS: {len(chapters)} programu, {len(records)} prikladu/regresi, {len(random)} nezavisle overovaci sady')
if __name__=='__main__':main()
