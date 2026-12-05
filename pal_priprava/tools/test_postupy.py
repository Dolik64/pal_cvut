#!/usr/bin/env python3
"""Přelož a spusť všechny samostatné programy z praktických karet."""
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime
from pathlib import Path
import hashlib,json,subprocess
ROOT=Path(__file__).resolve().parents[1]
BUILD=ROOT/'build/postupy'
BUILD.mkdir(parents=True,exist_ok=True)
EXPECTED={'hledani':'3\n0\n','haldy':'0 2\n1 4\n','model':'2\n','dp':'9\n','kd':'1 1\n','avl':'1 0 2\n','rb_splay':'1 1\n','bstrom':'1 0\n','skip':'1 0\n','patricia':'1 0\n','regex':'ANO\n','slova_dfa':'a\naa\n','slova_nfa':'aa\n'}
def run(p):
 binary=BUILD/p.stem
 subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror',str(p),'-o',str(binary)],check=True,capture_output=True,text=True)
 result=subprocess.run([str(binary)],input='(ab+c)*\nabc\n' if p.stem=='regex' else '',capture_output=True,text=True,check=True,timeout=10)
 if p.stem in EXPECTED:assert result.stdout==EXPECTED[p.stem],(p,result.stdout)
 return {'file':str(p.relative_to(ROOT)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'demo_stdout':result.stdout,'expected_checked':p.stem in EXPECTED}
if __name__=='__main__':
 try:
  with ThreadPoolExecutor(max_workers=2) as pool:records=list(pool.map(run,sorted((ROOT/'postupy').glob('*.cpp'))))
 except subprocess.CalledProcessError as e:raise SystemExit(e.stderr)
 report={'run_at':datetime.now().astimezone().isoformat(),'flags':'-std=c++17 -O2 -Wall -Wextra -Werror','programs':records}
 (ROOT/'overeni/postupy.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
 for x in records:print(x['file'],repr(x['demo_stdout']))
 print('PASS:',len(records),'samostatných programů')
