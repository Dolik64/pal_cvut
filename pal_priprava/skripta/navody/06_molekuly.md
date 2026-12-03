# Identifikace molekul podle struktury

## Co počítáš

Seskup molekuly, které mají stejné vazby po vhodném přečíslování atomů. Počet vazeb atomu se nazývá **stupeň**. V každém cyklu je právě jeden atom stupně 3, který spojuje cyklus se zbytkem molekuly. Všechny ostatní atomy v tom cyklu mají stupeň 2. Díky tomu můžeš celý cyklus nahradit listem se značkou udávající délku cyklu.

## Vstup a výstup

První řádek obsahuje `M A B`. Následuje `M` bloků po `B` řádcích s dvojicemi atomů spojených vazbou. Atomy jsou v každém bloku číslované od 1 do `A`. Na výstup napiš velikosti všech skupin vzestupně na jeden řádek. Součet výstupních čísel musí být `M`.

## Zkus si to ručně

Trojúhelníky `1–2–3–1` a `4–5–6–4` spoj hranou `1–4`. Po zkrácení zbude hrana mezi dvěma listy, oba mají značku 3. Oba jsou zároveň středy. Pomocný kořen má dva potomky se zápisy `(3)`, takže celý zápis je `((3)(3))`. Druhá molekula se stejnými vazbami a jiným číslováním dá stejný zápis. Pro tyto dvě molekuly vyjde jeden řádek s číslem `2`.

## Kde to najdeš v programu

1. `zkrat_cykly` vynechá atomy stupně 2. Když z ponechaného atomu vstoupí do cyklu, jde jeho vnitřkem až zpět k atomu, od něhož vyšla. Spočítá délku a uloží ji k tomuto atomu.
2. `najdi_stredy` současně odebírá celé vrstvy koncových uzlů. Když zbudou jeden nebo dva uzly, jsou to středy.
3. `sestav_certifikat` přidá pomocný kořen napojený na středy. Od listů nahoru přiřadí stejným podstromům stejné číslo podle značky v uzlu a seřazených čísel jeho dětí. Díky tomu seřadí děti nezávisle na pořadí vstupních vazeb. Následně zapíše celý strom do jednoho řetězce závorek.
4. `main` zvyšuje četnost hotového zápisu v mapě. Po načtení všech molekul seřadí četnosti.

## Jak program přizpůsobit

- U obyčejných stromů přeskoč `zkrat_cykly` a vytvoř `Strom` přímo ze sousednosti, se všemi značkami 0. U stromu s daným kořenem postav pomocný kořen přímo nad něj.
- Pokud se mají porovnávat i barvy atomů, přidej je do podpisu uzlu i do výsledného zápisu. Uvnitř zkráceného cyklu bys musel uchovat celé pořadí barev od místa připojení v kanonickém směru.
- Zachovej řazení dětí u neorientovaných stromů, jejichž větve nemají zadané pořadí. Při větším maximálním stupni změň pevné pole `Podpis` na vektor. Čísla tvarů vypočtená zvlášť ve dvou molekulách jsou pomocná a odpověď vzniká porovnáním celých zápisů.
- Před použitím `zkrat_cykly` ověř podmínku jediného místa připojení každého cyklu. U obecného grafu se cyklus může napojovat na více míst a tato redukce by ztratila strukturu.

## Čas, paměť a hraniční zkoušky

Pro jednu molekulu trvá zkrácení a odřezání listů `O(A+B)`. Řazení podpisů v jednotlivých výškách se vejde do `O(A log A)`. Na jednu zpracovávanou molekulu stačí `O(A+B)` paměti. Mapa navíc drží po jednom hotovém zápisu pro každý různý tvar.

Zkus přečíslovat atomy a zamíchat řádky vazeb. Zkus dvě stejně dlouhé kružnice napojené na jednu větev a na dvě různé větve. Přidej případ, kdy po zkrácení zbudou přímo dva listy. V něm se ve skriptech tělo cyklu `while (counter > 2)` ve funkci `certificate` přeskočí, takže `list2` zůstane `null`. Převod bere středy rovnou z počáteční vrstvy listů.

[Skripta, str. 34–38](../../zdroje/pal_skripta.pdf#page=34) · [Izomorfismus stromů](../../algoritmy/strom_iso.md) · [Průchod grafem](../../algoritmy/dfs.md)
