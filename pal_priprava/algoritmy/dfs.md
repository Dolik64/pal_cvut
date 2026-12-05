# 03 · DFS, návrat z uzlu a detekce cyklu

## A. Rozpoznej úlohu

Potřebuješ v orientovaném grafu detekovat cyklus nebo získat pořadí dokončení. Ukázka prochází i odpojené části bez rekurze.

## B. Připrav seznam sousedů

Vytvoř `Graph g(n);`. Pro každou orientovanou hranu `u → v` napiš `g[u].push_back(v);`. Vrcholy kóduj 0 až n−1; u vstupu 1 až n odečti jedničku od obou konců.

## C. Zkopíruj do main.cpp

<!-- CPP: postupy/dfs.cpp -->

## D. Uprav main a výstup

1. Nahraď velikost `Graph g(3)` a tři ukázková volání `push_back` načtením grafu.
2. Zavolej `DfsResult r = dfs(g);`. `r.cycle` je pravda, pokud někde existuje orientovaný cyklus. `r.finished` obsahuje vrcholy v pořadí dokončení. Při výstupu 1 až n přičti jedničku.
3. Ukázka vypíše `cyklus` a pořadí `2 1 0`. Pro topologické pořadí můžeš `r.finished` obrátit pouze tehdy, když `r.cycle` je nepravda. Detekce cyklu v neorientovaném grafu potřebuje evidovat ID rodičovské hrany.

## Podrobnosti a reference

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
