# PAL příprava na implementační zkoušku

Tento balíček převádí zadání ze souboru `pal.txt` na katalog a čitelné programy,
které můžeš studovat, spouštět a upravovat. Funguje offline. Obsahuje 17 různých
zadání, 47 jejich ukázkových testů a osm samostatných řešení v C++17.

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

## Hotová řešení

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

„Hotové řešení“ zde znamená implementovaný algoritmus s lokálními testy.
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
```

Jeden program: `python3 tools/test.py minibus`. Kontrola paměti a nedefinovaného
chování: `python3 tools/test.py --sanitize` (vyžaduje překladač s ASan a UBSan).
Testy jsou připravené pro Python 3.10+ a GCC/Clang v prostředí podobném Linuxu;
školní prostředí ještě potřebujeme ověřit. C++ programy Python nepoužívají.

## Obsah a původ

- `zadani/`: rozdělený text všech 17 zadání; obrázky v původním TXT nejsou.
- `tests/`: 47 příkladů extrahovaných z TXT, nikoli stažené veřejné datové sady.
- `reseni/`: osm samostatných C++ programů.
- `karty/`: osm návodů k použití a úpravám.
- `tools/`: rozdělení zdroje, testování a pomalé referenční algoritmy.
- `manifest.json`: názvy, kategorie, původní rozsahy řádků a zdrojové odkazy.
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
