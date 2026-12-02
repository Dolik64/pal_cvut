# 03 · DFS, návrat z uzlu a detekce cyklu

**Grafy · C++ modul**

## Kdy tuto kartu otevřít

Potřebuješ dosažitelnost, pořadí dokončení, cyklus, stromové podvýsledky nebo základ pro SCC. Pro velmi hluboký graf se vyhni rekurzi.

## Postup krok za krokem

1. Rozliš 0=bílý, 1=otevřený, 2=dokončený.
2. Do zásobníku ulož dvojici (vrchol, index dalšího souseda). Tak poznáš okamžik návratu z potomka.
3. Při novém sousedu jej otevři a vlož. Když sousedé dojdou, dokonči vrchol, přidej do postorder a odeber rámec.
4. V orientovaném grafu hrana do otevřeného vrcholu prokazuje cyklus. Hrana do dokončeného ho sama neprokazuje.
5. V neorientovaném grafu přeskoč pouze ID rodičovské hrany, ne všechny hrany do rodičovského vrcholu.

## Malý příklad

0→1→2→1: při návštěvě 2 je 1 stále otevřený, proto je cyklus. V 0→1, 0→2, 2→1 už může být 1 dokončený; to cyklus není.

## Co přesně upravit pro nové zadání

Pro postorder použij první průchod funkce `scc`. Pro prostou dosažitelnost stačí zásobník vrcholů. Pro mosty přidej tin/low: po dítěti v aktualizuj low[u]=min(low[u],low[v]); hrana u–v je most právě při low[v]>tin[u]. Zpětná hrana snižuje low[u] přes tin[v].

## Čas a paměť

O(N+M) a O(N) pomocné paměti. Mosty/lowlink potřebují pečlivé rozlišení stromových a ostatních hran.

## Kdy se tento postup pokazí

Pouhé otočení pořadí navštívení není postorder. Rekurze na řetězu délky 100 000 může přetéct. Mosty neorientovaného grafu a Tarjanovy SCC mají jiné podmínky.

## Podklady a návaznosti

[2011pal02, s. 3–5](../zdroje/prednasky/2011pal02.pdf#page=3); [2012pal03, s. 4–6](../zdroje/prednasky/2012pal03.pdf#page=4).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
