# 04 · Dijkstra a 0–1 BFS

**Grafy · C++ modul**

## Kdy tuto kartu otevřít

Minimalizuješ součet nezáporných cen. Při cenách pouze 0/1 použij deque; při všech stejných cenách BFS. Při záporných hranách Dijkstru nepoužívej.

## Postup krok za krokem

1. d[start]=0, ostatní INF. Do min-hal­dy vlož dvojici (0,start).
2. Vezmi nejmenší (cena,u). Je-li cena odlišná od aktuální d[u], jde o starý záznam: přeskoč jej.
3. Pro hranu (u,v,w) nabídni d[u]+w; při zlepšení zapiš vzdálenost, rodiče a vlož novou dvojici.
4. Více startů inicializuj nulami současně.
5. Pro 0/1 vlož zlepšeného souseda při w=0 na začátek deque, při w=1 na konec.

## Malý příklad

0→1 za 8, 0→2 za 1, 2→1 za 1. Výsledek d[1]=2. Záznam (8,1) zůstane v haldě, ale později se zahodí.

## Co přesně upravit pro nové zadání

`dijkstra(g,{s})`, `zero_one_bfs(g,s)`; neorientované hrany opět dvakrát. Cíle/zdroje určuj podle zadání. Když chceš počet nejkratších cest, nulové cykly a shodné vzdálenosti vyžadují samostatnou analýzu; nestačí prostě sčítat při každé shodě.

## Čas a paměť

Lazy Dijkstra O((N+M) log(N+M)), halda až O(M); 0–1 BFS O(N+M). Konečné vzdálenosti musejí být menší než INF. Součty jsou long long.

## Kdy se tento postup pokazí

Komparátor haldy nesmí číst proměnlivé d[u] u již vložených vrcholů. Vlož neměnnou dvojici. Záporné hrany: na DAG topologické DP, obecně např. Bellman–Ford O(NM) s detekcí relevantních záporných cyklů; ten zde není hotový modul.

## Podklady a návaznosti

[mst3, s. 1–5](../zdroje/prednasky/mst3.pdf#page=1); [past s prioritní frontou](../zdroje/prednasky/heap_probem.pdf#page=1); [Utility Pipes](../karty/utility_pipes.md).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
