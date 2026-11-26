#!/usr/bin/env python3
"""Deterministicke male testy proti nezavislym pomalym resenim. Bez cizich balicku."""
import argparse
from collections import deque
import itertools
import json
import random
from pathlib import Path
from test import ROOT, compile_solution, run

INF = 10**9

def floyd(n, edges, directed=False):
    d = [[INF] * n for _ in range(n)]
    for u in range(n): d[u][u] = 0
    for u, v, w in edges:
        d[u][v] = min(d[u][v], w)
        if not directed: d[v][u] = min(d[v][u], w)
    for k in range(n):
        for u in range(n):
            for v in range(n): d[u][v] = min(d[u][v], d[u][k] + d[k][v])
    return d

def weighted_graph(n, extra=4):
    pairs = {(v, random.randrange(v)) for v in range(1, n)}
    pairs = {tuple(sorted(e)) for e in pairs}
    other = [(u, v) for u in range(n) for v in range(u+1, n) if (u, v) not in pairs]
    pairs.update(random.sample(other, min(extra, len(other))))
    return [(u, v, random.randint(1, 7)) for u, v in sorted(pairs)]

def utility():
    n = random.randint(2, 8); edges = weighted_graph(n)
    hubs = random.sample(range(n), random.randint(1, n))
    d = floyd(n, edges); groups = {h: set() for h in hubs}; undecided = 0
    for v in range(n):
        best = min(d[h][v] for h in hubs)
        nearest = [h for h in hubs if d[h][v] == best]
        if len(nearest) > 1: undecided += 1
        else: groups[nearest[0]].add(v)
    # Prim zcela nezavisly na Kruskalovi v C++.
    cost = 0
    for h, members in groups.items():
        reached = {h}
        while reached != members:
            candidates = [(w, v if u in reached else u) for u, v, w in edges
                          if u in members and v in members and ((u in reached) != (v in reached))]
            w, v = min(candidates); cost += w; reached.add(v)
    data = f"{n} {len(edges)}\n" + ''.join(f"{u} {v} {w}\n" for u,v,w in edges)
    data += f"{len(hubs)}\n" + ' '.join(map(str, hubs)) + '\n'
    return data, f"{cost} {undecided}"

def laser():
    n = random.randint(2, 6); edges = weighted_graph(n, extra=3); capital = random.randrange(n)
    layers = floyd(n, [(u,v,1) for u,v,w in edges])[capital]
    answer = INF
    # Zkousime kazdou podmnozinu silnic a overujeme existenci neklesajici cesty OD hlavniho mesta.
    for mask in range(1 << len(edges)):
        cost = sum(w for i, (u,v,w) in enumerate(edges) if mask >> i & 1)
        if cost >= answer: continue
        reached = {capital}
        while True:
            old = len(reached)
            for i, (u,v,w) in enumerate(edges):
                if not (mask >> i & 1): continue
                if u in reached and layers[u] <= layers[v]: reached.add(v)
                if v in reached and layers[v] <= layers[u]: reached.add(u)
            if len(reached) == old: break
        if len(reached) == n: answer = cost
    return f"{n} {len(edges)} {capital}\n" + ''.join(f"{u} {v} {w}\n" for u,v,w in edges), str(answer)

def directed_graph(n):
    edges = [(u,v) if random.randrange(2) else (v,u) for u,v,w in weighted_graph(n, 2)]
    edges += [(v,u) for u,v in edges[:] if random.random() < .2]
    return sorted(set(edges))

def minibus():
    n = random.randint(4, 7); edges = directed_graph(n)
    reach = floyd(n, [(u,v,1) for u,v in edges], True)
    safe = (1 << n) - 1
    g = [[] for _ in range(n)]
    for u,v in edges:
        g[u].append(v)
        if reach[v][u] == INF: safe &= ~(1 << u); safe &= ~(1 << v)
    # Vsechny prochazky reprezentovane (aktualni vrchol, mnozina navstivenych bezpecnych mist).
    states = {(u, safe & (1 << u)) for u in range(n)}; q = deque(states)
    answer = 0
    while q:
        u, mask = q.popleft(); answer = max(answer, mask.bit_count())
        for v in g[u]:
            state = (v, mask | (safe & (1 << v)))
            if state not in states: states.add(state); q.append(state)
    return f"{n} {len(edges)}\n" + ''.join(f"{u} {v}\n" for u,v in edges), str(answer)

def conveyors():
    n = random.randint(4, 7); edges = directed_graph(n); central = random.randrange(n)
    reach = floyd(n, [(u,v,1) for u,v in edges], True)
    costs = floyd(n, [(u,v,0) for u,v in edges] + [(v,u,1) for u,v in edges], True)[central]
    answer = INF
    # Vsechny pokryvajici mnoziny, bez pouziti SCC.
    for mask in range(1, 1 << n):
        selected = [u for u in range(n) if mask >> u & 1]
        if all(any(reach[u][v] < INF for u in selected) for v in range(n)):
            answer = min(answer, sum(costs[u] for u in selected))
    return f"{n} {len(edges)} {central}\n" + ''.join(f"{u} {v}\n" for u,v in edges), str(answer)

def nfa_text(go, finals, alphabet):
    lines = [f"{len(go)} {alphabet}"]
    for u, row in enumerate(go):
        parts = [str(u), 'F' if u in finals else '-']
        for c, targets in enumerate(row): parts.extend([chr(97+c), *map(str, targets)])
        lines.append(' '.join(parts))
    return '\n'.join(lines) + '\n'

def lexicographic():
    while True:
        n = random.randint(2, 5); alphabet = 2
        go = [[[v for v in range(n) if random.random() < .25] for c in range(alphabet)] for u in range(n)]
        finals = {u for u in range(n) if random.random() < .4}
        pattern = ''.join(random.choice('ab') for _ in range(random.randint(1, 3)))
        answer = None
        # Enumerace SLOV, nikoliv produktovy graf nebo KMP.
        for length in range(1, 10):
            for chars in itertools.product('ab', repeat=length):
                word = ''.join(chars)
                if pattern not in word: continue
                states = {0}
                for c in word: states = {v for u in states for v in go[u][ord(c)-97]}
                if states & finals: answer = word; break
            if answer is not None: break
        if answer is not None: return nfa_text(go, finals, alphabet) + pattern + '\n', answer

def prefix():
    n = random.randint(3, 8); alphabet = 2
    go = [[[] for _ in range(alphabet)] for _ in range(n + 2)]
    for u in range(n):
        for v in range(u+1, n):
            for c in range(alphabet):
                if v == u+1 and c == 0 or random.random() < .2: go[u][c].append(v)
    finals = {n-1} | {u for u in range(n) if random.random() < .15}
    accepted = set()
    def enumerate_words(u, word):
        if u in finals: accepted.add(word)
        for c in range(alphabet):
            for v in go[u][c]: enumerate_words(v, word+chr(97+c))
    enumerate_words(0, '')
    chosen = random.choice(sorted(accepted - {''}))
    word_prefix = chosen[:random.randint(1, len(chosen))]
    lengths = [len(w) for w in accepted if w.startswith(word_prefix)]
    # Slepa cyklicka vetev: jazyk zustava konecny, cely graf uz ale neni DAG.
    go[0][1].append(n); go[n][0].append(n+1); go[n+1][1].append(n)
    return nfa_text(go, finals, alphabet) + word_prefix + '\n', f"{min(lengths)} {max(lengths)}"

def incomplete():
    n = random.randint(2, 7); alphabet = random.randint(2, 3); f = random.randint(1, n)
    p = random.randint(1, 6); negatives = random.randint(0, 6); length = random.randint(1, 20)
    go = [[random.randrange(n) for c in range(alphabet)] for u in range(n)]
    words = [''.join(chr(97+random.randrange(alphabet)) for _ in range(length)) for _ in range(p+negatives)]
    if random.random() < .15:
        words = ['a' * 1024 + w for w in words]; length += 1024
    answer = []
    def endpoint(start, word):
        for c in word: start = go[start][ord(c)-97]
        return start
    for start in range(n):
        accepting = {endpoint(start,w) for w in words[:p]}
        if len(accepting) == f and all(endpoint(start,w) not in accepting for w in words[p:]):
            answer.append(' '.join(map(str,[start,*sorted(accepting)])))
    data = f"{n} {alphabet} {f} {p} {negatives} {length}\n"
    data += ''.join(' '.join(map(str,[u,*row]))+'\n' for u,row in enumerate(go))
    return data + '\n'.join(words) + '\n', '\n'.join(answer)

def matching():
    n = random.randint(2, 18); length = random.randint(1, n-1); k = random.randrange(length)
    alphabet = random.randint(1, 3); text = ''.join(chr(97+random.randrange(alphabet)) for _ in range(n))
    answer = 0
    for i in range(n-length+1):
        for j in range(i+length, n-length+1):
            if sum(a != b for a,b in zip(text[i:i+length], text[j:j+length])) == k: answer += 1
    if k:
        shorter = length-k
        for i in range(n-length+1):
            for j in range(n-shorter+1):
                if not (i+length <= j or j+shorter <= i): continue
                x = text[i:i+length]; y = text[j:j+shorter]
                if any(x[:cut]+x[cut+k:] == y for cut in range(shorter+1)): answer += 1
    return f"{alphabet} {length} {k}\n{text}\n", str(answer)

GENERATORS = dict(utility_pipes=utility, laser_highways=laser, minibus=minibus, conveyors=conveyors,
                  lexicographic_word=lexicographic, words_prefix=prefix,
                  incomplete_automaton=incomplete, matching_pairs=matching)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--count', type=int, default=150)
    parser.add_argument('--seed', type=int, default=261126)
    parser.add_argument('--sanitize', action='store_true')
    args = parser.parse_args(); random.seed(args.seed); report = []
    for slug, generate in GENERATORS.items():
        exe = ROOT / 'build' / (slug + ('_sanitize' if args.sanitize else ''))
        source = ROOT / 'reseni' / (slug + '.cpp')
        if not exe.exists() or exe.stat().st_mtime < source.stat().st_mtime: exe = compile_solution(slug, args.sanitize)
        for index in range(args.count):
            data, expected = generate()
            try:
                actual = run(exe, data)
                assert actual.split() == expected.split(), f'Ocekavano {expected!r}, vyslo {actual!r}'
            except Exception:
                (ROOT/'build'/'failure.in').write_text(data)
                (ROOT/'build'/'failure.out').write_text(expected+'\n')
                print(f'CHYBA {slug}, seed {args.seed}, pripad {index}'); raise
        print(f'OK {slug}: {args.count} nahodnych testu', flush=True)
        report.append(dict(task=slug, tests=args.count, seed=args.seed))
    (ROOT/'build'/('random_sanitize.json' if args.sanitize else 'random.json')).write_text(json.dumps(report, indent=2)+'\n')

if __name__ == '__main__':
    main()
