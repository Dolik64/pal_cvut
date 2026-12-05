# 01 · Převod příběhu na stav a přechod

## A — Vyber správnou variantu

Konkrétní připravená varianta: nejkratší počet kroků v grafu, kde smíš nejvýše jednou projít zavřenou hranu. Stav je dvojice místo + použitá výjimka. Pro jiné zadání zde není univerzální automatický model.

## B — Připrav data

Vytvoř `Graf g(n)` a pro každou hranu zavolej `pridejHranu(g,u,v,zavrena,obousmerna)`. První bool značí zavření, druhý zda smíš jet oběma směry. Vrcholy jsou od 0; u vstupu od 1 odečti jedničku.

## C — Zkopíruj celý program

<!-- CPP: postupy/model.cpp -->

## D — Zavolej funkci a uprav výstup

Zavolej `cestaSJedinouVyjimkou(g,start,cil)`. Výsledek je počet kroků nebo −1 při nedosažitelnosti. Ukázka vrátí `2`. Změň main podle zadání. Pro více výjimek rozšiř druhou dimenzi; pro různé ceny potřebuješ Dijkstru, ne tuto frontu. Pro zákaz návštěvy všech dříve navštívených míst nestačí jediný bit.

## Podrobnosti a reference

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
