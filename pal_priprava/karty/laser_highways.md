# Silniční síť s neklesajícím přibližováním k cíli

[Kód](../reseni/laser_highways.cpp) · [Zadání](../zadani/laser_highways.txt) · [První test](../tests/laser_highways/sample1.in)

Index města je minimální počet silnic do hlavního města. Po vybraných silnicích
musí existovat cesta do hlavního města, na které index nikdy nevzroste. Mezi
stejnými indexy se tedy pohybovat smí. Minimalizuje se součet cen vybraných hran.

## Převod na obyčejnou minimální kostru

1. BFS určí `layer[u]`, nezávisle na cenách modernizace silnic.
2. Hranu uvnitř stejné vrstvy ponecháme.
3. U hrany mezi vrstvami nahradíme její nižší konec virtuálním kořenem.
   Cena se nezmění. Jako ID virtuálního kořene použijeme hlavní město.
4. Na takto změněném grafu spustíme Kruskala.

Příklad: ve vrstvě jsou A a B; sestup z A stojí 5, sestup z B stojí 100,
hrana A–B stojí 1. Vybereme sestup z A a hranu A–B za celkem 6. Výběr
samostatné nejlevnější sestupné hrany pro každé město by nesprávně zaplatil 105.

## Proč smíme sloučit nižší konce

Každá vyšší vrstva potřebuje propojit své vrcholy k alespoň jednomu sestupu
v každé vybrané skupině. V nižší vrstvě už lze stejným principem pokračovat
do hlavního města. Konkrétní nižší koncový vrchol proto nemění požadavek
řešený uvnitř vyšší vrstvy. Po náhradě se jednotlivé vrstvy potkají jen ve
společném kořeni a jejich minimální ceny se sečtou.

## Co změnit a co zachovat

- Cenu modernizace měň v `Edge.w`; nemění způsob výpočtu BFS vrstev.
- Pokud nové zadání dovolí pouze **přísně** klesající indexy, hrany uvnitř
  vrstvy už použít nesmíš; pro každý necentrální vrchol stačí nejlevnější sestup.
- Pokud chceš vypsat konkrétní silnice, uschovej původní konce a ID hrany.
  V současném programu se konce přepisují a výstup obsahuje pouze cenu.
- Obyčejný Kruskal přímo na původním grafu nezajišťuje požadovanou monotónnost.

## Složitost

BFS `O(N+M)`, Kruskal `O(M log M)`, paměť `O(N+M)`. Pro malý rozsah cen je
možné později nahradit řazení přihrádkami; současná verze používá běžný `sort`.
