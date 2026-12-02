#!/usr/bin/env python3
"""Vlozi lokalni C++ includes do jedineho souboru; nic neprepisuje."""
from pathlib import Path
import re
import sys

def flatten(path, seen):
    path=path.resolve()
    if path in seen:return ''
    seen.add(path)
    result=[f'// Zdroj: {path.name}\n']
    for line in path.read_text().splitlines(keepends=True):
        match=re.fullmatch(r'\s*#include\s+"([^"\n]+)"\s*\n?',line)
        if match:result.append(flatten(path.parent/match[1],seen))
        elif line.strip()!='#pragma once':result.append(line)
    return ''.join(result)+'\n'

if __name__=='__main__':
    if len(sys.argv)!=3:raise SystemExit('Pouziti: python3 tools/jeden_soubor.py vstup.cpp novy_main.cpp')
    result=flatten(Path(sys.argv[1]),set())
    with Path(sys.argv[2]).open('x') as out:out.write(result)
