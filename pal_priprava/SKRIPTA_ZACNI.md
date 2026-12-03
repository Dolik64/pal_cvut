# Jak používat skripta krok za krokem

Tahle část počítá s tím, že znáš základy C++, ale při čtení zadání zatím nevidíš správný algoritmus. U každé úlohy máš vysvětlení běžnými slovy, celý program v C++, ukázkové vstupy a odkazy na obecný postup. Nemusíš si skládat program z několika souborů.

## Vyber si, co právě potřebuješ

| Situace | Co otevřít a udělat |
|---|---|
| Chci se zorientovat ve skriptech | [Přehled 16 úloh](SKRIPTA.md). Vyber podle toho, co chceš spočítat, ne podle příběhu. |
| Mám úplně nové zadání | [Diagnostika](DIAGNOSTIKA.md). Rozhodni, co je stav, přechod a výsledek; pak najdi podobný postup. |
| Nerozumím několika slovům | Slovníček níže. Není potřeba učit se definici před použitím. |
| Chci si spustit hotový příklad | Postup „První spuštění“ níže. Začni Náhradním propojením. |
| Program dává jinou odpověď | [Kontrola](KONTROLA.md). Nejprve ověř načítání a číslování; potom algoritmus. |
| Chci vědět, co se změnilo oproti PDF | [Opravy a doplnění](SKRIPTA_OPRAVY.md). Je rozlišena chyba zdroje, doplněný kód a změna implementace. |

## První spuštění bez hádání

1. Otevři [Náhradní propojení — vysvětlení](skripta/navody/01_nahradni_propojeni.md). Přečti jen, co se má vypočítat a jak vypadá vstup.
2. Otevři [C++ program](skripta/cpp/01_nahradni_propojeni.cpp). Tlačítko **Kopírovat kód / text** kopíruje celý program. Ulož ho do souboru `main.cpp` v samostatné pracovní složce. Alternativně použij „Uložit soubor“.
3. Otevři [ukázkové vstupy a výsledky](skripta/priklady/01_nahradni_propojeni.md). První vstup ulož do `vstup.txt`. Zkopíruj pouze čísla vstupu, nikoli nadpis „Vstup“ ani očekávaný výstup.
4. Ve stejné složce přelož program a spusť ho níže uvedenými příkazy. To jsou příkazy pro terminál, ne řádky, které patří do C++.
5. Porovnej odpověď s očekávaným výsledkem. Než začneš program měnit, musí původní příklad fungovat.

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o program
./program < vstup.txt
```

Tyto příkazy jsou pro Linux a podobné prostředí s dostupným g++. Pokud používáš IDE, otevři v projektu jen jeden hlavní `.cpp` a nastav C++17. Všech šestnáct programů má vlastní `main`; nelze je přeložit jako jeden společný program příkazem přes všechny `.cpp` najednou.

**Co znamená chyba `g++: command not found`:** počítač nezná tento překladač. Neměň kvůli tomu algoritmus. Použij překladač/IDE připravený na školním počítači. Žádný z programů nepotřebuje Javu ani stahování knihovny za běhu. Některé číselné programy používají 128bitový mezivýpočet dostupný v GCC/Clang; jejich karta to výslovně uvádí.

## Jak číst jednu kapitolu

Čti ji ve čtyřech průchodech. Není nutné hned rozumět každému řádku programu.

1. **Co má vyjít?** Jedno číslo, cesta, slovo, nebo seznam? Co se minimalizuje? Počítají se návštěvy, nebo různá místa?
2. **Jaký je trik řešení?** Například „místo všech původních vrcholů teď řeším skupiny vzájemně dosažitelných vrcholů“.
3. **Jak to udělám na malém příkladu?** Sleduj konkrétní čísla a obsah pomocných polí. Pokud nesedí ruční výsledek, kód zatím neupravuj.
4. **Která část programu to provádí?** Najdi funkci a její český komentář. Změny dělej po jedné a po každé spusť ukázku.

Složitost a podrobnější důvody si přečti před použitím na nové zadání. Určují, zda postup zvládne velký vstup a zda je dovoleno jej vůbec použít.

## Slovníček bez přednáškových zkratek

| Slovo v rozboru | Co si představit | Na čem záleží v programu |
|---|---|---|
| Vrchol / uzel | Město, počítač nebo právě dosažená situace | Je to obvykle index v poli. |
| Hrana / přechod | Dovolený přesun mezi dvěma situacemi | Je jednosměrný, nebo obousměrný? Má cenu? |
| Váha | Cena, délka nebo odměna | Součet velkých vah obvykle ukládej do `long long`. |
| Seznam sousedů | Ke každému místu seznam, kam z něj můžu | `vector<vector<int>>`; vnější index je výchozí místo. |
| BFS | Procházení nejdřív na jeden krok, potom na dva, tři… | Fronta. Nejkratší počet kroků při stejné ceně kroku. |
| Minimální kostra | Nejlevnější síť spojující všechna místa bez zbytečného okruhu | Není to nejkratší trasa mezi dvěma místy. |
| DSU / Union–Find | Evidence, které prvky už patří do stejné skupiny | `find` zjistí skupinu, `unite` spojí dvě skupiny. |
| Silná komponenta / SCC | Skupina, v níž se po šipkách dostanu z každého místa do každého | Mimo skupiny už může být pohyb jen jedním směrem. |
| Kondenzace | Každou SCC nahradím jediným bodem | V novém grafu nejsou směrové cykly. |
| DAG | Graf se šipkami, ve kterém se nejde vrátit po šipkách do výchozího bodu | Hodnoty lze předávat v pořadí od předchůdců k následníkům. |
| DP | Tabulka výsledků menších úkolů, abych je nepočítal znovu | Napiš si přesně, co znamená jedna buňka. |
| Izomorfismus | Dvě sítě mají stejný tvar po přejmenování uzlů | Shodné počty sousedů samy nestačí. |
| Certifikát stromu | Jednoznačný zápis jeho tvaru | Musí respektovat to, zda záleží na pořadí dětí a barvách. |
| Prefix / suffix | Začátek / konec řetězce | Mohou být i prázdné nebo celý řetězec, pokud není řečeno jinak. |
| Podřetězec | Souvislý kus textu | Nesmí přeskakovat písmena. |
| Podposloupnost | Znaky ve stejném pořadí, ale smí se přeskakovat | Není zaměnitelná s podřetězcem. |
| Hammingova vzdálenost | Počet jiných znaků na stejných pozicích | Porovnává stejně dlouhé řetězce; neumí vkládání a mazání. |
| Levenshteinova vzdálenost | Nejméně vložení, smazání a přepsání znaků | Změní-li zadání dovolené operace, musí se změnit přechody DP. |
| Automat | Pravidla, jak se po přečtení znaku mění stav | Stav si pamatuje vše potřebné o přečteném začátku. |
| NFA / nedeterminismus | Stejné slovo může současně odpovídat více stavům | Nesmíš svévolně vybrat jen jednu větev. |
| Produkt automatů | Sleduji dva automaty současně | Stav je dvojice: kde jsem v prvním a kde ve druhém. |
| Lexikograficky menší | První odlišný znak je menší; při shodném začátku je kratší slovo první | Často se toto pravidlo použije až mezi nejkratšími řešeními. |
| Modulo | Zbytek po celočíselném dělení | V C++ znak `%`; záporný vstup může dát záporný zbytek. |
| Perioda | Délka opakujícího se úseku posloupnosti | Není totéž co počet všech možných stavů. |

## C++ výrazy, na kterých se dá snadno zaseknout

```cpp
vector<int> vzdalenost(pocetVrcholu, -1);
// Vytvoří pole o dané délce. Všude je -1 = zatím jsme tam nedošli.

for (int soused : sousede[vrchol]) {
    // Tělo se provede jednou pro každého souseda právě zkoumaného vrcholu.
}

fronta.push(start);  // Dej prvek na konec fronty.
int vrchol = fronta.front();  // Přečti první prvek.
fronta.pop();        // Odeber ho. pop() samotné hodnotu NEVRACÍ.

long long cena = 1LL * pocet * cenaZaKus;
// Násob už v širokém typu. Samotné přiřazení do long long nezachrání
// násobení, které už předtím přeteklo v typu int.
```

Jde o vysvětlující úryvek, ne samostatný program. Připravené soubory v `skripta/cpp` už potřebné hlavičky, proměnné a `main` obsahují.

## Když chceš hotové řešení upravit pro nové zadání

Vezmi si papír a vyplň tuto tabulku. Důležité jsou rozdíly v pravidlech, ne změněná jména měst.

| Otázka | Co napsat |
|---|---|
| Co se má nově vypsat? | Přesný výsledek včetně shod, neexistence a číslování. |
| Jaké údaje se změnily? | Pořadí vstupních řádků, čísla od 0/1, nové váhy/omezení. |
| Smím něco udělat vícekrát? | Opakovaně projít vrchol, použít slovo, spotřebovat výjimku. |
| Co musí stav nově pamatovat? | Například počet použitých výjimek vedle současného vrcholu. |
| Proč pořád funguje algoritmus? | Například všechny hrany stále mají stejnou cenu, nebo graf stále nemá cyklus. |
| Kolik práce bude pro největší vstup? | Počet stavů × práce na stav, nikoli jen největší číslo na vstupu. |

Teprve potom uprav načítání → sestavení modelu → výpočet → výstup. Někdy se změní jen první a poslední část. Pokud se změnily předpoklady algoritmu, musí se změnit i výpočet. U každé kapitoly je uvedeno, které úpravy bývají bezpečné a které už řeší jiný problém.

## Co je v této verzi vlastní a co pochází ze zdroje

Zadání a výchozí rozbory pocházejí ze skript **Programovací úlohy v Pokročilé Algoritmizaci**, Marko Berezovský a Daniel Průša, 14. října 2026. [Původní PDF](zdroje/pal_skripta.pdf) je přiložené beze změny. Český praktický výklad, C++ implementace, doplnění chybějících programů a testy jsou naše zpracování. Případná chyba opravená v této verzi je popsána v [přehledu oprav](SKRIPTA_OPRAVY.md), ne skrytě vydávána za původní text autorů.
