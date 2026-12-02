# Sbírka algoritmů PAL

34 karet podle problémů. Každá obsahuje rozpoznání, kroky, příklad, úpravy, složitost, chyby a odkazy do dodaných podkladů. **C++ modul** označuje dostupný otestovaný stavební kámen, nikoli hotové řešení všech variant na kartě. **Postup / pseudokód** znamená návod bez samostatného nového modulu.

Pro nové zadání začni [diagnostikou](DIAGNOSTIKA.md). Pro kód otevři [návod k šablonám](SABLONY.md).

## Diagnostika

| Karta | K dispozici |
|---|---|
| [01 · Převod příběhu na stav a přechod](algoritmy/model.md) | Postup / pseudokód |
| [33 · Jak odvodit DP a nesplést stav](algoritmy/dp.md) | Postup / pseudokód |
| [34 · Nepřekrývající se výskyty a intervalové plánování](algoritmy/intervaly.md) | Postup / pseudokód |

## Grafy

| Karta | K dispozici |
|---|---|
| [02 · BFS, více zdrojů a dosažitelnost](algoritmy/bfs.md) | C++ modul |
| [03 · DFS, návrat z uzlu a detekce cyklu](algoritmy/dfs.md) | C++ modul |
| [04 · Dijkstra a 0–1 BFS](algoritmy/cesty.md) | C++ modul |
| [05 · Topologické pořadí a DP na DAG](algoritmy/dag.md) | C++ modul |
| [06 · Silné komponenty a kondenzace](algoritmy/scc.md) | C++ modul |
| [07 · DSU, Kruskal, Prim a Borůvka](algoritmy/mst.md) | C++ modul |
| [08 · Eulerův tah versus Hamiltonova cesta](algoritmy/euler.md) | C++ modul |

## Stromy a izomorfismus

| Karta | K dispozici |
|---|---|
| [09 · Izomorfismus stromů, centra a certifikát](algoritmy/strom_iso.md) | C++ modul |
| [10 · Izomorfismus malých grafů a backtracking](algoritmy/graf_iso.md) | Postup / pseudokód |

## Automaty

| Karta | K dispozici |
|---|---|
| [11 · DFA, NFA, epsilon a determinizace](algoritmy/automaty.md) | C++ modul |
| [12 · Produkt automatů a více podmínek najednou](algoritmy/produkt.md) | C++ modul |
| [13 · Nejkratší slovo, konečnost a nejdelší slovo](algoritmy/slova.md) | C++ modul |
| [14 · Regulární výraz → NFA a operace s jazyky](algoritmy/regex.md) | Postup / pseudokód |

## Řetězce

| Karta | K dispozici |
|---|---|
| [15 · Přesné hledání: KMP a Boyer–Moore](algoritmy/presne.md) | C++ modul |
| [16 · Trie a Aho–Corasick pro slovník](algoritmy/aho.md) | C++ modul |
| [17 · Hamming, Levenshtein a hledání s chybami](algoritmy/editace.md) | C++ modul |
| [18 · Bitové automaty a Shift-And](algoritmy/bity.md) | Postup / pseudokód |

## Kombinatorika

| Karta | K dispozici |
|---|---|
| [19 · Podmnožiny, permutace a prohledávání](algoritmy/kombinace.md) | Postup / pseudokód |
| [20 · Rank a unrank bez vypisování předchůdců](algoritmy/rank.md) | C++ modul |
| [21 · Grayův kód a přírůstkové vyhodnocení](algoritmy/gray.md) | C++ modul |

## Čísla

| Karta | K dispozici |
|---|---|
| [22 · Síto, faktorizace a modulární aritmetika](algoritmy/prvocisla.md) | C++ modul |
| [23 · LCG, Lehmer, perioda a primitivní kořen](algoritmy/lcg.md) | C++ modul |
| [24 · Cykly, náhodný výběr, Miller–Rabin a rho](algoritmy/nahoda.md) | C++ modul |

## Datové struktury

| Karta | K dispozici |
|---|---|
| [25 · Binární hledání, řazené pole a slovník](algoritmy/hledani.md) | Postup / pseudokód |
| [26 · Binární, d-ární, binomiální a Fibonacciho halda](algoritmy/haldy.md) | Postup / pseudokód |
| [27 · BST, AVL a váhové vyvažování](algoritmy/avl.md) | Postup / pseudokód |
| [28 · Červenočerný strom a splay](algoritmy/rb_splay.md) | Postup / pseudokód |
| [29 · B-strom, B+ a 2–3–4 strom](algoritmy/bstrom.md) | Postup / pseudokód |
| [30 · Skip list a pořadové statistiky](algoritmy/skip.md) | Postup / pseudokód |
| [31 · Binární trie a Patricia](algoritmy/patricia.md) | Postup / pseudokód |
| [32 · k-d strom a nejbližší soused](algoritmy/kd.md) | Postup / pseudokód |
