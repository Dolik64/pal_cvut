#!/usr/bin/env python3
"""Independent small-graph checks for PAL script chapters 1–5."""

import argparse
from collections import Counter, deque
from itertools import combinations
from pathlib import Path
import random
import subprocess


IDS = (
    "01_nahradni_propojeni",
    "02_laserove_dalnice",
    "03_gravitacni_vlny",
    "04_modre_promenady",
    "05_horizon",
)


def rows(data):
    return "".join(" ".join(map(str, row)) + "\n" for row in data)


def connected_edges(rng, n, upper):
    """Build a random simple graph with a spanning tree."""
    relabel = list(range(n))
    rng.shuffle(relabel)
    pairs = [tuple(sorted((relabel[v], relabel[rng.randrange(v)])))
             for v in range(1, n)]
    rest = [pair for pair in combinations(range(n), 2) if pair not in pairs]
    pairs.extend(rng.sample(rest, rng.randrange(min(len(rest), upper - n + 1) + 1)))
    rng.shuffle(pairs)
    return pairs


def neighbours(n, edges, directed=False):
    graph = [[] for _ in range(n)]
    for a, b, *_ in edges:
        graph[a].append(b)
        if not directed:
            graph[b].append(a)
    return graph


def distances(graph, start):
    distance = {start: 0}
    queue = deque([start])
    while queue:
        v = queue.popleft()
        for w in graph[v]:
            if w not in distance:
                distance[w] = distance[v] + 1
                queue.append(w)
    return distance


def trees(n, edges):
    """Enumerate all subsets large enough for a tree and test connectivity."""
    for subset in combinations(edges, n - 1):
        graph = neighbours(n, subset)
        if len(distances(graph, 0)) == n:
            yield subset, graph


def replacements(n, pairs, rng):
    weights = rng.sample(range(1, 200), len(pairs))
    edges = [(*edge, weight) for edge, weight in zip(pairs, weights)]
    lower, upper = sorted(rng.sample(range(1, 200), 2))
    tree, _ = min(trees(n, edges), key=lambda entry: sum(w for _, _, w in entry[0]))
    broken = min(tree, key=lambda edge: edge[2])
    reachable = distances(neighbours(n, [edge for edge in tree if edge != broken]), broken[0])
    options = sorted(
        edge for edge in edges
        if edge != broken and lower <= edge[2] <= upper
        and ((edge[0] in reachable) != (edge[1] in reachable))
    )
    if not options:
        return None
    shuffled = [edge if rng.randrange(2) else (edge[1], edge[0], edge[2]) for edge in edges]
    return (rows([(n, len(edges), lower, upper), *shuffled]),
            rows([(sum(w for _, _, w in tree),), *options]))


def laser(n, pairs, rng):
    edges = [(*edge, rng.randrange(1, 31)) for edge in pairs]
    capital = rng.randrange(n)
    index = distances(neighbours(n, edges), capital)
    best = None
    for tree, graph in trees(n, edges):
        depth = distances(graph, capital)
        if any((depth[a] < depth[b] and index[a] > index[b])
               or (depth[b] < depth[a] and index[b] > index[a]) for a, b, _ in tree):
            continue
        cost = sum(w for _, _, w in tree)
        best = cost if best is None else min(best, cost)
    assert best is not None
    return rows([(n, len(edges), capital), *edges]), f"{best}\n"


def gravity(n, pairs, rng):
    # Alternate mostly unique weights with concentrated groups, including cycles.
    choices = (3, 5, max(2, len(pairs)), len(pairs) * 2 + 1)
    weights = rng.choices(range(1, rng.choice(choices) + 1), k=len(pairs))
    edges = [(*edge, weight) for edge, weight in zip(pairs, weights)]
    best = None
    for tree, _ in trees(n, edges):
        counts = Counter(w for _, _, w in tree)
        candidate = (-max(counts.values(), default=0), sum(w for _, _, w in tree))
        best = candidate if best is None else min(best, candidate)
    assert best is not None
    encoded = [(a + 1, b + 1, w) for a, b, w in edges]
    return rows([(n, len(edges)), *encoded]), f"{best[1]}\n"


def walk_states(graph, initial, mark):
    """BFS in the original graph augmented with a visited-vertex bitmask."""
    queue = deque((v, mark[v]) for v in initial)
    seen = set(queue)
    distance = 0
    while queue:
        for _ in range(len(queue)):
            v, visited = queue.popleft()
            yield v, visited, distance
            for w in graph[v]:
                state = (w, visited | mark[w])
                if state not in seen:
                    seen.add(state)
                    queue.append(state)
        distance += 1


def promenades(n, edges, rng):
    graph = neighbours(n, edges, directed=True)
    accessible = [distances(graph, v) for v in range(n)]
    remaining = set(range(n))
    blue = []
    while remaining:
        a = min(remaining)
        component = [b for b in sorted(remaining)
                     if b in accessible[a] and a in accessible[b]]
        blue.append(rng.choice(component))
        remaining.difference_update(component)
    mark = [1 << v if v in blue else 0 for v in range(n)]
    count, best = min((-visited.bit_count(), length)
                      for _, visited, length in walk_states(graph, range(n), mark))
    return rows([(n, len(blue), len(edges)), blue, *edges]), f"{-count} {best}\n"


def horizon(n, edges, rng):
    graph = neighbours(n, edges, directed=True)
    accessible = [distances(graph, v) for v in range(n)]
    target = rng.randrange(n)
    possible = [v for v in range(n) if target in accessible[v]]
    starts = rng.sample(possible, rng.randint(1, len(possible)))
    meeting = set(range(n)).intersection(*(accessible[v].keys() for v in starts))
    score = max(visited.bit_count()
                for v, visited, _ in walk_states(graph, meeting, [1 << v for v in range(n)])
                if v == target)
    data = [(n, len(edges), len(starts), target + 1), [v + 1 for v in starts],
            *((a + 1, b + 1) for a, b in edges)]
    return rows(data), f"{score}\n"


def directed_edges(n, rng):
    density = rng.choice((0.08, 0.18, 0.33, 0.5))
    edges = [(a, b) for a in range(n) for b in range(n)
             if a != b and rng.random() < density]
    rng.shuffle(edges)
    return edges


def check(path, data, expected):
    completed = subprocess.run([path], input=data, text=True, capture_output=True,
                               timeout=15, check=True)
    if completed.stdout != expected:
        raise AssertionError(f"{path.name}\n{data}\nexpected {expected!r}, "
                             f"got {completed.stdout!r} ({completed.stderr})")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    default = Path(__file__).resolve().parents[2] / "build" / "skripta" / "bin"
    parser.add_argument("--bin-dir", type=Path, default=default,
                        help="Directory holding the five compiled programs by task ID")
    parser.add_argument("--cases", type=int, default=120, help="Random trials per chapter")
    args = parser.parse_args()
    binaries = [args.bin_dir.resolve() / task for task in IDS]
    rng = random.Random(261203)

    explicit = [
        (0, "4 5 4 7\n0 1 1\n1 2 2\n0 2 4\n2 3 6\n3 0 7\n", "9\n0 2 4\n0 3 7\n"),
        (1, "1 0 0\n", "0\n"),
        (1, "3 3 0\n0 1 10\n0 2 20\n1 2 1\n", "11\n"),
        (2, "1 0\n", "0\n"),
        (2, "5 4\n1 2 999999999\n2 3 1000000000\n3 4 1000000000\n4 5 1000000000\n",
         "3999999999\n"),
        (3, "3 3 0\n0 1 2\n", "1 0\n"),
        (4, "3 3 2 3\n1 2\n1 2\n2 1\n2 3\n", "3\n"),
    ]
    n = 145
    chain = [(v, v + 1) for v in range(1, n)]
    explicit.append((4, rows([(n, len(chain), 132, n), list(range(1, 133)), *chain]), "14\n"))
    totals = [0] * len(IDS)
    for task, data, expected in explicit:
        check(binaries[task], data, expected)
        totals[task] += 1

    for _ in range(args.cases):
        n = rng.randint(2, 6)
        replacement = None
        while replacement is None:
            replacement = replacements(max(n, 3), connected_edges(rng, max(n, 3), 11), rng)
        undirected = connected_edges(rng, n, 11)
        directed_n = rng.randint(2, 7)
        directed = directed_edges(directed_n, rng)
        cases = (replacement, laser(n, undirected, rng), gravity(n, undirected, rng),
                 promenades(directed_n, directed, rng), horizon(directed_n, directed, rng))
        for task, case in enumerate(cases):
            check(binaries[task], *case)
            totals[task] += 1

    for task, count in zip(IDS, totals):
        print(f"{task}: {count} independent cases OK")


if __name__ == "__main__":
    main()
