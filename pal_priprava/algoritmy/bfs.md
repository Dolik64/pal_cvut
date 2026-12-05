# 02 · BFS, více zdrojů a dosažitelnost

## A. Rozpoznej úlohu

Všechny kroky stojí stejně a hledáš minimální počet hran, nejbližší z několika zdrojů nebo všechny dosažitelné vrcholy.

## B. Připrav seznam sousedů

V `main` vytvoř `Graph g(n);`. Pro hranu `u → v` napiš `g[u].push_back(v);`, u neorientované přidej také `g[v].push_back(u);`. Vrcholy jsou 0 až n−1. U vstupu 1 až n po načtení udělej `--u; --v;`.

## C. Zkopíruj do main.cpp

<!-- CPP: postupy/bfs.cpp -->

## D. Uprav main a výstup

1. Nahraď `Graph g(5)` a ukázkový cyklus načtením velikosti a hran. Změň `sources{0, 3}` na načtené zdroje, pro jeden zdroj použij `sources{s}`.
2. Zavolej `Paths r = bfs(g, sources);`. `r.d[cil]` je počet hran, `INF` značí nedosažitelnost. Pokud potřebuješ jen dosažitelnost, u každého vrcholu zkontroluj `r.d[u] != INF`.
3. `restore_path(r, cil)` vrací vrcholy od jednoho nejbližšího zdroje k cíli. Ukázka vypíše vzdálenost 1 a cestu `3 2`. Při výstupu 1 až n vypisuj `u + 1`.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Nejmenší počet stejně drahých kroků, nejbližší zdroj, záplava oblasti, neorientované komponenty. Směrovou dosažitelnost lze také získat BFS, není to ale SCC.

## Postup krok za krokem

1. Použij seznam sousedů; neorientovanou hranu vlož v obou směrech.
2. Nastav všechny vzdálenosti na INF. Vlož každý start s nulou do fronty.
3. Při vyjmutí u navštiv dosud neobjevené sousedy v, nastav d[v]=d[u]+1 a parent[v]=u.
4. Označ v již při vložení, aby nebyl ve frontě opakovaně.
5. Pro cestu jdi z cíle přes parent a seznam otoč. Pro komponenty spouštěj průchod z každého dosud nenavštíveného vrcholu.

## Malý příklad

0—1—2—3, zdroje {0,3}: d={0,1,1,0}. Výpočet nevyžaduje dvě samostatná BFS.

## Co přesně upravit pro nové zadání

`bfs(g,{s})` pro jeden start, `bfs(g,sources)` pro mnoho. Pro nebezpečí spočítej nejdřív čas příchodu nebezpečí, pak dovol vlastní vstup do v pouze v čase splňujícím přesnou nerovnost zadání. Shody nejbližších zdrojů vyžadují zvláštní pravidlo; samotný parent je neřeší.

## Čas a paměť

O(N+M), paměť O(N+M). Matice sousednosti mění průchod na O(N²).

## Kdy se tento postup pokazí

BFS neřeší různé váhy. U neorientovaného grafu směrový DFS/BFS strom není úplný popis všech hran. Není dovoleno zastavit průchod u prvního cíle, pokud chceš informace o všech cílech.

## Podklady a návaznosti

[2011pal01, s. 27–30](../zdroje/prednasky/2011pal01.pdf#page=27); [Laser Highways](../karty/laser_highways.md).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
