# 04 · Dijkstra a 0–1 BFS

## A. Rozpoznej úlohu

Hledáš nejmenší součet cen podél cesty. Vyber Dijkstru pro nezáporné celočíselné váhy nebo rychlejší 0–1 BFS, když všechny hrany mají cenu 0 nebo 1. Pro stejně drahé kroky stačí [BFS](bfs.md). Pro záporné hrany v DAG použij [topologické DP](dag.md).

## B. Připrav vážený seznam sousedů

Vytvoř `WGraph g(n);`. Pro každou orientovanou hranu `u → v` váhy `w` napiš `g[u].push_back({v, w});`. U neorientované hrany přidej také `g[v].push_back({u, w});`. Váhy načítej do `long long`, vrcholy převeď na 0 až n−1 včetně startu i cíle.

## C. Zkopíruj jednu variantu do main.cpp

### Dijkstra pro nezáporné váhy

<!-- CPP: postupy/cesty_dijkstra.cpp -->

### 0–1 BFS pro ceny 0 nebo 1

<!-- CPP: postupy/cesty_01.cpp -->

## D. Uprav main a výstup

1. Nahraď `WGraph g(4)`, tři ukázkové hrany a hodnoty `start` a `cil` vlastním vstupem.
2. Zavolej `dijkstra(g, {start})` nebo `zero_one_bfs(g, start)` podle zkopírovaného programu. Pro Dijkstru s více zdroji předej místo `{start}` vektor všech zdrojů. Tato varianta 0–1 BFS bere jeden start.
3. `r.d[cil]` je cena cesty a `INF` značí nedosažitelnost. `restore_path(r, cil)` vrací vrcholy v pořadí cesty. Dijkstra v ukázce vypíše cenu 2 a cestu `0 2 1`, 0–1 BFS vypíše cenu 0 a stejnou cestu. Pro původní číslování 1 až n vypisuj `u + 1`.

## Podrobnosti a reference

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
