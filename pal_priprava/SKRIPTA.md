# Skripta krok za krokem v C++

Všech **16 úloh z nového PDF** má vlastní vysvětlení běžnými slovy, samostatný C++17 program s českými komentáři a ukázkové vstupy. Vyber úlohu, otevři vysvětlení a podle horních tlačítek přejdi ke kódu či příkladům. Načítání a formát výsledku odpovídají konkrétnímu zadání ve skriptech.

**Jsi tu poprvé?** Otevři [Jak na to krok za krokem](SKRIPTA_ZACNI.md). Je tam první spuštění, slovníček i vysvětlení základních C++ zápisů. U nového zadání použij také [diagnostiku](DIAGNOSTIKA.md).

## Vyber podle toho, co potřebuješ vypočítat

| Číslo v PDF | Úloha a vysvětlení | Hlavní postup | Kód a ukázky |
|---|---|---|---|
| 1 | [Náhradní propojení](skripta/navody/01_nahradni_propojeni.md) | Najdi nejlevnější síť a všechny povolené kabely, které ji znovu spojí po poruše. | [C++](skripta/cpp/01_nahradni_propojeni.cpp) · [Příklady](skripta/priklady/01_nahradni_propojeni.md) |
| 2 | [Laserové dálnice](skripta/navody/02_laserove_dalnice.md) | Z BFS zjisti vrstvy a vyber nejlevnější síť s nerostoucím indexem při cestě do hlavního města. | [C++](skripta/cpp/02_laserove_dalnice.cpp) · [Příklady](skripta/priklady/02_laserove_dalnice.md) |
| 3 | [Nová síť pro pozorování gravitačních vln](skripta/navody/03_gravitacni_vlny.md) | Maximalizuj počet kabelů jedné délky, pak minimalizuj celkovou délku kostry. | [C++](skripta/cpp/03_gravitacni_vlny.cpp) · [Příklady](skripta/priklady/03_gravitacni_vlny.md) |
| 4 | [Modré promenády](skripta/navody/04_modre_promenady.md) | Najdi nejkratší procházku mezi těmi, které navštíví nejvíc různých modrých vrcholů. | [C++](skripta/cpp/04_modre_promenady.cpp) · [Příklady](skripta/priklady/04_modre_promenady.md) |
| 5 | [Město Horizon](skripta/navody/05_horizon.md) | Vyber místo dostupné všem archeologům a společnou trasu s co nejvíce různými místy až do naleziště. | [C++](skripta/cpp/05_horizon.cpp) · [Příklady](skripta/priklady/05_horizon.md) |
| 6 | [Identifikace molekul podle struktury](skripta/navody/06_molekuly.md) | Nahraď každý cyklus označeným listem a seskup molekuly podle vzniklých stromů. | [C++](skripta/cpp/06_molekuly.cpp) · [Příklady](skripta/priklady/06_molekuly.md) |
| 7 | [Propojené sítě](skripta/navody/07_propojene_site.md) | Odděl páteř od lokálních sítí a roztřiď stromy podle tvaru od hlavního serveru. | [C++](skripta/cpp/07_propojene_site.cpp) · [Příklady](skripta/priklady/07_propojene_site.md) |
| 8 | [Částečně specifikované sítě](skripta/navody/08_castecne_site.md) | Vyzkoušej přečíslování serverů tak, aby všechny požadavky na kabely vyhověly plánu. | [C++](skripta/cpp/08_castecne_site.cpp) · [Příklady](skripta/priklady/08_castecne_site.md) |
| 9 | [Výprava nákladních vlaků](skripta/navody/09_nakladni_vlaky.md) | Najdi nejmenší a největší počet vlaků, pokud lze každou soupravu upravit na cílovou formaci. | [C++](skripta/cpp/09_nakladni_vlaky.cpp) · [Příklady](skripta/priklady/09_nakladni_vlaky.md) |
| 10 | [Hammingova vzdálenost vůči slovníku](skripta/navody/10_hamming_slovnik.md) | Rozděl text na úseky stejné délky jako slova slovníku a vzájemně oddělené krátké výjimky. | [C++](skripta/cpp/10_hamming_slovnik.cpp) · [Příklady](skripta/priklady/10_hamming_slovnik.md) |
| 11 | [Slovní hra](skripta/navody/11_slovni_hra.md) | Pro každou dosažitelnou dvojici slov počítej nejkratší počet tahů a hledej největší z nich. | [C++](skripta/cpp/11_slovni_hra.cpp) · [Příklady](skripta/priklady/11_slovni_hra.md) |
| 12 | [Krátká obousměrná slova](skripta/navody/12_obousmerna_slova.md) | Najdi nejkratší slovo, které automat přijímá v obou směrech, při shodě první podle abecedy. | [C++](skripta/cpp/12_obousmerna_slova.cpp) · [Příklady](skripta/priklady/12_obousmerna_slova.md) |
| 13 | [Zárodečná slova](skripta/navody/13_zarodecna_slova.md) | Najdi nejkratší společné slovo dvou automatů s nejmenším abecedním pořadím. | [C++](skripta/cpp/13_zarodecna_slova.cpp) · [Příklady](skripta/priklady/13_zarodecna_slova.md) |
| 14 | [Určení LCG z posloupnosti vygenerovaných čísel](skripta/navody/14_urceni_lcg.md) | Z po sobě jdoucích výstupů jednoznačně obnov parametry generátoru s plnou periodou. | [C++](skripta/cpp/14_urceni_lcg.cpp) · [Příklady](skripta/priklady/14_urceni_lcg.md) |
| 15 | [Hledání lineárních kongruentních generátorů](skripta/navody/15_hledani_lcg.md) | Spočítej moduly s předepsaným počtem různých prvočinitelů, které umožňují zadaný krok LCG. | [C++](skripta/cpp/15_hledani_lcg.cpp) · [Příklady](skripta/priklady/15_hledani_lcg.md) |
| 16 | [Počítání Lehmerových generátorů](skripta/navody/16_lehmer.md) | Pro vhodná prvočísla M najdi nejmenší primitivní kořen a urči jejich počet a největší nalezený kořen. | [C++](skripta/cpp/16_lehmer.cpp) · [Příklady](skripta/priklady/16_lehmer.md) |

Celkem 44 ukázkových vstupů ze skript. [Co bylo opraveno a doplněno](SKRIPTA_OPRAVY.md) · [Výsledky ověření](SKRIPTA_OVERENI.md).

## Kterou úlohou začít

- **Grafy a cesty:** 1 → 2 → 4 → 5. Nejprve kostra, potom vrstvy BFS, skupiny dosažitelných vrcholů a navazující výpočty.
- **Řetězce a tabulky:** 9 → 10. Uč se přesný význam buňky a podmínku, kdy smíš vzít další úsek textu.
- **Automaty:** 13 → 12. Nauč se sledovat dva stavy současně a rozlišovat nejkratší od lexikograficky nejmenšího slova.
- **Čísla:** 15 → 14 → 16. Nejprve podmínky periody, potom dopočítávání parametrů a vlastnosti Lehmerova generátoru.
- **Složitější struktura sítí:** 6 → 7 → 8. Před kopírováním si vždy ověř, jaký tvar grafu zadání zaručuje.

Kapitoly 5 a 12 nemají v původním PDF hotový Java program. Zde mají nově doplněnou C++ implementaci. U dalších kapitol jde o převod řešení s vysvětlenými opravami a případnými změnami algoritmu; nejde o mechanickou záměnu syntaxe. Původní [PDF](zdroje/pal_skripta.pdf) zůstává přiložené.
