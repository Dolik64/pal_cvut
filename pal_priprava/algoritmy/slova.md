# 13 · Nejkratší slovo, konečnost a nejdelší slovo

## A — Rozhodni variantu

- **DFA, minimum podle délky a potom lexikograficky** → použij první program a zavolej `shortest_word(a)`.
- **NFA, minimum podle délky a potom lexikograficky** → použij druhý program. Hodí se i pro epsilon hrany. BFS s abecedně seřazenými hranami jednotlivých stavů NFA může vybrat chybné slovo. Po společném prefixu může být aktivních více stavů.
- **Konečnost nebo nejdelší slovo** → na DFA použij `longest_word(a)` z prvního programu. Jestli máš NFA a počet dosažitelných množin je zvládnutelný, převeď jej funkcí `determinize` z [karty automatů](automaty.md). Při velkém NFA s epsilon hranami použij silně souvislé komponenty a zkoumej produktivní cykly podle kroku D.
- **Přesná délka L** → připrav DP popsané v kroku D. Jestli zadání říká pouze „lexikograficky nejmenší“, nejprve ověř, zda také minimalizuje délku. Například v jazyce `a*b` je nejkratší slovo `b`, ale při `a < b` samotné lexikografické minimum neexistuje.

## B — Připrav vstup

Čísluj stavy od 0 a vytvoř řetězec `abeceda` v pořadí vyžadovaném zadáním. Pro `"ab"` znamená sloupec 0 znak `a` a sloupec 1 znak `b`. Pokud zadání čísluje stavy od 1, odečti jedničku při načtení startu, konců a hran.

- DFA s `n` stavy inicializuj jako `DFA a{s, vector<vector<int>>(n, vector<int>(abeceda.size(), -1)), vector<char>(n)};`. Pro hranu `u → v` po znaku s indexem `c` zapiš `a.go[u][c] = v;`.
- U NFA vytvoř `NFA a;`, nastav `a.start = s;`, pak `a.go.assign(n, vector<vector<int>>(abeceda.size()));`, `a.eps.resize(n);` a `a.final.assign(n, 0);`. Pro označenou hranu použij `a.go[u][c].push_back(v);`, pro epsilon hranu `a.eps[u].push_back(v);`.
- U obou struktur má `a.final[u] = 1;` označit každý přijímající stav.

## C — Zkopíruj tento program

### DFA · nejkratší slovo, konečnost a nejdelší slovo

<!-- CPP: postupy/slova_dfa.cpp -->

### NFA · nejkratší slovo včetně epsilon hran

<!-- CPP: postupy/slova_nfa.cpp -->

## D — Zavolej, uprav a vypiš

- V obou programech zavolej `auto word = shortest_word(a);`. Při `!word` není žádné přijímané slovo. Při `word->empty()` je odpovědí epsilon. Jinak vypiš `for (int c : *word) cout << abeceda[c];`. Způsob zápisu prázdného výsledku převezmi ze zadání.
- Pro konečnost zavolej `auto r = longest_word(a);` a zkontroluj `r.infinite`. Když je `false`, `!r.word` značí prázdný jazyk a `r.word->size()` u existujícího slova udává největší délku. Shodu délek funkce řeší lexikograficky. V ukázce má stav pasti cyklus, ale žádnou cestu do přijímajícího stavu, takže výsledky jsou `a` a `aa`.
- Při spojení s determinizací vyjdi z programu na kartě automatů. Z prvního programu na této kartě přidej `struct LongestResult`, `longest_word` a hlavičky `<optional>` a `<queue>`. Pak volej `longest_word(determinize(a))`. Pro nejkratší slovo na determinizovaném automatu přidej funkci `shortest_word` a hlavičku `<algorithm>`.
- Pro nejkratší **neprázdné** slovo nejdřív zduplikuj stavový prostor. Stav `2*u+bit` nese informaci, zda už byl přečten znak. Ze startu `2*s` vede každá označená hrana do vrstvy 1, epsilon hrana ponechá svůj bit a koncové stavy označ jen jako `2*u+1`. Pak volej stejnou funkci.
- Pro délku přesně `L` v DFA nastav `can[0][u] = a.final[u]`. Pro každý `d = 1..L` nastav `can[d][u]`, pokud existuje hrana `u → v` a `can[d-1][v]`. Jestli `can[L][a.start]` platí, vybírej od startu v každém kroku nejmenší znak vedoucí do stavu s platnou hodnotou pro zbývající délku. Když chceš pouze rozhodnout existenci, stačí dvě vrstvy.
- Pro konečnost velkého epsilon-NFA ponech průnik stavů dosažitelných ze startu a stavů, z nichž lze dojít do konce. Počítej přitom i epsilon hrany. V tomto podgrafu stačí označená hrana uvnitř jedné silně souvislé komponenty pro nekonečný jazyk. Při konečném jazyce stáhni komponenty do DAG a při DP na nejdelší cestu počítej epsilon hranu za 0, označenou hranu za 1.

DFA funkce procházejí tabulku v čase `O(n·|Σ|)`. NFA funkce používá zpětné 0–1 BFS a při každém kroku drží množinu stavů pro dosavadní prefix. Každý stav zpracovává pouze ve vrstvě dané jeho vzdáleností. Čas je `O(n·(1+|Σ|)+E)`, kde `E` počítá všechny skutečné hrany. DP pro přesnou délku v DFA potřebuje čas `O(L·n·|Σ|)`.

[Obousměrná slova](../skripta/navody/12_obousmerna_slova.md) · [Words with Prefix](../karty/words_prefix.md)
