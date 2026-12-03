# Mapa dodaného předmětu a původ materiálů

Zpracovaný soubor podkladů má **44 dokumentů: 25 přednáškových PDF, 18 materiálů ke cvičení a nová 85stránková skripta**. Příručka propojuje přednášková témata s 34 algoritmickými kartami. Nová [skripta krok za krokem](SKRIPTA.md) navíc obsahují všech 16 rozebraných úloh v C++ s českými komentáři. Starší a novější verze podkladů nejsou automaticky aktuální oficiální sylabus ani pokyny ke zkoušce.

V každé kartě jsou konkrétní zdroje a stránky. Číslo stránky znamená fyzickou stránku PDF od 1, ne vždy číslo vytištěné na slidu (některé prezentace je mají posunuté). DOC/DOCX mají přiloženou odvozenou PDF podobu pro pohodlné čtení offline; její zalomení se může lišit od původního Wordu. Originály zůstávají vedle PDF. Kontrolní součty a původ jsou v `zdroje/index.json`.

Při zpracování byl použit text všech dokumentů a vybrané obrazové stránky. Obrázkové animace nejsou v kartách překreslené snímek po snímku. U detailních stromových operací proto odkazy směřují přímo na původní postupy. Karty nenahrazují každou vyřešenou úlohu ze cvičení: poskytují algoritmické návody a místa, kde se liší varianty.

## Rozsah pokrytí

| Oblast | Použitelné C++ moduly | Návody bez vlastního nového modulu |
|---|---|---|
| Grafy | BFS, 0–1 BFS, Dijkstra, topologie, SCC, DSU, Kruskal, Euler | Prim/Borůvka varianty, mosty, Hamilton DP |
| Tvar sítí | Izomorfismus neobarvených stromů | Malé obecné grafy s odkazem na archivní backtracking |
| Automaty | NFA s epsilon, produkt DFA, nejkratší slovo | Regex konstrukce, determinizace, konečnost/nejdelší slovo |
| Text | KMP, Aho, Hamming, Levenshtein/Insert-Delete DP | Boyer–Moore, bitové hledání |
| Kombinatorika | Rank/unrank permutací i k-podmnožin, Gray | Generování/backtracking, intervalová DP |
| Čísla | Síto, rozklad dělením, modulární aritmetika, LCG, řád, Floyd | Miller–Rabin/rho recept; BBS je rekurence x² mod m, Floyd může měřit její cyklus |
| Struktury | Praktické použití STL a haldy v Dijkstrovi | Vlastní AVL/RB/B/B+/splay/skip list, binomiální/Fibonacciho halda, trie/Patricia, k-d |

KMP, obecné modelování stavů a intervalové plánování jsou doplnění pro praktické řešení. Nejsou prezentovány jako samostatná dodaná přednáška. Geometrické, číselné a stromové recepty nejsou univerzálním hotovým řešičem každého zadání.

## Všechny podklady

| Dokument (kliknutím PDF) | Složka | Kam patří |
|---|---|---|
| [2011pal01.pdf](zdroje/prednasky/2011pal01.pdf) | prednasky | Asymptotika, reprezentace grafů, BFS/DFS → karty 01–03 |
| [2011pal02.pdf](zdroje/prednasky/2011pal02.pdf) | prednasky | DFS, topologie, MST, DSU → 03, 05, 07 |
| [2011pal03a.pdf](zdroje/prednasky/2011pal03a.pdf) | prednasky | Vyhledávání, BST, AVL, váhové vyvažování → 25, 27 |
| [2011pal03c.pdf](zdroje/prednasky/2011pal03c.pdf) | prednasky | RB a B-stromy → 28–29 |
| [2012pal03.pdf](zdroje/prednasky/2012pal03.pdf) | prednasky | SCC, Euler, Hamilton → 06, 08 |
| [automata101.pdf](zdroje/prednasky/automata101.pdf) | prednasky | Základy automatů, rozpoznávání řetězců → 11, 15 |
| [binary_heap_py.pdf](zdroje/prednasky/binary_heap_py.pdf) | prednasky | Binární halda a operace → 26 |
| [binomial_heap_py.pdf](zdroje/prednasky/binomial_heap_py.pdf) | prednasky | Binomiální halda, obrazové příklady → 26 |
| [combi_notes.pdf](zdroje/prednasky/combi_notes.pdf) | prednasky | Permutace, podmnožiny, rank/unrank, Gray → 19–21 |
| [heap_probem.pdf](zdroje/prednasky/heap_probem.pdf) | prednasky | Změna priority, staré záznamy ve frontě → 04, 26 |
| [mst3.pdf](zdroje/prednasky/mst3.pdf) | prednasky | Prim/Dijkstra, DSU, Kruskal, amortizace → 04, 07, 26 |
| [pal01_2025.pdf](zdroje/prednasky/pal01_2025.pdf) | prednasky | Asymptotika, BFS/DFS, DAG a nejdelší cesta → 01–03, 05 |
| [pal04.pdf](zdroje/prednasky/pal04.pdf) | prednasky | Binární/d-ární/binomiální/Fibonacciho halda → 26 |
| [pal06.pdf](zdroje/prednasky/pal06.pdf) | prednasky | Podmnožiny, rank/unrank, Gray, permutace → 19–21 |
| [pal07.pdf](zdroje/prednasky/pal07.pdf) | prednasky | Izomorfismus grafů, certifikáty stromů → 09–10 |
| [pal07_2015.pdf](zdroje/prednasky/pal07_2015.pdf) | prednasky | LCG, Lehmer, BBS, prvočísla, Miller–Rabin, rho → 22–24 |
| [pal09_2025.pdf](zdroje/prednasky/pal09_2025.pdf) | prednasky | Slovníkové automaty, Aho, editace, Boyer–Moore → 15–18 |
| [paska08b.pdf](zdroje/prednasky/paska08b.pdf) | prednasky | DFA/NFA, determinizace, regex, epsilon, hledání → 11–14, 17 |
| [paska09.pdf](zdroje/prednasky/paska09.pdf) | prednasky | Operace jazyků, Hamming/Levenshtein, bitové automaty → 12, 17–18 |
| [paska11_0.pdf](zdroje/prednasky/paska11_0.pdf) | prednasky | BST/AVL a rotace → 27 |
| [paska11a.pdf](zdroje/prednasky/paska11a.pdf) | prednasky | Skip list a pořadové statistiky → 30 |
| [paska11b.pdf](zdroje/prednasky/paska11b.pdf) | prednasky | B/B+ stromy, varianty změn → 29 |
| [paska12b.pdf](zdroje/prednasky/paska12b.pdf) | prednasky | Splay a 2–3–4 strom → 28–29 |
| [paska13.pdf](zdroje/prednasky/paska13.pdf) | prednasky | K-d strom, minimum osy, mazání, nejbližší soused → 32 |
| [paska13trie.pdf](zdroje/prednasky/paska13trie.pdf) | prednasky | Binární trie a Patricia → 31 |
| [ata1.docx](zdroje/cviceni/ata1.pdf) | cviceni | Jazyky, regex, konstrukce automatů a hranice regularity → 11–14 |
| [ata2.docx](zdroje/cviceni/ata2.pdf) | cviceni | Operace jazyků, konečnost, editovací automaty → 12–14, 17 |
| [ata3.docx](zdroje/cviceni/ata3.pdf) | cviceni | Hamming/Levenshtein DP, slovník, bitový paralelismus → 16–18, 33 |
| [cv01.docx](zdroje/cviceni/cv01.pdf) | cviceni | Asymptotické odhady → diagnostika a kontrola složitosti |
| [cv01pomalu.docx](zdroje/cviceni/cv01pomalu.pdf) | cviceni | Asymptotika pomalu, cykly a počty operací → diagnostika |
| [cv11_2015.docx](zdroje/cviceni/cv11_2015.pdf) | cviceni | Skip list, B-stromy → 29–30 |
| [cv13mb.docx](zdroje/cviceni/cv13mb.pdf) | cviceni | Tvar stromů, B/B+, k-d → 09, 29, 32 |
| [cv13nyni.docx](zdroje/cviceni/cv13nyni.pdf) | cviceni | Splay, RB, B/B+ → 28–29 |
| [cv14_2017.docx](zdroje/cviceni/cv14_2017.pdf) | cviceni | Binární trie a Patricia → 31 |
| [cvbvsetsplay.docx](zdroje/cviceni/cvbvsetsplay.pdf) | cviceni | AVL a operace nad stromy → 27–28 |
| [cviso-1.doc](zdroje/cviceni/cviso-1.pdf) | cviceni | Izomorfismus, stromové certifikáty → 09–10 |
| [cvorigfy.doc](zdroje/cviceni/cvorigfy.pdf) | cviceni | SCC, kondenzace, cesty, Euler/Hamilton → 05–06, 08 |
| [cvrndprimes.docx](zdroje/cviceni/cvrndprimes.pdf) | cviceni | Náhodný výběr, LCG, síto, GCD, modulární mocnění → 22–24 |
| [fibonacci.pdf](zdroje/cviceni/fibonacci.pdf) | cviceni | Fibonacciho halda, dlouhá obrázková animace → 26 |
| [haldy.docx](zdroje/cviceni/haldy.pdf) | cviceni | Operace a složitost hald → 26 |
| [kombi1.pdf](zdroje/cviceni/kombi1.pdf) | cviceni | Rank/unrank a kombinatorické generování → 19–21 |
| [kostry.doc](zdroje/cviceni/kostry.pdf) | cviceni | MST varianty, povinné hrany, změny vah → 07 |
| [stromy0.docx](zdroje/cviceni/stromy0.pdf) | cviceni | AVL mazání a rotace → 27 |

| [pal_skripta.pdf](zdroje/pal_skripta.pdf) | Dodatečný zdroj | 16 úloh s rozbory, zpracovaných do samostatné sekce [Skripta v C++](SKRIPTA.md) |
