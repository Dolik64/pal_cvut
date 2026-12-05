# 08 · Eulerův tah versus Hamiltonova cesta

## A. Rozpoznej úlohu

Máš projet každou hranu přesně jednou v neorientovaném grafu. Ukázka dovoluje paralelní hrany a smyčky.

## B. Připrav seznam hran

Pro vrcholy 0 až n−1 použij `std::vector<std::pair<int, int>> edges;` a `edges.emplace_back(u, v);` jednou za každou hranu, včetně smyčky. Druhý směr si program doplní sám se stejným ID hrany.

## C. Zkopíruj do main.cpp

<!-- CPP: postupy/euler.cpp -->

## D. Uprav main a výstup

1. Nahraď `n = 2` a dvě ukázkové hrany načtením vstupu. Zavolej `auto tah = euler(n, edges);`.
2. Když `!tah`, tah neexistuje. Jinak `*tah` obsahuje vrcholy v pořadí průchodu, u neprázdného seznamu hran tedy `M + 1` vrcholů. Pro okruh navíc po kontrole neprázdnosti výsledku použij `tah->front() == tah->back()`. Případ prázdného grafu vypiš podle zadání.
3. Ukázka s dvěma paralelními hranami vypíše `1 0 1`. Pokud zadání chce ID hran, musíš při vkládání vrcholu na zásobník uložit i ID příchozí hrany a při odebrání ho zapsat do výsledku vedle vrcholu. Na konci obě posloupnosti obrať, start žádnou příchozí hranu nemá.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

„Každou hranu právě jednou“ znamená Euler. „Každý vrchol právě jednou“ je Hamilton a obecně vyžaduje výrazně dražší hledání.

## Postup krok za krokem

1. Neorientovaný Euler: všechny nenulové stupně v jedné komponentě a právě 0 nebo 2 liché stupně.
2. Při dvou lichých začni v jednom z nich, jinak v libovolném vrcholu s hranou.
3. Hierholzer: jdi po dosud nepoužité hraně a ukládej vrcholy na zásobník. Když žádná hrana nezbývá, vrchol odeber do výsledku.
4. Každá hrana má jediné ID, sdílené oběma směry. Smyčka zvyšuje stupeň o 2.
5. Výsledek otoč a ověř délku M+1; tím odhalíš i neprojetou oddělenou komponentu.

## Malý příklad

Dvě paralelní hrany 0–1 dovolují tah 0,1,0. Jedna matice bool by je slila a dala chybný výsledek.

## Co přesně upravit pro nové zadání

`euler(n,edges)` je neorientovaná varianta. Pro orientovanou vlož hranu jednou, vyžaduj out−in=1 u startu, −1 u konce, jinak 0 (nebo všude 0); po průchodu opět ověř M+1. Pro Hamiltona použij pro malé N DP[mask][last], přidávej jen nenavštívené sousedy.

## Čas a paměť

Euler O(N+M). Hamiltonovská masková DP O(2^N·N²), paměť O(2^N·N); pro velká N to není použitelné.

## Kdy se tento postup pokazí

Běžná DFS s visited[vertex] Eulerův tah neudělá. Dva izolované vrcholy bez hran nevadí pokrytí všech hran, ale mohou vadit jiné podmínce zadání.

## Podklady a návaznosti

[2012pal03, s. 81–106](../zdroje/prednasky/2012pal03.pdf#page=81); [cvorigfy 2, 3, 10, 11](../zdroje/cviceni/cvorigfy.pdf#page=1).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
