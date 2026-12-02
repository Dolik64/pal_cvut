# 08 · Eulerův tah versus Hamiltonova cesta

**Grafy · C++ modul**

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
