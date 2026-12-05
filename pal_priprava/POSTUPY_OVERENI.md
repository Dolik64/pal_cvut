# Ověření přímých postupů A–D

Všech **34 algoritmických karet** má kód přímo na stránce. Celkem je přiloženo **36 samostatných programů C++17**. Každý se přeložil s `-O2 -Wall -Wextra -Werror` a spustil na vlastní ukázce. [Záznam běhu a otisky programů](overeni/postupy.json).

Ukázky vysvětlují konkrétní variantu a volání. Jejich main většinou obsahuje malá pevná data; nejsou to univerzální čtečky libovolného zkouškového vstupu. Přesné podporované operace a podmínky jsou v kroku A na každé kartě.

## Nezávislé reference

- **Slova, automaty, regex:** 1 500 malých náhodných DFA/epsilon-NFA proti úplnému výčtu slov, 38 100 kontrol determinizace, 76 200 kontrol produktových operací a 726 kontrol podporovaných regulárních výrazů proti jiné implementaci.
- **Izomorfismus:** 11 552 případů pro malé jednoduché grafy; reference vyjmenuje všechna injektivní zobrazení, indukovaný i neindukovaný režim.
- **AVL, splay, B-strom, skip list, bitová trie:** porovnání s `std::set`, včetně duplicit a krajních hodnot. K-d strom proti průchodu všemi body, včetně shod vzdáleností, prázdného vstupu a krajních souřadnic. Spuštěno také s kontrolou nedefinovaného chování.
- **Shift-And, výčty a intervaly:** přímé porovnání řetězců, výčet bitových masek/permutací a všech podmnožin intervalů. U intervalů se kontroluje i rekonstrukce a povolený dotyk krajů.
- **Základní postupy:** cesta s jednou výjimkou proti Floydovu algoritmu na rozšířeném grafu; slučování hromádek proti výčtu posloupností sloučení; hledání v poli proti přímému počítání. Spuštěno také s kontrolou nedefinovaného chování.

Převzaté grafové a další funkce vycházejí z dříve testovaných hlaviček. Nové samostatné ukázky mají vlastní ověření překladu a spuštění. To nepotvrzuje správnost jejich libovolných budoucích úprav ani přijetí skrytými testy BRUTE.

## Zopakování kontroly

Ze složky `pal_priprava`, s Pythonem 3 a g++:

```bash
python3 tools/test_postupy.py
python3 tools/test_postupy_automaty.py
python3 tools/test_postupy_graf_iso.py
python3 tools/test_postupy_struktury.py
python3 tools/test_postupy_zaklady.py
g++ -std=c++17 -O2 -Wall -Wextra -Werror tools/test_postupy_text.cpp -o build/test_postupy_text
./build/test_postupy_text
```

Pro čtení a kopírování programů z HTML nejsou testovací nástroje potřeba. Aktualizaci HTML a ZIP provádí `python3 tools/package.py` (vývojové závislosti Markdown a Pygments). Zdroj programů je ve složce `postupy`; při sestavení se automaticky vloží na odpovídající kartu, aby se příručka a stažitelný soubor nerozcházely.
