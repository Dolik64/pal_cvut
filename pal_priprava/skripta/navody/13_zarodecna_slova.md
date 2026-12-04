# Zárodečná slova

## Co počítáš

Najdi nejkratší slovo, které přijímají oba automaty. Zárodečné slovo je v zadání označení pro slovo nejmenší možné délky. Pokud je stejně krátkých slov víc, vyber první podle abecedy. Každý automat může po stejném písmenu pokračovat do více stavů. Stačí jedna úspěšná cesta v každém z nich.

## Vstup a výstup

První řádek je řetězec s 2 až 10 povolenými malými písmeny. Následují popisy obou automatů. Každý popis začíná `N M`, pak má `M` řádků `odkud znak kam` a jeden řádek s čísly koncových stavů bez údaje o jejich počtu. Každý automat začíná ve stavu 0. Vypiš na jeden řádek nalezené slovo. Zadání zaručuje, že existuje a je neprázdné.

## Zkus si to ručně

První automat má `0 --a--> 1` a `0 --a--> 2`. Z 1 jde po `b` do koncového stavu 3, z 2 do něj jde po `a`. Druhý má `0 --a--> 1` a z 1 vede `a` i `b` do koncového stavu 2. Oba přijímají `aa` i `ab`. Pro nejkratší společné slovo vyhraje `aa`.

Z koncové dvojice `(3, 2)` se lze po `a` vrátit do `(2, 1)` a po `b` do `(1, 1)`. V další vrstvě oběma pokračováním předřadíme `a`. Start `(0, 0)` se poprvé najde přes `(2, 1)`, takže čteme `aa`.

## Kde to najdeš v programu

1. `nactiAutomat` ukládá ke každému cíli a znaku seznam všech stavů, odkud do něj přechod vede. Koncové stavy bere z celého posledního řádku.
2. `najdiSlovo` představí oba automaty běžící současně dvojicí stavů `(levý, pravý)`. Pro dvojici cílů a písmeno zkusí všechny dvojice jejich předchůdců po tomto písmenu.
3. První vrstva BFS obsahuje všechny dvojice koncových stavů. V jedné vrstvě mají nejlepší pokračování stejnou délku. Přidáme `a` před všechna pokračování v jejich pořadí, potom další znak abecedy. Tím nové dvojice objevujeme zleva podle slov.
4. Pro každou dvojici stačí uložit první pokračování pomocí `dalsi` a `znakDoDalsiho`. Po dosažení startu `(0, 0)` z těchto kroků přečteme odpověď.

## Jak program přizpůsobit

- Pro jiné vstupní rozložení změň `nactiAutomat`. Když každý automat může začít ve více stavech, použij všechny povolené startovní dvojice a skonči u první nalezené.
- Pokud zadání chce jen délku, stačí počítadlo vrstev v `najdiSlovo`. Pro výpis slova ponech odkazy a znaky.
- Pro průnik musí oba automaty provést přechod po stejném znaku a pro přijetí musí být oba v koncovém stavu. Stačí-li přijetí jedním automatem, BFS nad průnikem už řeší jinou otázku.

## Čas, paměť a hraniční zkoušky

Pro dva automaty o `N₁` a `N₂` stavech a abecedu o `S` znacích stojí průchod dvojicemi `O(S·N₁·N₂)`. Přidej nejvýše součet `T₁(c)·T₂(c)` přes znaky `c`, kde `Tᵢ(c)` je počet přechodů automatu `i` po znaku `c`. Program ukládá `O(N₁·N₂)` údajů o dvojicích plus popisy obou automatů.

Zkus neseřazenou nebo nesouvislou abecedu, více koncových stavů a dvě možnosti po stejném prvním písmenu, z nichž ta uvedená dříve vede k horšímu slovu.

## Co se upravilo proti skriptům

Java na str. 66–69 vytváří celý průnik a ukládá každé dvojici řetězec. Tady průnik procházíme podle potřeby a skládáme jen výsledné slovo. Odhad počtu hran na str. 65 odpovídá deterministickému případu. V nedeterministickém vzniká pro znak až součin počtů hran uvedený výše.

[C++17](../cpp/13_zarodecna_slova.cpp) · [První ukázkový vstup](../tests/13_zarodecna_slova/sample1.in) · [Skripta, str. 64–69](../../zdroje/pal_skripta.pdf#page=64) · [Automaty](../../algoritmy/automaty.md) · [Produkt stavů](../../algoritmy/produkt.md) · [BFS](../../algoritmy/bfs.md)
