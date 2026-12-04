# Katalog zadání PAL

Všech 17 různých úloh ze zdrojového `pal.txt` je rozděleno do pěti skupin.
Stav **C++** znamená samostatnou implementaci algoritmu a návod. U Chain Cutting
je přiložena pouze přesná **malá reference**, nikoliv řešení plných limitů.
Původní zadání a jeho příklady jsou dostupné offline z odkazů v tabulce.

[Prohlédnout původní zadání s nákresy](START.html#obrazky-zadani) — 18 snímků včetně nově přidané Snow calamity.

## Rozcestník

| Skupina | Úloha | Rozpoznávací znak | Základ postupu | Stav |
|---|---|---|---|---|
| Grafy | [Swimming Pools](zadani/swimming_pools.txt) | Z jednosměrné silnice se nelze vrátit | SCC, odstranění slabých vrcholů, další SCC a BFS | [C++](karty/swimming_pools.md) |
| Grafy | [Utility Pipes](zadani/utility_pipes.txt) | Přiřazení nejbližšímu centru, shody vyloučit | Dijkstra z více zdrojů a MST oblastí | [C++](karty/utility_pipes.md) |
| Grafy | [Conveyor Reconfigurations](zadani/conveyors.txt) | Jednosměrné přesuny, obrácení stojí 1 | Zdrojové SCC a 0–1 BFS | [C++](karty/conveyors.md) |
| Grafy | [Laser Highways](zadani/laser_highways.txt) | Počet hran určuje vrstvy, cena slouží k výběru sítě | BFS, virtuální kořen pro vrstvy, MST | [C++](karty/laser_highways.md) |
| Grafy | [Minibus Trips](zadani/minibus.txt) | Maximum různých bezpečných míst na jedné procházce | SCC, váhy komponent, DP na DAG | [C++](karty/minibus.md) |
| Izomorfismus | [Network Software Transfer](zadani/network_transfer.txt) | Malá síť musí přesně odpovídat části větší sítě | Indukovaný podgraf, backtracking | [C++](karty/network_transfer.md) |
| Izomorfismus | [Smugglers vs Detectives](zadani/smugglers.txt) | Dvě disjunktní skupiny mají stejnou strukturu | Výběr podmnožin a izomorfismus malých grafů | [C++](karty/smugglers.md) |
| Izomorfismus | [Border Networks](zadani/border_networks.txt) | Shodné tvary větví stromu u jeho okrajů | Centra stromu, velikost a výška, kanonické typy | [C++](karty/border_networks.md) |
| Automaty | [Lexicographically Smallest Word](zadani/lexicographic_word.txt) | Nejkratší přijaté slovo obsahující vzor | NFA × vyhledávací automat, BFS, lexikografická rekonstrukce | [C++](karty/lexicographic_word.md) |
| Automaty | [Incomplete Automaton](zadani/incomplete_automaton.txt) | Chybí start a koncové stavy DFA | Kandidátní starty, transformace dlouhých slov | [C++](karty/incomplete_automaton.md) |
| Automaty | [Words with given prefix](zadani/words_prefix.txt) | Nejkratší a nejdelší přijaté slovo s prefixem | Simulace NFA, produktivní DAG, min/max DP | [C++](karty/words_prefix.md) |
| Řetězce | [Optimal Chain Cutting](zadani/chain_cutting.txt) | Výběr úseku, náhrady znaků a mazání vzorů | Generování řetězce, vyhledávání a optimalizace editací | [malá reference](karty/chain_cutting.md) |
| Řetězce | [Non-overlapping matches](zadani/nonoverlap.txt) | Přibližné výskyty a dvě optimalizační kritéria | Levenshteinova vzdálenost a optimalizace intervalů | [C++](karty/nonoverlap.md) |
| Řetězce | [Matching Pairs](zadani/matching_pairs.txt) | Přesně K změn nebo odstranění K souvislých znaků | LCP a počty rozdílů mezi suffixy | [C++](karty/matching_pairs.md) |
| Číselná teorie | [Counting Lehmer generators](zadani/lehmer.txt) | Prvočíselný modul a nejmenší primitivní kořen | Generování hladkých čísel, prvočíselnost, mocnění | [C++](karty/lehmer.md) |
| Číselná teorie | [Counting LCG](zadani/counting_lcg.txt) | Maximální perioda a součin různých prvočísel | Kongruence a inkluze–exkluze | [C++](karty/counting_lcg.md) |
| Číselná teorie | [Combined LCG](zadani/combined_lcg.txt) | Rovnost NSN a součinu, výběr R modulů | Faktorizace a výběr vzájemně nesoudělných čísel | [C++](karty/combined_lcg.md) |

## Jak poznat rozdíl mezi podobnými úlohami

- **Nejkratší cesta vs. minimální kostra:** cesta optimalizuje jednu trasu;
  kostra optimalizuje cenu propojení celé skupiny. Utility Pipes používá obojí,
  ale každé v jiné fázi.
- **SCC vs. slabá souvislost:** SCC dovoluje cestu v obou směrech podle šipek.
  Ignorovat šipky při výpočtu SCC je chyba.
- **Procházka vs. jednoduchá cesta:** v Minibus se mohou vrcholy opakovat.
  Proto lze při návštěvě SCC posbírat všechny její bezpečné vrcholy.
- **Prefix vs. podřetězec:** prefix musí začínat prvním znakem. Pro podřetězec
  je nutné sledovat rozpoznávání vzoru během celé cesty.
- **DFA vs. NFA:** DFA má po slově jediný stav. NFA může mít množinu stavů.
- **Přesně K vs. nejvýše K:** Matching Pairs počítá přesně K nahrazení;
  Non-overlapping matches povoluje nejvýše D editací.
- **Izomorfní podgraf vs. indukovaný izomorfní podgraf:** Network Transfer
  vyžaduje zachovat i neexistenci hran mezi vybranými vrcholy.
- **Identita dat vs. jejich tvar:** u izomorfismu porovnáváme strukturu,
  nikoli původní číselné popisky vrcholů.

## Podrobné postupy

Každý odkaz ve sloupci Stav otevře samostatnou kartu s vysvětlením, úpravami
programu a složitostí. Všechny programy jsou v `reseni/`. Jejich ověření
shrnuje [protokol testů](OVERENI.md). Lokální úspěch na příkladech neznamená
ověřené přijetí v BRUTE.

## Nesrovnalosti zdrojového textu

- Lexicographically Smallest Word: popisek obrázku uvádí `acabc`, explicitní
  výstup prvního příkladu uvádí `acabb`. Přiložené řešení vrací `acabb`;
  řetězec je přijatý a lexikograficky menší než `acabc`.
- Optimal Chain Cutting: nesouhlas LD a délky slova v příkladu 2; viz kartu malé reference.
- Matching Pairs: pro K=0 je potřeba identické dvojice počítat jednou;
  explicitní příklad 2 dává 10. Tato zvláštnost je zachována v řešení i testech.
- Words with given prefix: text neudává výstup pro neexistující přijaté slovo
  s daným prefixem. Program takový případ oznámí na stderr a skončí s kódem 1.
- Při kopírování do TXT zmizelo formátování mocnin, obrázky a cílové adresy
  odkazů na veřejná data. Adresy originálních zadání jsou v `manifest.json`
  převzaté z místního katalogu; nové stažení veřejných dat neproběhlo.
