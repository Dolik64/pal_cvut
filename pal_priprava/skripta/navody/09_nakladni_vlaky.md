# Výprava nákladních vlaků

## Co počítáš

Rozděl vagony v jejich původním pořadí na souvislé skupiny. Každá skupina musí jít přestavět na stejnou cílovou formaci nejvýše `C` změnami. **Levenshteinova vzdálenost** je nejmenší počet vložení, smazání a přepsání znaku potřebných k přestavbě. Spočítej nejmenší i největší počet skupin, kterými odvezeš celou řadu.

## Vstup a výstup

Na prvním řádku je posloupnost vagonů ve stanici, na druhém požadovaná formace. Obě používají malá písmena `a` až `z`. Na třetím řádku je limit změn `C`. Vypiš na jeden řádek nejmenší a největší počet vlaků v tomto pořadí.

## Zkus si to ručně

Pro `stanice = ab`, `formace = ab`, `C = 1` může odjet jeden vlak `ab` bez úpravy. Mohou odjet i dva vlaky `a|b`. V prvním doplníš `b`, ve druhém doplníš `a`. Výstup je `1 2`. Při hledání maxima zajímají i kratší vyhovující skupiny.

## Kde to najdeš v programu

1. `minimum[i]` a `maximum[i]` v `main` říkají, kolika vlaky lze odvézt prvních `i` vagonů. Pro `i = 0` jsou obě hodnoty 0. Nedosažitelný začátek poznáš podle `maximum[i] == -1`.
2. `nabidni_vlaky` ze zvoleného začátku postupně porovnává úseky s cílovou formací. Buňka `D[i][j]` znamená cenu úpravy prvních `j` vagonů zkoumaného úseku na prvních `i` znaků formace. Vyplní se jako nejmenší ze tří variant. Shodné znaky na diagonále stojí 0, přepsání stojí 1 a smazání i vložení stojí 1.
3. Počítají se pouze buňky v pásu `|i-j| <= C`. Při větším rozdílu délek by samotné dorovnání délky překročilo limit. Ve dvou pracovních řádcích se proto i okraje pásu doplní tak, aby se z nich nemohla šířit stará hodnota po předchozím startu.
4. Poslední řádek tabulky obsahuje ceny všech použitelných délek vlaku pro tento začátek. Každý konec s cenou nejvýše `C` dostane kandidáty `minimum[začátek] + 1` a `maximum[začátek] + 1`.

## Jak program přizpůsobit

- Chceš-li i konkrétní rozdělení, přidej do `main` dvě pole rodičů. V `nabidni_vlaky` při skutečném zlepšení minima nebo maxima ulož pro daný konec odpovídající začátek. Pak můžeš od celkové délky krokovat zpět k nule a pořadí výsledných úseků obrátit.
- U zákazu přepisování ponech diagonální přechod jen při shodě znaků. Cena při nerovných znacích pak vznikne pouze smazáním nebo vložením. Při jiných cenách znovu odvoď šířku pásu podle nejnižší ceny změny délky.
- Zachovej procházení začátků zleva doprava. Přechody přidávají vždy neprázdný vlak a míří dopředu. Když bude nové zadání dovolovat `C >= F`, omez nejkratší zkoušenou délku na 1, aby nevznikl přechod ze začátku do stejného místa.

## Čas, paměť a hraniční zkoušky

Pro `W` vagonů a formaci délky `F` potřebuje řešení nejvýše `O(W·F·(C+1))` času a `O(W+F+C)` paměti. Skripta znovu počítají vzdálenost pro každý zkoušený úsek. Tady jeden výpočet pro stejný začátek pokrývá všechny délky a používá jen dva řádky.

Zkus úsek délky přesně `F-C`, úsek délky `F+C`, celý řetězec jako jeden vlak a začátky, ke kterým se nedá dojít. Například stojí-li ve stanici `cab` a cílem je `ab` s limitem 1, samotné první `c` nemůže odjet, ale celý úsek je platný.

[Skripta, str. 48–52](../../zdroje/pal_skripta.pdf#page=48) · [Editační vzdálenost](../../algoritmy/editace.md) · [Dynamické programování](../../algoritmy/dp.md)
