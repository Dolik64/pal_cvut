# Nové zadání: co udělat, než začneš měnit C++

Cílem je vybrat **model + algoritmus + datovou strukturu**, ne poznat název staré úlohy. Příběh o letištích může být BFS, kostra, SCC i izomorfismus. Rozhoduje požadovaný výsledek a povolené operace.

## Jak se od rozhodnutí dostaneš ke kódu

Každý odkaz v tabulce níže vede na kartu s **vlastním kopírovatelným programem přímo na stránce**. Nemusíš hledat funkce ve společné hlavičce.

1. **A — Vyber variantu.** Ověř podmínky zadání. Například DFA a NFA mají jiné vstupní struktury.
2. **B — Připrav data.** Karta přesně ukáže, co vytvořit a jak přidat hranu, znak nebo hodnotu.
3. **C — Zkopíruj jeden celý program** do `main.cpp`. Obsahuje potřebné funkce i malý `main`; nepotřebuje další naše soubory.
4. **D — Změň ukázková data a výstup.** Nejdřív spusť dodanou ukázku, potom nahraď pouze vyznačené načítání a zavolej uvedenou funkci.

Programy jsou samostatné ukázky konkrétních variant, ne automatické řešiče libovolného zadání. Popis varianty říká i to, které operace připravené nejsou. **Nekopíruj dva celé programy do jednoho souboru** — měl bys dvakrát `main` a často i stejné datové typy.

### Jakou reprezentaci grafu vytvořit

- **BFS / DFS / SCC:** seznam sousedů; karta má přesný zápis vložení hrany.
- **Dijkstra / 0–1 BFS:** seznam sousedů s cenou každé hrany.
- **Kruskal:** seznam hran `(odkud, kam, cena)`; sousednost pro něj vytvářet nemusíš.
- **Malý izomorfismus:** matice sousednosti, protože se často ptáme, zda konkrétní dvojice má hranu.

Matice není univerzální první krok: N² položek může zabrat příliš paměti. Kód na každé kartě už používá odpovídající reprezentaci.

## Prvních deset minut

1. **0–2 min: přepiš výstup.** Máš vypsat ano/ne, počet, cenu, délku, konkrétní cestu/slovo, nebo všechny výsledky? Co přesně znamenají shody a „nejmenší“?
2. **2–4 min: vypiš omezení.** N, M, délky řetězců, velikost abecedy, počet dotazů, rozsah čísel, čas a paměť. Zapiš i součty velikostí přes všechny testy.
3. **4–6 min: popiš stav.** „Jsem ve vrcholu v a použil jsem k výjimek.“ „Přečetl jsem prefix a automat je ve stavu q.“ Dvě historie spoj jen tehdy, mají-li stejné možné pokračování.
4. **6–8 min: vyber větev níže.** Přečti i podmínky, za kterých algoritmus nefunguje. Ověř je větou ze zadání.
5. **8–10 min: proveď malý ruční příklad.** Napiš 3–5 stavů a přechodů, očekávaný výsledek, počet stavů pro maximum vstupu. Teprve teď kopíruj kód.

Deset minut je organizační pomůcka, ne povinný časový limit. Jestli ještě nevíš, co buňka/stav znamená, změny kódu budou náhodné.

## Rozhodovací tabulka

| Co skutečně potřebuji | Co musí platit | Otevři | Co nezaměnit |
|---|---|---|---|
| Nejmenší počet kroků | Stejná cena každého přechodu | [BFS](algoritmy/bfs.md) | Různé kilometry nejsou jeden krok |
| Nejlevnější cesta mezi místy | Ceny ≥0 | [Dijkstra / 0–1 BFS](algoritmy/cesty.md) | Nuly dovoleny, záporné ne |
| Nejlevněji propojit všechny uzly | Neorientovaný graf, součet cen vybraných hran | [Kruskal + DSU — minimální kostra](algoritmy/mst.md) | Trasa ≠ síť |
| Vzájemně dosažitelné skupiny | Orientovaný graf | [SCC](algoritmy/scc.md) | Jedno BFS nestačí |
| Maximum/počet po závislostech | Acyklický graf | [DAG DP](algoritmy/dag.md) | Nejdelší cesta v obecném grafu je jiný problém |
| Projít všechny hrany právě jednou | Stupně a souvislost Eulerova tahu | [Euler](algoritmy/euler.md) | Všechny vrcholy právě jednou = Hamilton |
| Stejný tvar stromu | Opravdu strom, stanov kořen/barvy/pořadí | [Stromový typ](algoritmy/strom_iso.md) | Stupně nejsou certifikát |
| Najít malou síť uvnitř větší | Malý vzor a zvládnutelný počet kandidátů | [Izomorfismus](algoritmy/graf_iso.md) | Indukovaný podgraf kontroluje i nehrany |
| Více pravidel nad stejným slovem | Konečná paměť, společná abeceda | [Produkt DFA](algoritmy/produkt.md) | Součin velikostí může být velký |
| Přijímá automat slovo? | NFA může mít více aktivních stavů | [Simulace](algoritmy/automaty.md) | Epsilon nepřečte znak |
| Nejkratší/nejdelší přijímané slovo | Urči konečnost, lexikografickou podmínku | [Slova](algoritmy/slova.md) | Nejkratší ≠ čistě lexikograficky nejmenší |
| Přesné výskyty jednoho vzoru | Souvislý podřetězec | [KMP / BM](algoritmy/presne.md) | Podposloupnost může vynechávat znaky |
| Přesné výskyty mnoha vzorů | Slovník, součet délek se vejde | [Aho–Corasick](algoritmy/aho.md) | Terminální suffixy a překryvy |
| Přibližné shody | Přesně definované povolené editace | [Vzdálenosti](algoritmy/editace.md) | Hamming neumožňuje posun znaků |
| K-tý objekt / pořadí | Přesně určené lexikografické pořadí | [Rank/unrank](algoritmy/rank.md) | Negeneruj všechny předchůdce |
| Všechny malé podmnožiny | 2^N / C(N,k) skutečně proveditelné | [Generování](algoritmy/kombinace.md) | Malý vstup může mít obrovský výstup |
| LCG s maximální periodou | Lineární rekurence modulo m | [LCG](algoritmy/lcg.md) | Lehmer a smíšený LCG mají jiné podmínky |
| Nejbližší bod | Geometrická dolní mez vzdálenosti | [k-d strom](algoritmy/kd.md) | Nejhorší čas nemusí být logaritmický |
| Opakovaně minimum / dynamický slovník | Jaké operace jsou potřeba? | [Haldy](algoritmy/haldy.md), [hledání](algoritmy/hledani.md) | Datová struktura sama neurčí algoritmus |

## Chci nejlevněji propojit celou síť → Kruskal + DSU

**Poznávací věta:** „Vyber kabely/silnice tak, aby se všechna místa propojila a součet cen vybraných spojení byl nejmenší.“ Spojení jsou obousměrná. Pokud hledáš kostru, výsledná síť nemá cyklus. U nezáporných cen lze nejlevnější propojení vždy zvolit jako kostru.

1. Zapiš každé povolené spojení jako hranu `(odkud, kam, cena)`.
2. Seřaď hrany od nejlevnější. Každé místo zatím tvoří vlastní skupinu.
3. Vezmi hranu, pouze pokud spojuje dvě různé skupiny; skupiny spoj pomocí **DSU**. Jinak by hrana uzavřela cyklus.
4. Pro N míst potřebuješ N−1 přijatých hran. Pokud po projití všech hran zbývá více skupin, všechna místa propojit nelze.
5. Součet cen ukládej do `long long`. Hlavní cena výpočtu je řazení M hran: **O(M log M)**; paměť **O(N+M)**.

**Ruční příklad:** A–B stojí 2, B–C stojí 3, A–C stojí 10. Vezmi A–B a B–C; všechna místa propojíš za 5. Hranu A–C přeskoč, protože A a C už patří do stejné skupiny.

**Nezaměň s Dijkstrou:** ta hledá nejlevnější cestu ze startu. Kruskal minimalizuje cenu celé vybrané sítě. Pro jednosměrná spojení běžný Kruskal neplatí. Má-li zadání další pravidla, například povinné hrany nebo cestu bez vzdalování od hlavního města, nejprve je zapracuj do modelu. Záporné váhy jsou pro minimální kostru v pořádku; pokud zadání dovoluje libovolné cykly a chce jen nejlevnější propojený podgraf, mohou být záporné hrany navíc výhodné a samotná kostra už nestačí.

**Kam kliknout:** [podrobný postup a varianty](algoritmy/mst.md) · [funkce `kruskal` v C++ modulu](sablony/grafy.hpp) · [celý samostatný program Náhradní propojení](skripta/cpp/01_nahradni_propojeni.cpp) a jeho [vysvětlení](skripta/navody/01_nahradni_propojeni.md). Poslední program řeší navíc poruchu hrany; pro nové zadání si ověř, kterou část skutečně potřebuješ.

## Čtyři testy správnosti zvoleného postupu

**Test stavu.** Mohou dvě cesty vést do stejného uloženého stavu, ale jedna má ještě povolenou operaci, kterou druhá vyčerpala? Pokud ano, stav je neúplný. Příklad: `(v,used)` místo samotného v.

**Test optimality.** Proč smím zahodit horší cestu do stejného stavu? Musí mít stejná možná pokračování a horší dosavadní cenu. Dijkstra navíc potřebuje nezáporné přírůstky. Greedy potřebuje výměnný argument; „vypadá rozumně“ nestačí.

**Test počítání.** Počítám objekty, cesty nebo jejich popisy? Dvě akceptující cesty NFA mohou označovat stejné slovo. Více izomorfismů může používat stejnou množinu uzlů. Pokud se popisy překrývají, prosté sčítání nadhodnocuje.

**Test velikosti.** Spočítej skutečný součin dimenzí: N·Q, L·N, 2^N·N, nikoli jen největší vstupní číslo. Do ceny zahrň řazení, kopírování, vnitřní smyčky a velikost výstupu.

## Jak odhadnout, zda se to vejde

| Konstrukce | Konkrétní velikost | Důsledek |
|---|---|---|
| N² buněk pro N=100 000 | 10 miliard | Už 1 byte/buňku je přibližně 9,3 GiB; obvykle vyloučeno |
| DP[mask][last], N=20 | 20 971 520 buněk | long long přibližně 160 MiB pouze data |
| DP pro dva řetězce délky 10 000 | 100 milionů přechodů | Paměť lze válcovat, čas tím nezmizí |
| Produkt dvou automatů po 2 000 stavech, abeceda 26 | 104 milionů přechodů | int tabulka přibližně 397 MiB bez dalších polí |
| Permutace 12 prvků | 479 001 600 | I levná kontrola každé je náročná |

Neexistuje spolehlivá univerzální tabulka „N ⇒ algoritmus za sekundu“. Hardware zatím neznáme. Čas ověř na stejném řádu velikosti vstupu, paměť počítej z typů a rezervy pro kontejnery. [Kontrola programu](KONTROLA.md) obsahuje postup měření.

## Jak počítat složitost, když je kód už napsaný

O(g(N)) je horní asymptotický odhad, Ω(g(N)) dolní a Θ(g(N)) obojí. Nejde o přesné sekundy. Více nezávislých parametrů ponech ve vzorci: grafový průchod O(N+M), řetězcová DP O(L₁L₂).

- Smyčka i=1..N s prací i kroků: 1+2+…+N = Θ(N²), přestože vnější smyčka běží jen Nkrát.
- Dvě smyčky k,m=1..N s prací k+m: Θ(N³). S prací k·m: Θ(N⁴).
- Půlení intervalu má Θ(log N) iterací; uvnitř může být ještě lineární kontrola, pak celkem O(N log N).
- Dva vnořené cykly přes sousedy nejsou automaticky O(N²): součet stupňů je M v orientovaném, 2M v neorientovaném grafu.
- Amortizovaná cena hodnotí celou posloupnost operací. Zvětšení vector může stát Θ(N), ale geometrické zvětšování dává amortizovaně O(1) za push_back. To není stejný pojem jako očekávaný čas náhodného skip listu.

Zdroj a příklady: [cv01pomalu](zdroje/cviceni/cv01pomalu.pdf#page=1), [pal01_2025, s. 5–12](zdroje/prednasky/pal01_2025.pdf#page=5).

## Když žádná větev nesedí

1. Vrať se k [modelování](algoritmy/model.md) a [odvození DP](algoritmy/dp.md).
2. Hledej kombinaci známých kroků: zpracování vstupu → nový graf/stavy → hlavní algoritmus → rekonstrukce.
3. Napiš pomalý přesný řešič pro malé vstupy. Dá ti referenci i tehdy, když časový limit nesplní.
4. Zkus malý parametr: počet výjimek, vzorových uzlů, chybných znaků. Je-li malý, může být exponenciální pouze tato část.
5. Pokud jsou potřebné jiné oblasti (např. tok v síti), tento balíček pro ně nemá hotový modul. Nevnucuj úloze nejpodobnější existující kartu.

## Zkouškový pracovní list

Před kódováním si vyplň těchto devět řádků do komentáře:

```text
Vystup a co se optimalizuje:
Maxima vstupu a limit:
Stav znamena:
Start(y):
Cil(e):
Prechod a jeho cena:
Algoritmus a proc splnuje jeho predpoklady:
Pocet stavu / prechodu / odhad pameti:
Tri testy: minimum / nelze / zakerna shoda:
```
