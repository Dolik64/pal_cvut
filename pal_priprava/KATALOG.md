# Katalog zadání PAL

Všech 17 různých úloh ze zdrojového `pal.txt` je rozděleno do pěti skupin.
Stav **C++** znamená, že je přiložen samostatný program a návod. Stav **rozbor**
znamená, že jde o návrh postupu bez implementace a bez ověření výkonu.
Původní zadání a jeho příklady jsou dostupné offline z odkazů v tabulce.

## Rozcestník

| Skupina | Úloha | Rozpoznávací znak | Základ postupu | Stav |
|---|---|---|---|---|
| Grafy | [Swimming Pools](zadani/swimming_pools.txt) | Z jednosměrné silnice se nelze vrátit | SCC, odstranění slabých vrcholů, další SCC a BFS | rozbor |
| Grafy | [Utility Pipes](zadani/utility_pipes.txt) | Přiřazení nejbližšímu centru, shody vyloučit | Dijkstra z více zdrojů a MST oblastí | [C++](karty/utility_pipes.md) |
| Grafy | [Conveyor Reconfigurations](zadani/conveyors.txt) | Jednosměrné přesuny, obrácení stojí 1 | Zdrojové SCC a 0–1 BFS | [C++](karty/conveyors.md) |
| Grafy | [Laser Highways](zadani/laser_highways.txt) | Počet hran určuje vrstvy, cena slouží k výběru sítě | BFS, virtuální kořen pro vrstvy, MST | [C++](karty/laser_highways.md) |
| Grafy | [Minibus Trips](zadani/minibus.txt) | Maximum různých bezpečných míst na jedné procházce | SCC, váhy komponent, DP na DAG | [C++](karty/minibus.md) |
| Izomorfismus | [Network Software Transfer](zadani/network_transfer.txt) | Malá síť musí přesně odpovídat části větší sítě | Indukovaný podgraf, backtracking | rozbor |
| Izomorfismus | [Smugglers vs Detectives](zadani/smugglers.txt) | Dvě disjunktní skupiny mají stejnou strukturu | Výběr podmnožin a izomorfismus malých grafů | rozbor |
| Izomorfismus | [Border Networks](zadani/border_networks.txt) | Shodné tvary větví stromu u jeho okrajů | Centra stromu, velikost a výška, kanonické typy | rozbor |
| Automaty | [Lexicographically Smallest Word](zadani/lexicographic_word.txt) | Nejkratší přijaté slovo obsahující vzor | NFA × vyhledávací automat, BFS, lexikografická rekonstrukce | [C++](karty/lexicographic_word.md) |
| Automaty | [Incomplete Automaton](zadani/incomplete_automaton.txt) | Chybí start a koncové stavy DFA | Kandidátní starty, transformace dlouhých slov | [C++](karty/incomplete_automaton.md) |
| Automaty | [Words with given prefix](zadani/words_prefix.txt) | Nejkratší a nejdelší přijaté slovo s prefixem | Simulace NFA, produktivní DAG, min/max DP | [C++](karty/words_prefix.md) |
| Řetězce | [Optimal Chain Cutting](zadani/chain_cutting.txt) | Výběr úseku, náhrady znaků a mazání vzorů | Generování řetězce, vyhledávání a optimalizace editací | rozbor |
| Řetězce | [Non-overlapping matches](zadani/nonoverlap.txt) | Přibližné výskyty a dvě optimalizační kritéria | Levenshteinova vzdálenost a optimalizace intervalů | rozbor |
| Řetězce | [Matching Pairs](zadani/matching_pairs.txt) | Přesně K změn nebo odstranění K souvislých znaků | LCP a počty rozdílů mezi suffixy | [C++](karty/matching_pairs.md) |
| Číselná teorie | [Counting Lehmer generators](zadani/lehmer.txt) | Prvočíselný modul a nejmenší primitivní kořen | Generování hladkých čísel, prvočíselnost, mocnění | rozbor |
| Číselná teorie | [Counting LCG](zadani/counting_lcg.txt) | Maximální perioda a součin různých prvočísel | Kongruence a inkluze–exkluze | rozbor |
| Číselná teorie | [Combined LCG](zadani/combined_lcg.txt) | Rovnost NSN a součinu, výběr R modulů | Faktorizace a výběr vzájemně nesoudělných čísel | rozbor |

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

## Rozbory zbývajících úloh

### Swimming Pools Delivery Company Quandaries

Hrana `u → v` je slabá právě tehdy, když se z `v` nelze vrátit do `u`, tedy
spojuje různé SCC. Slabý vrchol má alespoň jednu takovou **odchozí** hranu.
Na rozdíl od Minibus zde nestačí označit oba konce hrany stejným způsobem.

Nejprve spočítej SCC původního grafu a označ slabé vrcholy. Pak je vyřaď a
znovu spočítej SCC v indukovaném grafu silných vrcholů. To je nutné, protože
původní spojení mohlo vést přes nyní odstraněný vrchol. Variabilita je velikost
nové komponenty minus jedna. Stačí posuzovat komponenty maximální velikosti.

Pro kandidáta `x` vypočítej součet `2*d(x,y) + d(y,x)` přes ostatní vrcholy
jeho komponenty pomocí BFS v původním a obráceném směru. Vyber minimální cenu
a spočítej počet kandidátů se stejným optimem. Při samostatné BFS z každého
vrcholu je horní mez `O(N*(N+M))`; pro `N=3000`, `M=10^6` potřebuje tento
základní postup výkonnostní ověření, případně bitové reprezentace.

### Network Software Transfer

Malý graf má nejvýše 10 vrcholů, velký nejvýše 30. Zkoušíš injektivní přiřazení
vrcholů malého grafu do velkého. Po každém přiřazení kontroluj přítomnost
**i nepřítomnost** hran vůči již přiřazeným vrcholům. Výsledek maximalizuje
počet rychlých serverů a až při shodě minimalizuje součet zpoždění.

Použij bitové masky kandidátů, začínej silně omezenými vrcholy a prořezávej
větve, které už nemohou překonat nejlepší počet rychlých serverů. Symetrie
malého grafu mohou způsobit mnoho opakování téhož obrazu. Samotné zkoušení všech
permutací není dostatečný plán výkonu. Globální stupeň vrcholu velkého grafu
nemusí být roven stupni jeho vzoru: další sousedé mohou ležet mimo vybraný obraz.

### Smugglers vs Detectives

Generuj podmnožiny P vrcholů (`P≤7`, `N≤30`). Zachovej pouze souvislé
indukované podgrafy s přesně C hranami. Rozděl je podle přesného izomorfního
typu; samotná posloupnost stupňů slouží pouze jako filtr, ne jako důkaz shody.
Ve stejné třídě spoj disjunktní dvojice masek a výsledné řádky seřaď podle zadání.
Hrany mezi oběma skupinami jsou povolené; zakázané je sdílení člena.

Kanonizace každého kandidáta všemi `P!` permutacemi může být drahá. Je potřeba
využít rozdělení podle stupňů, prořezávání a opakované použití již klasifikovaných
malých grafů. Před implementací je nutné navrhnout i tvorbu dvojic tak, aby
bezhlavě neporovnávala všechny kandidáty se všemi.

### Equivalence of Border Networks

Jde o stromy. Po zakořenění směrem od jejich centra či dvou center odpovídají
okrajové sítě podstromům necentrálních vrcholů. Pro každý takový podstrom
potřebuješ velikost, výšku a přesný typ: seřazený seznam typů jeho dětí se
ve společném slovníku obou stromů převede na celé číslo.

V T1 zaznamenej **existenci** vyhovujícího typu, v T2 počítej každý jeho
vyhovující výskyt. Není to součin četností T1 a T2. Naivní skládání úplného
řetězcového certifikátu pro každý podstrom může zabrat kvadratický prostor.
Limit až tři miliony vrcholů vyžaduje iterativní průchod a úsporné uložení.
Text předpokládá znalost konvence vstupních certifikátů; před implementací je
potřeba přesně ověřit jejich dekódování včetně stromu se dvěma centry.

### Optimal Chain Cutting

Nejdřív generuj cesty maticí v předepsaném pořadí: startovní sloupce zleva,
v dalším řádku sousední sloupce také zleva. Pořadí je podle **pozic v matici**,
ne podle lexikografického pořadí znaků. Spojením obsahů cest dostaneš standardní
řetězec délky menší než 250 000.

Další část je optimalizace editací s prioritou cena, délka vyříznutého kusu,
začátek kusu. Před návrhem DP je potřeba rozřešit, jak se uplatní možnost
provádět Replace před Clip a zda odstranění vytvářejí další použitelné vzory.
Pouhé hledání Clip vzorů v původním řetězci nemusí zachytit všechny povolené
posloupnosti operací. Tento záznam proto není návod k hotovému řešení.

Ve vstupu druhého příkladu je `LD=7`, ale požadovaný řetězec `baaadcbd` má
8 znaků. Před vytvořením implementace ověř tuto nesrovnalost v původním zdroji
nebo u vyučujícího; zde zůstává příklad zachován beze změny.

### Non overlapping matches

Kandidátní úsek musí mít Levenshteinovu vzdálenost od P nejvýše D. Jeho délka
proto leží mezi `|P|-D` a `|P|+D`. Po výběru úseků maximalizuj nejprve jejich
počet a potom počet pokrytých znaků. Výstup H je naopak počet **nepokrytých**
znaků: `|T| - pokryto`.

Obecný rozklad je výpočet přibližných výskytů a DP nad prefixy textu, v němž
porovnáváš dvojice `(počet úseků, počet pokrytých znaků)`. Samotný nejdříve
končící výskyt nezaručuje druhé kritérium. Text má až 1,1 milionu znaků;
výpočet samostatné editovací tabulky pro každý začátek není vhodný.
Je nutné navrhnout a ověřit úspornou reprezentaci výskytů i jejich napojení
na DP. K této úloze zatím není implementace.

### Counting Lehmer generators

Generuj čísla `h=M-1` složená pouze z prvočísel nejvýše D, podle neklesajícího
pořadí prvočísel, aby se součiny neopakovaly. Vynech `h=1`, protože množina
prvočíselných faktorů má být neprázdná. Pro `M=h+1` otestuj prvočíselnost.
Každému takovému M odpovídá právě jeden požadovaný generátor.

Nejmenší primitivní kořen hledej od R=2 testem ze zadání:
`R^((M-1)/p) mod M != 1` pro každého různého prvočíselného dělitele p čísla h.
Modul je až `4*10^14`; běžné 64bitové násobení před `% M` může přetéct.
Implementace bude potřebovat bezpečné modulární násobení a ověřený test
prvočíselnosti pro celý rozsah. Počet hladkých kandidátů a výkon je třeba změřit.

### Counting linear congruential generators

Zde je M součinem **různých** prvočísel. Pro každé `p | M` musí mít afinní
generátor modulo p periodu p. Pokud `A != 1 mod p`, má zobrazení pevný bod,
a nemůže projít všemi p hodnotami. Pokud `A = 1 mod p`, plnou periodu dostaneme
právě pro `C != 0 mod p`. Díky různým prvočíslům se periody spojí na M.

Tedy `A = 1 mod M` a `gcd(C,M)=1`. Pro dané M lze počet A v intervalu spočítat
aritmeticky a počet C inkluzí–exkluzí nad prvočíselnými děliteli M. Jejich
součin je příspěvek tohoto M. To však zatím není výkonný algoritmus celé úlohy:
rozsah M sahá až k `2*10^10` a prostý průchod všemi moduly ani obří síto nejsou
vhodné. Je potřeba navrhnout efektivní enumeraci nebo hromadné počítání kandidátů.

### Combined Linear Congruential Generators

Sítem vyber prvočíselné moduly v intervalu. Zachovej jen p, pro která `p-1`
obsahuje druhou mocninu nějakého **lichého** prvočísla. Číslo p=2 tím vypadne.
Polož `a=(p-1)/2`. Podmínka NSN ze zadání se pak změní na
`lcm(a1,...,aR)=a1*...*aR`, což platí právě pro párově nesoudělná a.

Úloha se tak redukuje na počet R-prvkových množin kompatibilních kandidátů.
Lze použít graf kompatibility (`gcd(a,b)=1`) a hledat kliky velikosti R,
případně přímo procházet množiny prvočíselných faktorů. Vol rostoucí indexy,
abys nepočítal permutace téže množiny. Je nutné prořezávat nekompatibilní
kandidáty a měřit počet mezistavů; malý výsledný počet nezaručuje malé hledání.

## Nesrovnalosti zdrojového textu

- Lexicographically Smallest Word: popisek obrázku uvádí `acabc`, explicitní
  výstup prvního příkladu uvádí `acabb`. Přiložené řešení vrací `acabb`;
  řetězec je přijatý a lexikograficky menší než `acabc`.
- Optimal Chain Cutting: nesouhlas LD a délky slova v příkladu 2, viz výše.
- Matching Pairs: pro K=0 je potřeba identické dvojice počítat jednou;
  explicitní příklad 2 dává 10. Tato zvláštnost je zachována v řešení i testech.
- Words with given prefix: text neudává výstup pro neexistující přijaté slovo
  s daným prefixem. Program takový případ oznámí na stderr a skončí s kódem 1.
- Při kopírování do TXT zmizelo formátování mocnin, obrázky a cílové adresy
  odkazů na veřejná data. Adresy originálních zadání jsou v `manifest.json`
  převzaté z místního katalogu; nové stažení veřejných dat neproběhlo.
