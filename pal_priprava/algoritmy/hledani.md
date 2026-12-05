# 25 · Binární hledání, řazené pole a slovník

## A — Vyber správnou variantu

Členství a počet hodnot v intervalu ve statickém poli. Pokud za běhu vkládáš nebo mažeš, použij místo tohoto pole `set`/`multiset`; vkládání doprostřed vectoru není logaritmické.

## B — Připrav data

Načti čísla do `vector<int> hodnoty`. Zavolej `priprav(hodnoty)` právě jednou před dotazy. Pole potom neměň.

## C — Zkopíruj celý program

<!-- CPP: postupy/hledani.cpp -->

## D — Zavolej funkci a uprav výstup

`pocetVIntervalu(hodnoty,L,R)` vrátí počet položek včetně duplicit a obou krajů. `obsahuje(hodnoty,x)` vrátí true/false. Změň jen vstupní hodnoty a dotazy v main. Výstup ukázky je `3` a na dalším řádku `0`.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Časté dotazy na členství, předchůdce/následníka, minimum vyhovující hodnoty. Nejprve rozliš statická data a průběžné vkládání/mazání.

## Postup krok za krokem

1. Statické hodnoty seřaď. `lower_bound` najde první ≥x, `upper_bound` první >x.
2. Počet hodnot v [L,R] je upper_bound(R)−lower_bound(L).
3. Binární hledání odpovědi vyžaduje monotónní predikát: například „lze propojit pomocí hran s cenou ≤X“.
4. Udržuj interval, v němž může ležet první true. V půlce otestuj predikát a zahoď nevyhovující polovinu.
5. Pro dynamickou uspořádanou množinu použij set/map, pro duplicity multiset nebo map<hodnota,počet>. Pro pouhé členství je možnost unordered_set/map.

## Malý příklad

Hodnoty [2,2,5,9], interval [2,5] obsahuje tři hodnoty. lower_bound(4) ukazuje na 5, ale nedokazuje přítomnost 4.

## Co přesně upravit pro nové zadání

Predikát pro hledání odpovědi napiš samostatně a nejdřív porovnej s hrubou silou na malých hodnotách. Nejdřív musí existovat horní mez s true; jinak má problém odpověď „neexistuje“. Vlastní BST piš jen pokud zadání závisí na jeho tvaru nebo specifických operacích.

## Čas a paměť

Řazení O(N log N), dotaz O(log N); set operace O(log N), hash průměrně O(1), nejhůře O(N). Binární hledání odpovědi O(log rozsah × cena predikátu).

## Kdy se tento postup pokazí

Průměr `lo+(hi-lo)/2` vyžaduje, aby i rozdíl vešel do typu. Předchůdce begin() neexistuje. Interpolační hledání nemá logaritmickou záruku na libovolných datech.

## Podklady a návaznosti

[2011pal03a, s. 22–31, 33–72](../zdroje/prednasky/2011pal03a.pdf#page=22); [cv01](../zdroje/cviceni/cv01.pdf#page=1).
