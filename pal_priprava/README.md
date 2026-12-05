# PAL: od nového zadání k řešení

**Přímé postupy A–D:** všech 34 algoritmických karet teď obsahuje konkrétní samostatný C++ program přímo v HTML, přípravu vstupních dat a přesné volání. Začni [Novým zadáním](DIAGNOSTIKA.md). Rozsah podporovaných variant je uveden u každého programu.

**Nově: [Skripta krok za krokem v C++](SKRIPTA.md)** — všech 16 úloh z dodaných skript, vysvětlení bez předpokládané znalosti pojmů, samostatné programy s českými komentáři a ukázkové vstupy. Začni [návodem k prvnímu spuštění](SKRIPTA_ZACNI.md). [Přehled oprav](SKRIPTA_OPRAVY.md) rozlišuje opravené nepřesnosti a nově doplněná řešení.

Balíček nyní obsahuje **34 algoritmických karet, diagnostiku nových úloh, 6 C++ hlaviček, čtyři rozbory kombinací a 10 diagnostických cvičení**. Vychází ze 43 dodaných přednášek/cvičení a nově přidaných skript (celkem 44 dokumentů). Původních 17 řešených zadání zůstává jako archiv příkladů.

Otevři [START.html](START.html). Vyhledávání a navigace fungují offline, zdrojové PDF jsou přiložené ve složce `zdroje`. Pro přenos rozbal celý `PAL_priprava_flash.zip`; samotný HTML obsahuje návody a kódy, ale odkazy na PDF potřebují také složku zdrojů a obrázky složku `zadani`.

[Zadání v původní podobě](START.html#obrazky-zadani) — 18 nezměněných snímků s nákresy, náhledy a zvětšením. U 17 archivních úloh vede odkaz také přímo z návodu, kódu a textu zadání. Snow calamity je nově přidané obrazové zadání bez samostatného řešení.

## Doporučená cesta

1. [Nové zadání: diagnostika](DIAGNOSTIKA.md) — rozhodovací tabulka, význam stavu, odhad složitosti.
2. [Sbírka algoritmů](ALGORITMY.md) — kdy co použít, co změnit a kdy metoda selže.
3. [Jak spojovat postupy](KOMBINACE.md) — čtyři nové modelové příklady s odůvodněním.
4. [C++ moduly a odevzdání](SABLONY.md) — rozhraní a vytvoření jediného main.cpp.
5. [Kontrola programu](KONTROLA.md) a [trénink rozpoznávání](TRENINK.md).
6. [Mapa předmětu a všechny podklady](MAPA_PREDMETU.md).

Vlastní vyvažované stromy, pokročilé haldy a některé automatové konstrukce mají podrobné recepty a zdroje, nikoli novou hotovou C++ implementaci. Rozsah je označen u každé karty. Školní hardware, aktuální povolené pomůcky a úspěch v BRUTE zatím nejsou ověřeny. Příručka nepotřebuje lokální AI.

# Archiv 17 řešených zadání

Tento balíček převádí zadání ze souboru `pal.txt` na katalog a čitelné programy,
které můžeš studovat, spouštět a upravovat. Funguje offline. Obsahuje 17 různých
zadání, 47 jejich ukázkových testů, 16 implementací algoritmů v C++17 a jednu
přesnou referenční implementaci pouze pro malé vstupy Chain Cutting.

Pro použití na flashce otevři [START.html](START.html) v běžném prohlížeči.
Obsahuje celý manuál, kódy a zadání v jednom souboru. Testovací vstupy jsou
vedle něj ve složce `tests`. Pro přenos použij ZIP `PAL_priprava_flash.zip`
z nadřazené složky a rozbal ho na flashku.

Začni v [rozcestníku úloh](KATALOG.md). U vybraného řešení otevři jeho kartu:
vysvětluje postup, předpoklady a místa vhodná k úpravě. Pak otevři odpovídající
soubor ve složce `reseni`. Každý `.cpp` obsahuje celý program včetně pomocných
funkcí; nepotřebuje naše vlastní hlavičkové soubory.

## Jak balíček použít

1. V katalogu najdi typ zadání podle toho, co se má vypočítat.
2. Ověř předpoklady na kartě. Podobný příběh nestačí k použití stejného algoritmu.
3. Zkopíruj vybraný `.cpp` do pracovního `main.cpp`.
4. Uprav načítání, model a požadovaný výsledek podle [návodu k úpravám](NAVOD.md).
5. Spusť testy. Před odevzdáním přelož přesně soubor, který budeš odevzdávat.

## Implementované postupy

| Úloha | Co se na ní naučíš | Návod a kód |
|---|---|---|
| Utility Pipes | Vícezdrojová Dijkstra, shody, minimální kostra | [Karta](karty/utility_pipes.md), [C++](reseni/utility_pipes.cpp) |
| Laser Highways System | BFS vrstvy, změna modelu, Kruskal | [Karta](karty/laser_highways.md), [C++](reseni/laser_highways.cpp) |
| Connection-Safe Minibus Trips | SCC, kondenzace, maximum na DAG | [Karta](karty/minibus.md), [C++](reseni/minibus.cpp) |
| Conveyor Reconfigurations | SCC a nejkratší cesty s cenami 0 a 1 | [Karta](karty/conveyors.md), [C++](reseni/conveyors.cpp) |
| Words with given prefix | Množina stavů NFA, nejkratší a nejdelší slovo | [Karta](karty/words_prefix.md), [C++](reseni/words_prefix.cpp) |
| Lexicographically Smallest Word | Produktový automat, BFS, výběr slova | [Karta](karty/lexicographic_word.md), [C++](reseni/lexicographic_word.cpp) |
| Incomplete Automaton | Kandidátní starty DFA a přeskakování opakování | [Karta](karty/incomplete_automaton.md), [C++](reseni/incomplete_automaton.cpp) |
| Matching Pairs | Tabulky řetězců, rozdíly, odstranění bloku | [Karta](karty/matching_pairs.md), [C++](reseni/matching_pairs.cpp) |
| Swimming Pools | Dvě SCC a bitové BFS | [Karta](karty/swimming_pools.md), [C++](reseni/swimming_pools.cpp) |
| Network Software Transfer | Indukovaný izomorfismus a prořezávání | [Karta](karty/network_transfer.md), [C++](reseni/network_transfer.cpp) |
| Smugglers vs Detectives | Izomorfismus malých skupin a disjunktnost | [Karta](karty/smugglers.md), [C++](reseni/smugglers.cpp) |
| Equivalence of Border Networks | Centra stromů a kanonické typy | [Karta](karty/border_networks.md), [C++](reseni/border_networks.cpp) |
| Non-overlapping matches | Editovací automat a intervaly | [Karta](karty/nonoverlap.md), [C++](reseni/nonoverlap.cpp) |
| Counting Lehmer generators | Hladká čísla a primitivní kořeny | [Karta](karty/lehmer.md), [C++](reseni/lehmer.cpp) |
| Counting linear congruential generators | Inkluze–exkluze a počítání prvočísel | [Karta](karty/counting_lcg.md), [C++](reseni/counting_lcg.cpp) |
| Combined LCG | Výběr kompatibilních modulů | [Karta](karty/combined_lcg.md), [C++](reseni/combined_lcg.cpp) |
| Optimal Chain Cutting | Přesná intervalová reference pro malé vstupy | [Omezení a karta](karty/chain_cutting.md), [C++](reseni/chain_cutting.cpp) |

Implementace byly ověřeny lokálními testy.
Úspěch v neveřejných testech BRUTE ani splnění jeho konkrétního časového
a paměťového limitu není potvrzeno. Podrobnosti jsou v [ověření](OVERENI.md).

## Spuštění

Příkazy spouštěj ve složce tohoto balíčku. Pro jeden program stačí překladač;
Python je potřeba pouze pro automatické testy. Není nutné nic stahovat.

```bash
g++ -std=c++17 -O2 -Wall -Wextra reseni/minibus.cpp -o minibus
./minibus < tests/minibus/sample1.in
```

Očekávaný výsledek tohoto příkladu je `7`. Celý balíček ověříš:

```bash
python3 tools/test.py
python3 tools/random_tests.py
python3 tools/random_more.py
```

Jeden program: `python3 tools/test.py minibus`. Kontrola paměti a nedefinovaného
chování: `python3 tools/test.py --sanitize` (vyžaduje překladač s ASan a UBSan).
Testy jsou připravené pro Python 3.10+ a GCC/Clang v prostředí podobném Linuxu;
školní prostředí ještě potřebujeme ověřit. C++ programy Python nepoužívají. Test prvočíselnosti v Lehmer používá
rozšíření GCC/Clang `__uint128_t`; nejde o čistě přenosnou součást standardu C++17.

## Obsah a původ

- `zadani/`: rozdělený text všech 17 zadání; obrázky v původním TXT nejsou.
- `tests/`: 47 příkladů extrahovaných z TXT, nikoli stažené veřejné datové sady.
- `reseni/`: 17 samostatných C++ programů včetně malé reference.
- `karty/`: 17 návodů k použití a úpravám.
- `tools/`: rozdělení zdroje, testování a pomalé referenční algoritmy.
- `manifest.json`: názvy, kategorie, původní rozsahy řádků a zdrojové odkazy.
- `overeni/vysledky.json`: uložené výsledky kontrol a kontrolní součty C++ souborů.
- `START.html`: samostatná offline podoba celého manuálu.
- `build/`: lokální překlady a výsledky testování; pro přenos materiálů není nutná.

`pal.txt` obsahuje 20 bloků: Swimming Pools, Incomplete Automaton a Non-overlapping
matches jsou vloženy dvakrát. Po odstranění stejných opakování zbývá 17 úloh.
Původní `pal.txt` a tvoje dosavadní kódy zůstávají beze změny.

## Doporučené pořadí studia

Začni Minibus pro orientované grafy a Utility Pipes pro neorientované grafy.
Potom projdi Words with given prefix a Matching Pairs. Až umíš upravit tyto
čtyři programy a vysvětlit jejich vstup a výstup, přidej ostatní karty.
Pořadí je zvolené podle návaznosti postupů, ne podle odhadu pravděpodobnosti
konkrétního zadání u zkoušky.
