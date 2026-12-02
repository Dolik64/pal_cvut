# 33 · Jak odvodit DP a nesplést stav

**Diagnostika · Postup / pseudokód**

## Kdy tuto kartu otevřít

Opakovaně řešíš stejné zbytky problému: prefixy řetězců, intervaly, podmnožiny nebo stavy po určitém počtu kroků. Nejprve zapiš přesný význam jedné buňky.

## Postup krok za krokem

1. Pojmenuj stav celou větou: např. D[i][j] = nejmenší cena převodu prvních i znaků A na prvních j znaků B.
2. Zvaž poslední operaci optimálního řešení a vyjmenuj všechny její možnosti.
3. Každá možnost musí odkazovat na menší podproblém. Urči pořadí výpočtu (prefixy, délka intervalu, topologické pořadí, počet bitů).
4. Napiš základy zvlášť. Neplatné stavy jsou INF/−INF/0 podle operace; nulová cena není synonymum nedosažitelnosti.
5. Důkaz: každé platné řešení spadá pod některý přechod a každý přechod vytvoří platné řešení. Pro rekonstrukci ulož vybraný přechod.

## Malý příklad

Intervalové rozdělení: D[l][r]=min přes k z D[l][k]+D[k+1][r]+cena spojení. Vyplňuj podle rostoucí délky. Není dovoleno tento vzorec použít, pokud operace pracuje i mimo interval a tuto informaci stav nepamatuje.

## Co přesně upravit pro nové zadání

Při změně zadání z „cena“ na „počet“ obvykle nestačí min→plus: ověř, zda různá rozdělení nekódují tentýž výsledek vícekrát. Při válcování řádků ověř, které staré hodnoty ještě potřebuješ. Při hledání všech řešení může výstup dominovat složitosti.

## Čas a paměť

Čas = počet stavů × práce na stav, nikoli jen velikost tabulky. Intervaly O(N²) krát O(N) dělení = O(N³). Paměť dvou řádků bývá O(N), ale obvykle ztratíš přímou rekonstrukci.

## Kdy se tento postup pokazí

Kopírování podřetězců uvnitř trojité smyčky přidá další faktor. Stará úloha Chain Cutting zůstává pouze malou referencí, nikoli univerzální rychlou šablonou intervalové DP.

## Podklady a návaznosti

[pal09_2025, s. 19–24](../zdroje/prednasky/pal09_2025.pdf#page=19); [ata3](../zdroje/cviceni/ata3.pdf#page=1); [omezení Chain Cutting](../karty/chain_cutting.md).
