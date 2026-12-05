# 20 · Rank a unrank bez vypisování předchůdců

## A · Vyber variantu

Potřebuješ zjistit pořadí daného objektu nebo objekt podle jeho pořadí v lexikografickém výčtu. Vyber dvojici funkcí podle toho, zda jde o permutaci nebo rostoucí seznam pevné velikosti.

## B · Připrav vstup

Permutaci převeď na různá čísla `0..n-1` a použij `n <= 20`. Podmnožinu zapiš vzestupně jako indexy `0..n-1` a použij `n <= 60`. Pořadí zadané od jedné nejprve sniž o 1.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/rank.cpp -->

## D · Zavolej funkci a uprav výstup

`perm_rank(p)` a `subset_rank(n, s)` vracejí pořadí od nuly. `perm_unrank(n, r)` a `subset_unrank(n, k, r)` vracejí původní seznam v konvenci od nuly. Pokud výpis očekává pořadí od jedné, k výsledku rank přičti 1. Ukázka vytiskne dvě pořadí a na dalších řádcích obnovenou permutaci a podmnožinu.

Ukázkový program vytiskne

```text
2 4
1 0 2
1 3
```

## Podrobnosti a reference

**Kombinatorika · C++ modul**

## Kdy tuto kartu otevřít

Zadání chce k-tou permutaci/podmnožinu nebo pořadové číslo. Negeneruj všechny předchozí objekty, počítej velikosti bloků se stejným prefixem.

## Postup krok za krokem

1. Stanov přesnou konvenci: rank od 0/1, pořadí hodnot, pořadí seznamů či bitových vektorů.
2. Permutace: na pozici i každý menší dosud nepoužitý prvek přeskočí (N−i−1)! pořadí.
3. Unrank: vyděl zbytek ranku velikostí bloku, vyber tolikátý nepoužitý prvek a pokračuj se zbytkem.
4. k-podmnožina: po vybrání kandidáta v zbývá C(N−v−1,k−i−1) pokračování pro hodnoty 0..N−1.
5. Unrank podmnožiny zkouší další kandidáty a odečítá celé bloky, dokud rank neleží uvnitř.

## Malý příklad

Permutace [1,0,2] z {0,1,2}: před ní je blok se začátkem 0 o velikosti 2!, rank=2. Podmnožiny velikosti 2 z {0,1,2}: [0,1], [0,2], [1,2] mají ranky 0,1,2.

## Co přesně upravit pro nové zadání

`perm_rank`, `perm_unrank`, `subset_rank`, `subset_unrank`. Vstup 1..N převeď na 0..N−1; vstupní pořadí od jedné sniž o 1. Kód permutací nepodporuje opakované hodnoty; tam jsou bloky multinomické koeficienty.

## Čas a paměť

Permutace O(N²), n≤20 kvůli faktoriálu. Podmnožiny v modulu n≤60, výpočet jednoho C(n,k) O(k), celé rank/unrank O(Nk) jako horní mez. Omezení jsou v kódu kontrolována.

## Kdy se tento postup pokazí

Lexikografické pořadí seznamů vybraných prvků není automaticky pořadí číselných masek. Pro velké ranky nepoužívej double. Pokud potřebuješ jen přeskočit rank R, lze počty sytit na R+1, ale musí být ošetřené přetečení součtů.

## Podklady a návaznosti

[pal06, s. 17–22](../zdroje/prednasky/pal06.pdf#page=17); [combi_notes, s. 28–40](../zdroje/prednasky/combi_notes.pdf#page=28); [kombi1](../zdroje/cviceni/kombi1.pdf#page=1).

[Otevřít C++ modul](../sablony/kombinatorika.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
