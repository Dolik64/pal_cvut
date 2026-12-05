# 07 · DSU, Kruskal, Prim a Borůvka

## A. Rozpoznej úlohu

Propojuješ celý neorientovaný graf za minimální součet cen vybraných hran. Hotový program používá Kruskalův algoritmus s DSU.

## B. Připrav seznam hran

Vytvoř `std::vector<Edge> edges;` a každou neorientovanou hranu vlož jednou voláním `edges.push_back({u, v, w});`. Čísluj vrcholy 0 až n−1, cenu načti jako `long long`.

## C. Zkopíruj do main.cpp

<!-- CPP: postupy/mst.cpp -->

## D. Uprav main a výstup

1. Nahraď `int n = 3;` a ukázkové `push_back` načtením `n` a hran. Zavolej `Forest r = kruskal(n, edges);`.
2. `r.weight` je součet vybraných cen, v ukázce 5. Když pro neprázdný graf `r.components == 1`, máš kostru. Při více komponentách `r.weight` popisuje les. Rozhodni podle zadání, jestli v tom případě vypsat výsledek nebo nemožnost propojení.
3. Když se mají vypisovat hrany, procházej `r.edges` a čti `edges[i]`. Indexy odkazují do původního seznamu. Pro maximální kostru změň `e[a].w < e[b].w` ve třídění na `e[a].w > e[b].w`.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Chceš propojit všechny vrcholy neorientovaného grafu s nejmenším součtem cen hran. Pokud chceš nejlevnější trasu mezi dvěma vrcholy, otevři kartu nejkratších cest.

## Postup krok za krokem

1. Kruskal: seřaď hrany podle váhy. Každý vrchol začíná ve vlastní DSU komponentě.
2. Pokud find(u)≠find(v), hranu vezmi a komponenty spoj. Jinak ji přeskoč.
3. Výsledek pro souvislý neprázdný graf musí mít N−1 hran a jednu komponentu.
4. Prim: drž nejlevnější hranu z již přidané množiny do každého nepřidaného vrcholu. Vyber minimum a aktualizuj sousedy cenou samotné hrany.
5. Borůvka: každá komponenta navrhne nejlevnější odchozí hranu, pak návrhy postupně přidávej přes DSU. Opakuj, dokud není co spojit.

## Malý příklad

Trojúhelník s cenami 2,3,10 → Kruskal vezme 2 a 3, součet 5. Nejlevnější cesta mezi konci hrany 3 však stojí 3, nikoli součet kostry.

## Co přesně upravit pro nové zadání

`kruskal(n,edges)` vrátí cenu, indexy hran a počet komponent. Povinné hrany nejdřív vlož do DSU a přičti; cyklus povinných hran znemožní kostru. Pro maximální kostru řaď sestupně. Pro povolený interval vah a pouhou existenci propojení stačí filtr + BFS/DSU.

## Čas a paměť

Kruskal O(M log M), DSU téměř konstantně amortizovaně. Prim nad maticí O(N²) je vhodný pro hustý graf; s lazy haldou O((N+M) log(N+M)). Borůvka O(M log N).

## Kdy se tento postup pokazí

Záporné váhy MST nevadí. Nesouvislý vstup vrací les, nikoli chybnou „kostru“. Při shodách Borůvka potřebuje stabilní rozhodování nebo DSU kontrolu, aby návrhy nevytvořily cyklus. DSU neumí obecné mazání hran.

## Podklady a návaznosti

[2011pal02, s. 8–27](../zdroje/prednasky/2011pal02.pdf#page=8); [kostry, úlohy 2, 7–9, 15, 18](../zdroje/cviceni/kostry.pdf#page=1).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
