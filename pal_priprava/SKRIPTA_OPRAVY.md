# Co je oproti původním skriptům opravené a doplněné

Zadání vycházejí z dodaného PDF autorů Marka Berezovského a Daniela Průši ze 14. října 2026. Originál ponecháváme beze změny. Tady je vysvětleno, kde se nové C++ zpracování liší. **Překlad jazyka, zrychlení a oprava chyby nejsou totéž.**

## Opravy, které mají vliv na výsledek nebo rozhodnutí o algoritmu

### Náhradní propojení: starý záznam v prioritní frontě

V [Java programu na straně 8](zdroje/pal_skripta.pdf#page=8) se po vyjmutí z fronty hned přičte cena a zvýší počet přidaných uzlů. Chybí kontrola, zda byl uzel už zpracovaný. Protože do fronty může vstoupit opakovaně s různými cenami, může se stará nabídka započítat podruhé a výpočet předčasně skončit. To je skutečná chyba, nikoli odlišná syntaxe Javy.

V nové [C++ verzi](skripta/cpp/01_nahradni_propojeni.cpp) vytváříme kostru Kruskalem. Druhé DSU si pamatuje skupiny po vynechání poruchové hrany. Každá přidaná hrana opravdu spojí dvě různé skupiny. U obecné Primovy/Dijkstrovy šablony patří před započtení vyjmutého prvku kontrola starého záznamu.

### Laserové dálnice: opačné slovo v zadání

V [kapitole 2](zdroje/pal_skripta.pdf#page=11) je v závorce uvedeno „neklesající“, ale cesta vede k hlavnímu městu s indexem 0. Z významu pravidla a navazujícího řešení jde o **nerostoucí** index při cestě do hlavního města. Jinými slovy: můžeš zůstat ve stejné vrstvě nebo jít blíž, ne se vzdálit.

Nová [karta](skripta/navody/02_laserove_dalnice.md) používá tento směr důsledně. V C++ řadíme dvojici priorit přímo. To také odstraňuje riziko špatného násobku při zabalení dvou čísel do jediného čísla; u číselného kódování musí být násobek větší než největší možná druhá složka. Původní Java tento násobek navyšuje správně, stručný slovní rozbor ho neupřesňuje dostatečně.

### Horizon: průchod z každého startu není celkem jeden průchod

Na [straně 33](zdroje/pal_skripta.pdf#page=33) rozbor navrhuje projít kondenzovaný graf z každého archeologova startu, ale celkový čas označuje za lineární. Pro A různých startů je to obecně až **O(A·(K+E))**, kde K a E označují velikost grafu komponent. A se nesmí z odhadu ztratit.

Naše [implementace](skripta/cpp/05_horizon.cpp) zpracuje až 64 startů současně pomocí bitů jednoho čísla. Jeden nastavený bit znamená „z tohoto startu se sem dostanu“. Dávky postupně ověří všechny starty, aniž by bylo nutné držet obrovskou matici všech startů a uzlů. Návod uvádí cenu závislou na počtu dávek.

### Nejkratší slovo v NFA: nestačí seřadit písmena u každého uzlu

Na [straně 63](zdroje/pal_skripta.pdf#page=63) je příliš silné tvrzení, že běžné BFS s přechody po písmenech samo zaručí lexikograficky nejmenší nejkratší slovo. U nedeterministického automatu může po stejném prefixu existovat několik různých stavů. Je nutné porovnat pokračování **napříč těmito stavy**, ne dokončit nabídky jednoho stavu a až pak druhého.

Malý protipříklad: jazyk obsahuje `aa`, `ab`, `ba`. Po prvním `a` má automat dvě větve. První může pokračovat jen `b`, druhá jen `a`. Běžná fronta může nejdřív uzavřít koncový stav přes `ab` a lepší `aa` už zahodit. Správný výsledek je `aa`.

[Nový program pro obousměrná slova](skripta/cpp/12_obousmerna_slova.cpp) prochází zpětné vrstvy v pořadí podle celých pokračování a nejmenší písmeno přidává před celou vrstvu. Tento konkrétní protipříklad je součástí nezávislých testů. Samotné nejkratší délky lze běžným BFS získat; chyba je v nepodmíněném slibu lexikografického pořadí.

### Produkt NFA: z jednoho stavu a znaku může vést více hran

Odhady počtu hran **O(N₁·N₂·|Σ|)** na [stranách 63 a 65](zdroje/pal_skripta.pdf#page=63) platí pro deterministické přechody. Pro NFA se z jednoho páru kombinují všechny cíle po stejném znaku. Celkový počet explicitních produktových přechodů je nejvýše součet **E₁(c)·E₂(c)** přes znaky c; v hustém případě může být mnohem větší než počet stavů krát velikost abecedy.

Nové návody rozlišují počet stavů, počet přechodů a cenu použité implementace. Program pro obousměrná slova celý součin hran neukládá a sdílí opakované části zpětného kroku. Program pro zárodečná slova pracuje s dosaženými dvojicemi a používá paměťové struktury popsané na své kartě.

### Molekuly: nejmenší zkrácený strom může mít dva vrcholy

Na [straně 37](zdroje/pal_skripta.pdf#page=37) se seznam `list2` vytvoří jen uvnitř cyklu pro více než dva zbývající vrcholy. Pak se ale vždy čte jeho velikost. Dva trojúhelníky spojené jedinou hranou jsou povolená molekula; po zkrácení dají právě dva vrcholy. Cyklus neproběhne a Java použije `null`. Nové [řešení molekul](skripta/cpp/06_molekuly.cpp) zpracuje i tento malý strom. Případ je součástí nezávislých testů.

### Lehmerovy generátory: chybí spuštění výpočtu a číselné typy jsou úzké

V otištěné funkci `solve` na [straně 84](zdroje/pal_skripta.pdf#page=84) zůstanou počítadla nulová: není zavoláno generování součinů ani `process`. Samotný přepis této funkce by proto stále vracel `0 0`. [Nový program](skripta/cpp/16_lehmer.cpp) doplňuje generování všech povolených součinů.

Součin různých prvočinitelů navíc může překročit 32bitový `int` a mezivýsledky modulárního násobení na straně 83 mohou překročit i 64 bitů. C++ používá 64bitový součin faktorů a 128bitový mezivýsledek násobení. Návod vysvětluje, proč převod na širší typ musí nastat **před násobením**.

## Nově doplněné programy

Kapitoly **5 — Město Horizon** a **12 — Krátká obousměrná slova** obsahují slovní rozbor, ale žádný kompletní Java program. C++ verze jsou tedy nově napsané implementace, nikoli přepis neexistujícího kódu. Mají stejný formát vstupu a výstupu jako příslušná zadání.

## Úpravy pro použití v C++ a na velkých datech

- Všechny programy jsou samostatné soubory s vlastním `main`. Neobsahují odkazy na naše pomocné hlavičky ani požadavek na Javu.
- Proměnné a funkce mají čitelné názvy; české komentáře popisují význam dat a důvod důležitých kroků. Číslování vstupu je vysvětlené u každé úlohy.
- U hlubokých grafových průchodů používáme vlastní zásobník místo volání funkce na statisíce úrovní.
- U gravitačních vln je přidané zrychlení: opakované posuzování každé skupiny hran pracuje s malou částí připravené kostry. Návod nejprve vysvětlí jednodušší myšlenku a teprve potom tuto optimalizaci.
- Číselné výpočty používají dostatečně široké typy a podle potřeby 128bitový mezisoučin. Typ `long long` na levé straně přiřazení sám neochrání násobení, které už přeteklo napravo.
- Původní Java výpis má i neúplné deklarace, například `swap` v kapitole 1 a odkaz na člen `E` v kapitole 2. Nové soubory se překládají samostatně; přepis netransportuje tyto syntaktické nedostatky.

Zrychlení nebo přejmenování funkcí zde samo o sobě neznamená chybu původního algoritmu. [Přehled ověření](SKRIPTA_OVERENI.md) uvádí, které příklady a nezávislé reference skutečně prošly. U místních časů nelze předpokládat stejný výkon školního počítače.
