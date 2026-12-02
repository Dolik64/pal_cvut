# Jak použít nové C++ moduly

Moduly v `sablony/` jsou stavební kameny, nikoli program rozpoznávající zadání. Potřebují tvé načtení vstupu, model a výstup. Vše běží bez AI, internetu a externích knihoven za běhu; cílem je GCC/Clang s C++17. `bits/stdc++.h` a `__uint128_t` nejsou přenosné na každý překladač.

## Nejkratší cesta od karty k odevzdání

1. Přečti na kartě předpoklady. Všechny vrcholy a pozice modulů se číslují od nuly.
2. Zkopíruj `sablony/start.cpp` a potřebnou hlavičku do jedné pracovní složky. Pro grafový příklad stačí `grafy.hpp`.
3. Změň načítání podle NOVÉHO zadání. Každé `--u` znamená převod z 1..N; vstup 0..N−1 ho nesmí mít.
4. Sestav data přesně podle orientace, vah a pravidel. Volej funkci. Převeď její návratovou hodnotu do formátu zadání.
5. Přelož a vyzkoušej ruční příklad. Hlavičky zahrnuj nad `main`, nikoli uvnitř něj.
6. Před odevzdáním vytvoř jediný soubor pomocí nástroje níže, pokud systém přijímá pouze `main.cpp`.

```bash
g++ -std=c++17 -O2 -Wall -Wextra sablony/start.cpp -o program
printf '4 3 1 4\n1 2\n2 3\n3 4\n' | ./program
# Vysledek je 3.
python3 tools/jeden_soubor.py sablony/start.cpp main.cpp
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o odevzdani
```

Nástroj vkládá lokální `#include "..."` přímo do výstupu, řeší každou hlavičku jednou a ponechá standardní includes. Při již existujícím cíli odmítne přepsání; zvol jiné jméno. Lze také ručně zkopírovat obsah potřebné hlavičky nad main a odstranit její lokální include a pragma once.

## Co je v které hlavičce

| Modul | Funkce / třídy | Význam návratové hodnoty |
|---|---|---|
| [grafy.hpp](sablony/grafy.hpp) | bfs, dijkstra, zero_one_bfs | Paths: d, parent; INF = nedosažitelné |
| [grafy.hpp](sablony/grafy.hpp) | restore_path, topological | Cesta; optional pořadí, nullopt = cyklus |
| [grafy.hpp](sablony/grafy.hpp) | scc | id uzlů, count, deduplikovaný DAG |
| [grafy.hpp](sablony/grafy.hpp) | DSU, kruskal | Minimální les: součet, indexy hran, komponenty |
| [grafy.hpp](sablony/grafy.hpp) | euler | optional seznam vrcholů neorientovaného tahu |
| [stromy.hpp](sablony/stromy.hpp) | centers, tree_isomorphic | Centra a přesná shoda neobarvených stromů |
| [automaty.hpp](sablony/automaty.hpp) | shortest_word, complete, product | Slovo v indexech abecedy; DFA |
| [automaty.hpp](sablony/automaty.hpp) | NFA, closure, accepts | Přesná simulace včetně epsilon |
| [retezce.hpp](sablony/retezce.hpp) | kmp, hamming_matches | Starty výskytů od nuly |
| [retezce.hpp](sablony/retezce.hpp) | edit_row | Ceny podle hranic textu j=0..N |
| [retezce.hpp](sablony/retezce.hpp) | Aho | Výskyty (poslední znak, ID) |
| [cisla.hpp](sablony/cisla.hpp) | sieve, factor, mul_mod, pow_mod | Prvočísla, rozklad, zbytek |
| [cisla.hpp](sablony/cisla.hpp) | full_period_lcg, prime_order, cycle | Plná perioda, řád, (předperioda,perioda) |
| [kombinatorika.hpp](sablony/kombinatorika.hpp) | perm/subset_rank/unrank, gray/gray_rank | Rank od 0, hodnoty od 0 |

V kódu používej `pal::bfs`, `pal::DFA` atd. Všechny hlavičky lze zahrnout současně. Výjimky u některých funkcí chrání vybrané předpoklady; nevalidují kompletní vstup. Neplatné ID vrcholu nebo nesprávná velikost tabulky zůstávají chybou volajícího.

## Ukázka práce s výsledkem

```cpp
auto r = pal::dijkstra(g, {source});
if (r.d[target] == pal::INF) {
    cout << -1 << '\n'; // jen pokud nove zadani pozaduje -1
} else {
    cout << r.d[target] << '\n';
    auto path = pal::restore_path(r, target);
    // Vypis cestu pouze pokud ji zadani vyzaduje.
}
```

```cpp
pal::Aho dictionary;
vector<string> patterns = {"aba", "ba"};
for (int i=0; i<(int)patterns.size(); ++i) dictionary.add(patterns[i], i);
dictionary.build();
for (auto [end, id] : dictionary.matches("ababa")) {
    int start = end + 1 - patterns[id].size();
    // Interval je [start,end+1). Zde ho dalsi cast ulohy zpracuje.
}
```

## Co lze měnit bez přepisování algoritmu

| Potřeba | Změň | Zachovej |
|---|---|---|
| Orientovaný místo neorientovaného grafu | Vkládání hran | Vnitřní BFS/Dijkstra |
| Více zdrojů | Seznam startů | Relaxace a frontu |
| Cesta s jednou výjimkou | Stav a generování sousedů | Algoritmus dle vah |
| Barvy stromu | Klíč kanonického typu | Sdílený slovník a postorder |
| Jiná abeceda DFA | Mapování znaků a sloupce | Význam start/final |
| Počet shod místo jejich seznamu | Agregaci výstupu | Pravidla překryvů a suffixů |
| Přesně k namísto nejvýše k | Význam stavu/cíle | Nejde obecně jen změnit nerovnost |

## Poctivé hranice balíčku

Nové otestované moduly pokrývají běžné stavební kroky. Vlastní AVL/RB/B/B+/splay/skip list, Fibonacciho halda, k-d strom, parser regexů, obecná determinizace a bitové editovací automaty mají v kartách implementační recepty, **ne hotové nové moduly**. Tyto kapitoly obsahují odkazy na přesné přednáškové postupy. Když nové zadání vyžaduje přímo jejich tvar či operace, musíš je implementovat podle příslušné varianty.

Archivní programy jsou samostatné a mají vlastní omezení. Chain Cutting zůstává přesnou referencí pouze pro malé vstupy. Žádné místní testování není potvrzením úspěchu v neveřejných testech BRUTE.
