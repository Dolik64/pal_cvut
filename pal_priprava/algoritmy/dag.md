# 05 · Topologické pořadí a DP na DAG

## A. Rozpoznej úlohu

Orientované závislosti nemají cyklus, případně máš cyklus odhalit. Potřebuješ topologické pořadí nebo spočítat hodnotu cesty. Ukázka řeší nejdelší váženou cestu i s negativními váhami.

## B. Připrav seznamy sousedů

Vytvoř `Graph g(n);` a `WGraph vahy(n);`. Pro každou hranu použij `pridej(u, v, w);` z ukázky. Vloží orientovaný přechod do obou seznamů, které čte topologické třídění a DP. Vrcholy včetně startu a cíle mají indexy 0 až n−1. U neváženého grafu předávej `w = 1`.

## C. Zkopíruj do main.cpp

<!-- CPP: postupy/dag.cpp -->

## D. Uprav main a výstup

1. Nahraď obě velikosti 4 hodnotou `n`, ukázková volání `pridej` vstupními hranami a nastav `start` a `cil`.
2. `topological(g)` vrátí `std::nullopt` při cyklu. Pokud chceš jen pořadí, po této kontrole vypiš vrcholy z `*poradi` a vynech blok od deklarace `best` dál.
3. `best[cil]` je volitelná hodnota. Je-li vyplněná, `*best[cil]` je délka nejlepší cesty, v ukázce 5. Pro nejkratší cestu změň v podmínce aktualizace `kandidat > *best[v]` na `kandidat < *best[v]`. Všechny počítané součty musí být v rozsahu `long long`.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Závislosti nemají cyklus, potřebuješ nejdelší cestu, počet cest nebo předávat výsledek do následníků. Acykličnost musí být zaručena nebo ověřena.

## Postup krok za krokem

1. Spočítej vstupní stupně. Všechny nulové dej do fronty.
2. Odeber u, zapiš jej do pořadí a sniž stupně jeho sousedů. Nové nuly vlož do fronty.
3. Pokud se nezapsalo všech N vrcholů, je cyklus.
4. Inicializuj DP jen ve skutečných startech. Pro nejdelší cestu dej ostatním −INF.
5. V topologickém pořadí aktualizuj `best[v]=max(best[v],best[u]+w)`; pouze pokud u je dosažitelný. Pro počet cest místo max použij sčítání.

## Malý příklad

0→1 za −5, 0→2 za 2, 1→2 za 10: maximum z 0 do 2 je 5. Inicializace best[1]=0 by nepravdivě dovolila začít uprostřed.

## Co přesně upravit pro nové zadání

`topological(g)` vrací optional. Do smyčky vlož minimum/maximum/počet/logické OR dle cíle. Váhy uzlů přičítej při vstupu do v, start nastav jeho vahou. Při požadavku alespoň jedné hrany nepřijmi prázdnou cestu jako platného kandidáta.

## Čas a paměť

O(N+M), paměť O(N+M). Počet cest může být exponenciální: modulus nebo velká čísla dle zadání.

## Kdy se tento postup pokazí

Nejdelší jednoduchá cesta v obecném grafu se tímto neřeší. Sčítání po hranách počítá cesty, nikoli nutně odlišná slova v NFA.

## Podklady a návaznosti

[pal01_2025, s. 30–31](../zdroje/prednasky/pal01_2025.pdf#page=30); [cvorigfy, úloha 12](../zdroje/cviceni/cvorigfy.pdf#page=1).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
