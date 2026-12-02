# 09 · Izomorfismus stromů, centra a certifikát

**Stromy a izomorfismus · C++ modul**

## Kdy tuto kartu otevřít

Porovnáváš tvar stromů bez ohledu na čísla uzlů. Nejdřív ověř, zda záleží na kořeni, pořadí dětí, barvách nebo klíčích.

## Postup krok za krokem

1. U nekořenového stromu najdi jedno nebo dvě centra opakovaným odstraněním celé vrstvy listů.
2. Zakořeň strom v centru. Při dvou centrech stačí porovnat jedno centrum prvního stromu s oběma druhého.
3. Zpracuj uzly od listů nahoru. Typ listu odpovídá prázdnému seznamu.
4. Typ vnitřního uzlu je seřazený seznam typů jeho dětí; shodným seznamům přiděl stejné celé ID ve sdíleném slovníku.
5. Porovnej typy kořenů. Při barevných uzlech musí klíč obsahovat i barvu.

## Malý příklad

Kořen se dvěma listy má seznam [L,L], řetěz tří uzlů zakořeněný na konci má [typ([L])]. Jako zakořeněné stromy se liší; po správném zakořenění v centru jsou to stejné neorientované třívrcholové stromy.

## Co přesně upravit pro nové zadání

`tree_isomorphic(a,b)` počítá pouze neobarvené neorientované stromy. U uspořádaných dětí seznam NEŘAĎ. Pokud se požaduje přímo přednáškový certifikát, list je `01`, uzel `0 + seřazené certifikáty dětí + 1`; dvě centrální poloviny se spojí ve vzestupném pořadí bez dalšího obalu.

## Čas a paměť

Centra O(N). Internování omezuje kopírování dlouhých řetězců; map s vektorovými klíči má cenu i za porovnání vektorů, konzervativní mez O(N² log N), běžné malé stupně výrazně levnější. Řetězcové certifikáty všech podstromů mohou potřebovat O(N²) paměti.

## Kdy se tento postup pokazí

Číselná ID z nezávislých slovníků nejsou porovnatelná. Centrum není centroid. Hash může kolidovat; dodaný slovník porovnává přesné seznamy. Cyklus ve vstupu tuto metodu ruší.

## Podklady a návaznosti

[pal07, s. 14–25](../zdroje/prednasky/pal07.pdf#page=14); [cviso-1, úlohy 7–11](../zdroje/cviceni/cviso-1.pdf#page=2); [Border Networks](../karty/border_networks.md).

[Otevřít C++ modul](../sablony/stromy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
