#!/usr/bin/env python3
"""Nezavisle male reference pro dalsich devet uloh."""
import argparse
from collections import deque
import heapq
import itertools
import json
import math
import random
from test import ROOT, compile_solution, run
from random_tests import floyd, directed_graph, INF

def swimming():
    n=random.randint(2,8);edges=directed_graph(n)
    d=floyd(n,[(u,v,1) for u,v in edges],True)
    strong=set(range(n))-{u for u,v in edges if d[v][u]==INF}
    local=floyd(n,[(u,v,1) for u,v in edges if u in strong and v in strong],True)
    results=[]
    for u in strong:
        targets=[v for v in strong if v!=u and local[u][v]<INF and local[v][u]<INF]
        results.append((len(targets),sum(2*local[u][v]+local[v][u] for v in targets)))
    best=min(results,key=lambda x:(-x[0],x[1]));count=results.count(best)
    return f'{n} {len(edges)}\n'+''.join(f'{u} {v}\n' for u,v in edges),f'{count} {best[0]} {best[1]}'

def network():
    h=random.randint(5,8);n=random.randint(3,min(h,5))
    host={(u,v):random.randint(1,9) for u in range(h) for v in range(u+1,h) if v==u+1 or random.random()<.45}
    while True:
        chosen=random.sample(range(h),n)
        pattern={(u,v) for u in range(n) for v in range(u+1,n) if tuple(sorted((chosen[u],chosen[v]))) in host}
        if len(pattern)>=2:break
        if len(host)<2:return network()
    fast=set(random.sample(range(h),random.randint(1,h)))
    best=(-1,INF)
    for image in itertools.permutations(range(h),n):
        if any(((u,v) in pattern)!=(tuple(sorted((image[u],image[v]))) in host) for u in range(n) for v in range(u+1,n)):continue
        score=(len(set(image)&fast),sum(host[tuple(sorted((image[u],image[v])))] for u,v in pattern))
        if (-score[0],score[1])<(-best[0],best[1]):best=score
    data=f'{n} {len(pattern)}\n'+''.join(f'{u} {v}\n' for u,v in sorted(pattern))
    data+=f'{h} {len(host)} {len(fast)}\n'+' '.join(map(str,sorted(fast)))+'\n'
    data+=''.join(f'{u} {v} {w}\n' for (u,v),w in host.items())
    return data,f'{best[0]} {best[1]}'

def levenshtein(a,b):
    row=list(range(len(b)+1))
    for i,x in enumerate(a,1):
        nxt=[i]
        for j,y in enumerate(b,1):nxt.append(min(row[j]+1,nxt[-1]+1,row[j-1]+(x!=y)))
        row=nxt
    return row[-1]

def nonoverlap():
    text=''.join(random.choice('abc') for _ in range(random.randint(1,20)))
    pattern=''.join(random.choice('abc') for _ in range(random.randint(2,6)))
    d=random.randint(1,len(pattern)-1);best=[(0,0)]*(len(text)+1)
    for end in range(1,len(text)+1):
        best[end]=best[end-1]
        for start in range(end):
            if levenshtein(pattern,text[start:end])<=d:
                best[end]=max(best[end],(best[start][0]+1,best[start][1]+end-start))
    return f'{text}\n{pattern}\n{d}\n',f'{best[-1][0]} {len(text)-best[-1][1]}'

def tree():
    n=random.randint(1,16);edges=[(v,random.randrange(v)) for v in range(1,n)]
    g=[[] for _ in range(n)]
    for u,v in edges:g[u].append(v);g[v].append(u)
    dist=floyd(n,[(u,v,1) for u,v in edges]);ecc=[max(row) for row in dist];centers={u for u in range(n) if ecc[u]==min(ecc)}
    def code(u,parent):return '0'+''.join(code(v,u) for v in sorted(g[u]) if v!=parent)+'1'
    roots=sorted(centers)
    certificate=''.join(code(u,roots[1-i] if len(roots)==2 else -1) for i,u in enumerate(roots))
    branches=[]
    for a,b in edges:
        for root,blocked in [(a,b),(b,a)]:
            members={root};q=[root]
            for u in q:
                for v in g[u]:
                    if v!=blocked and v not in members:members.add(v);q.append(v)
            if members&centers:continue
            def canonical(u,parent):return tuple(sorted(canonical(v,u) for v in g[u] if v!=parent))
            branches.append((canonical(root,blocked),len(members),max(dist[root][v] for v in members)))
    return certificate,branches

def border():
    c1,b1=tree();c2,b2=tree();lo=random.randint(1,4);hi=random.randint(lo,12);hl=random.randint(0,2);hh=random.randint(hl,6)
    types={t for t,s,h in b1 if lo<=s<=hi and hl<=h<=hh}
    answer=sum(t in types and lo<=s<=hi and hl<=h<=hh for t,s,h in b2)
    return f'{lo} {hi} {hl} {hh}\n{c1}\n{c2}\n',str(answer)

def primes_to(n):return [p for p in range(2,n+1) if all(p%d for d in range(2,math.isqrt(p)+1))]
def factors(x):
    out=[];p=2
    while p*p<=x:
        if x%p==0:
            exponent=0
            while x%p==0:x//=p;exponent+=1
            out.append((p,exponent))
        p+=1
    if x>1:out.append((x,1))
    return out

def lehmer():
    maximum=random.randint(3,350);d=random.randint(3,15);roots=[]
    for m in primes_to(maximum):
        f=factors(m-1)
        if not f or max(p for p,e in f)>d:continue
        for r in range(2,m):
            if len({pow(r,e,m) for e in range(1,m)})==m-1:roots.append(r);break
    return f'{maximum} {d}\n',f'{len(roots)} {max(roots)}'

def combined():
    low=random.randint(2,350);high=low+random.randint(10,300);r=random.randint(2,4)
    values=[p-1 for p in primes_to(high) if p>=low and any(q>2 and e>=2 for q,e in factors(p-1))]
    answer=sum(math.lcm(*group)*2**(r-1)==math.prod(group) for group in itertools.combinations(values,r))
    return f'{low} {high} {r}\n',str(answer)

def counting():
    lo=random.randint(1,20);hi=random.randint(max(lo,6),65);amin=random.randint(1,15);amax=random.randint(max(amin,hi),90)
    cmin=random.randint(1,10);cmax=random.randint(cmin,25);p=random.randint(2,4);answer=0
    for m in range(lo,hi+1):
        fs=factors(m)
        if len(fs)!=p or any(e!=1 for q,e in fs):continue
        for a in range(amin,amax+1):
            for c in range(cmin,cmax+1):
                x=0;seen=set()
                while x not in seen:seen.add(x);x=(a*x+c)%m
                answer+=len(seen)==m and x==0
    return f'{amin} {amax}\n{cmin} {cmax}\n{lo} {hi}\n{p}\n',str(answer)

def smugglers():
    n=random.randint(6,10);p=random.randint(3,min(4,n//2));c=random.randint(2,p*(p-1)//2)
    edges={(u,v) for u in range(n) for v in range(u+1,n) if random.random()<.4}
    def adjacent(u,v):return tuple(sorted((u,v))) in edges
    candidates=[]
    for group in itertools.combinations(range(n),p):
        if sum(adjacent(u,v) for u,v in itertools.combinations(group,2))!=c:continue
        reached={group[0]}
        while True:
            new=reached|{v for u in reached for v in group if u!=v and adjacent(u,v)}
            if new==reached:break
            reached=new
        if len(reached)==p:candidates.append(group)
    answers=[]
    for a,b in itertools.combinations(candidates,2):
        if set(a)&set(b):continue
        if any(all(adjacent(a[u],a[v])==adjacent(image[u],image[v]) for u in range(p) for v in range(u+1,p)) for image in itertools.permutations(b)):
            answers.append(a+b if a[0]<b[0] else b+a)
    data=f'{n} {len(edges)} {p} {c}\n'+''.join(f'{u} {v}\n' for u,v in sorted(edges))
    return data,'\n'.join(' '.join(map(str,row)) for row in sorted(answers))

def chain():
    matrix=[''.join(random.choice('ab') for _ in range(2)) for _ in range(2)]
    source=''.join(matrix[0][u]+matrix[1][v] for u in range(2) for v in range(2))
    target=''.join(random.choice('ab') for _ in range(random.randint(1,3)))
    patterns=random.sample(['a','b','ab','ba','aa','bb','aba','bab'],random.randint(1,3))
    cf=random.randint(1,3);rf=random.randint(1,5)
    optimum=(INF,0,0)
    for start in range(len(source)):
        for end in range(start+len(target),len(source)+1):
            if end-start==len(source):continue
            initial=source[start:end];dist={initial:0};heap=[(0,initial)]
            while heap:
                cost,word=heapq.heappop(heap)
                if cost!=dist[word] or cost>optimum[0]:continue
                if word==target:optimum=min(optimum,(cost,end-start,start+1));break
                moves=[]
                for i,ch in enumerate(word):moves.append((word[:i]+('b' if ch=='a' else 'a')+word[i+1:],rf))
                for pat in patterns:
                    if len(word)-len(pat)<len(target):continue
                    fee=cf*(ord(pat[0])-96+(ord(pat[-1])-96 if len(pat)>1 else 0))
                    for pos in range(1,len(word)-len(pat)):
                        if word[pos:pos+len(pat)]==pat:moves.append((word[:pos]+word[pos+len(pat):],fee))
                for nxt,extra in moves:
                    value=cost+extra
                    if value<dist.get(nxt,INF) and value<=optimum[0]:dist[nxt]=value;heapq.heappush(heap,(value,nxt))
    data=f'2 2 {len(target)} {len(patterns)} {cf} {rf}\n'+'\n'.join(matrix+[target]+patterns)+'\n'
    return data,f'{optimum[2]} {optimum[1]} {optimum[0]}'

GENERATORS=dict(swimming_pools=swimming,network_transfer=network,nonoverlap=nonoverlap,border_networks=border,
                lehmer=lehmer,combined_lcg=combined,counting_lcg=counting,smugglers=smugglers,chain_cutting=chain)
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--count',type=int,default=80);parser.add_argument('--seed',type=int,default=261127);parser.add_argument('--sanitize',action='store_true');args=parser.parse_args();random.seed(args.seed)
    report=[]
    for slug,generate in GENERATORS.items():
        exe=ROOT/'build'/(slug+('_sanitize' if args.sanitize else ''))
        if not exe.exists() or exe.stat().st_mtime<(ROOT/'reseni'/f'{slug}.cpp').stat().st_mtime:exe=compile_solution(slug,args.sanitize)
        for index in range(args.count):
            data,expected=generate()
            try:
                actual=run(exe,data)
                assert actual.split()==expected.split(),f'Ocekavano {expected!r}, vyslo {actual!r}'
            except Exception:
                (ROOT/'build'/'failure.in').write_text(data);(ROOT/'build'/'failure.out').write_text(expected+'\n');print(slug,index,args.seed);raise
        print(f'OK {slug}: {args.count} nezavislych testu',flush=True);report.append(dict(task=slug,tests=args.count,seed=args.seed))
    (ROOT/'build'/('random_more_sanitize.json' if args.sanitize else 'random_more.json')).write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':main()
