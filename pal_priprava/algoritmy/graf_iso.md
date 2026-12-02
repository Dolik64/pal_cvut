# 10 · Izomorfismus malých grafů a backtracking

**Stromy a izomorfismus · Postup / pseudokód**

## Kdy tuto kartu otevřít

Hledáš přejmenování vrcholů, shodné malé sítě nebo kopii vzoru v síti. Rozliš úplný izomorfismus, podgraf a indukovaný podgraf.

## Postup krok za krokem

1. Zamítni neshodné levné invarianty: pro úplný izomorfismus počet uzlů/hran, multiset stupňů a barev.
2. Pro každý vzorový uzel sestav možné obrazy. Vyber nezobrazený uzel s nejméně kandidáty.
3. Zkus dosud nepoužitý obraz v. Zkontroluj vztahy ke všem již zobrazeným uzlům.
4. Indukovaný podgraf vyžaduje shodu hran I NEHRAN; obyčejný podgraf vyžaduje jen zachování hran.
5. Při konfliktu se vrať. Při úplném přiřazení ulož výsledek nebo skonči, pokud stačí existence.

## Malý příklad

Cyklus C6 a dvě oddělené trojúhelníkové komponenty mají šest vrcholů stupně 2. Stupně shodné, grafy neizomorfní. Samotné třídění stupňů proto nestačí.

## Co přesně upravit pro nové zadání

V [Network Transfer](../reseni/network_transfer.cpp) hledej kontrolu kompatibility a generování kandidátů. U vložení do většího grafu nesmíš požadovat přesnou rovnost celkového stupně hostitele a vzoru, protože hostitel má další sousedy mimo vybranou podmnožinu. Rozliš počet zobrazení a počet různých množin vrcholů; automorfismy je násobí.

## Čas a paměť

Nejhorší případ až faktoriální počet přiřazení, pro vzor k v n uzlech až n!/(n−k)!. Prořezávání negarantuje rychlost. Nejprve spočítej velikost kandidátních tříd.

## Kdy se tento postup pokazí

Greedy přiřazení prvního kompatibilního uzlu nemusí fungovat. Větší symetrické instance mohou být těžké i po filtrování. Tato karta není univerzální rychlý řešič izomorfismu.

## Podklady a návaznosti

[pal07, s. 2–13](../zdroje/prednasky/pal07.pdf#page=2); [cviso-1, úlohy 1–6](../zdroje/cviceni/cviso-1.pdf#page=1); [Smugglers](../karty/smugglers.md).
