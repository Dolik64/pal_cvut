# 01 · Převod příběhu na stav a přechod

**Diagnostika · Postup / pseudokód**

## Kdy tuto kartu otevřít

Je v zadání cesta, posloupnost rozhodnutí, transformace nebo minimum kroků. Stav nemusí být původní vrchol: může to být dvojice `(vrchol, počet použitých výjimek)`.

## Postup krok za krokem

1. Jednou větou napiš, co musí výsledek splňovat a co minimalizuje/maximalizuje.
2. Napiš stav tak, aby z něj šly určit všechny další povolené kroky a jejich ceny.
3. Dvě historie smějí splynout, jen pokud mají stejné budoucí možnosti i přírůstky ceny.
4. Zapiš starty, cíle a přechody. Rozhodni, zda přechod spotřebovává znak, peníze či jednu operaci.
5. Spočítej počet stavů a přechodů. Teprve pak vyber BFS / Dijkstru / DP.

## Malý příklad

V grafu smíš jednou projet zavřenou hranu. `visited[v]` nestačí: příchod bez využité výjimky dovoluje víc pokračování. Vytvoř `id=2*v+used`, běžná hrana zachová `used`, výjimka jde z 0 do 1. Při jednotkových cenách spusť BFS na nejvýše 2N stavech.

## Co přesně upravit pro nové zadání

Zaměň obsah stavu, funkci generující sousedy a test cíle. Neměň algoritmus fronty, pokud se nezměnily ceny přechodů. Při zákazu opakovat libovolný vrchol potřebuješ množinu navštívených vrcholů, ne jediný bit.

## Čas a paměť

K stavů s E přechody: BFS O(K+E), paměť O(K+E), při generování sousedů za běhu zpravidla O(K) plus vstup. Součin N·Q·(k+1) počítej před alokací.

## Kdy se tento postup pokazí

„Nejkratší“ neznamená automaticky BFS: nejkratší součet kilometrů vyžaduje váhy. Místní rozhodnutí není důkaz globálního optima.

## Podklady a návaznosti

[BFS/DFS, pal01_2025, s. 18–31](../zdroje/prednasky/pal01_2025.pdf#page=18); [produkt automatů](automaty.md); [kombinování](../KOMBINACE.md).
