#!/usr/bin/env python3
"""Reprodukovatelne overeni novych C++ modulu. Python 3.10+, GCC/Clang."""
import argparse,hashlib,json,os,subprocess,time
from datetime import datetime
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--sanitize',action='store_true');args=p.parse_args()
build=ROOT/'build';build.mkdir(exist_ok=True)
flags=['-std=c++17','-Wall','-Wextra','-Werror']
flags+=['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if args.sanitize else ['-O2']
exe=build/('test_sablony_san' if args.sanitize else 'test_sablony')
compiler=os.environ.get('CXX','g++')
subprocess.run([compiler,*flags,str(ROOT/'tools/test_sablony.cpp'),'-o',str(exe)],check=True)
env=os.environ.copy()
# LeakSanitizer neni soucasti tohoto behu (omezeni trasovaneho vyvojoveho prostredi).
if args.sanitize:env['ASAN_OPTIONS']='detect_leaks=0'
start=time.monotonic();result=subprocess.run([str(exe)],check=True,text=True,capture_output=True,env=env,timeout=120)
print(result.stdout.strip())
report={'run_at':datetime.now().astimezone().isoformat(),'sanitizers':args.sanitize,'leak_detection':False if args.sanitize else None,
        'compiler':subprocess.check_output([compiler,'--version'],text=True).splitlines()[0], 'flags':flags,
        'seconds':round(time.monotonic()-start,3),'result':result.stdout.strip(),
        'sha256':{str(f.relative_to(ROOT)):hashlib.sha256(f.read_bytes()).hexdigest() for f in sorted((ROOT/'sablony').glob('*')) if f.is_file()}}
name='sablony_sanitize.json' if args.sanitize else 'sablony.json'
(ROOT/'overeni'/name).write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
