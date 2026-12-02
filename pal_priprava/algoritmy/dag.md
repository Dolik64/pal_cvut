# 05 · Topologické pořadí a DP na DAG

**Grafy · C++ modul**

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
