# Dvě disjunktní skupiny stejného tvaru

[Kód](../reseni/smugglers.cpp) · [Zadání](../zadani/smugglers.txt)

Vybereme dva souvislé indukované podgrafy s P vrcholy a C hranami. Musejí být
izomorfní a nesmějí sdílet vrchol. Hrany mezi oběma skupinami nejsou zakázané.

## Výběr a klasifikace

Rekurze `enumerate` vybírá vzestupně P vrcholů. Průběžně počítá hrany uvnitř
vybrané skupiny a zahodí větev, která má hran příliš mnoho. Hotový kandidát
musí mít přesně C hran a musí být souvislý.

Hrany malého grafu zakódujeme do nejvýše 21 bitů. `cache` uchovává už určený
typ tohoto přesného kódu. Filtr podle stupňů a stupňů sousedů zúží možné třídy;
samotnou shodu potvrdí přesné hledání bijekce vrcholů. Hash ani posloupnost
stupňů zde nejsou náhradou důkazu izomorfismu.

## Disjunktní dvojice

Vrcholy skupiny reprezentuje 32bitová maska. Disjunktnost je `mask1 & mask2 == 0`.
Pro každou třídu postavíme binární trie masek. Při dotazu na disjunktní skupinu
nemusíme navštívit větev s kolidujícím bitem ani podstrom, jehož všichni
kandidáti obsahují společný kolidující vrchol. Pořadí indexů zajistí, že
každou dvojici vytvoříme jednou. Nakonec řadíme skutečné výstupní řádky.

## Úpravy a složitost

Chceš-li pouze počet dvojic, můžeš nahradit ukládání řádků čítačem.
Značky nebo váhy vrcholů musí vstoupit do filtrů i přesného porovnání.
Nezaměňuj disjunktnost za požadavek bez hran mezi skupinami.

Enumerace má až `binom(N,P)` kandidátů. Izomorfismus malých grafů může
v nejhorším případě zkoušet `P!` přiřazení, trie zase může navštívit mnoho
větví. Kód omezení P≤7 využívá přímo a není určen pro velké P.
