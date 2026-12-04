# Krátká obousměrná slova

## Co počítáš

Najdi nejkratší slovo, které automat přijme při čtení zleva i po otočení. Při shodě délek vyhraje slovo, které je dřív podle abecedy. **Nedeterministický automat** může mít po jednom písmenu několik možných dalších stavů. K přijetí slova stačí, aby alespoň jedna cesta ze stavu 0 skončila v koncovém stavu.

## Vstup a výstup

První řádek obsahuje `N S`, počet stavů a velikost abecedy. Následuje `N` řádků v pořadí podle čísel stavů `0` až `N-1`. Každý začíná číslem stavu a označením `F` pro koncový stav nebo `-`. Za každým znakem od `a` po `a + S - 1` jsou čísla všech jeho cílů. Seznam cílů může být prázdný a čísla nemusejí být seřazená.

Vypiš jediný řádek s výsledným slovem. Pokud je stav 0 koncový, nejkratší je prázdné slovo a výstupem je prázdný řádek. Zadání zaručuje řešení délky nejvýše 50.

## Zkus si to ručně

Automat začne ve stavu 0. Po `a` může do 1 nebo 2. Ze stavu 1 lze po `b` do jediného koncového stavu 3 a ze stavu 2 do něj vede `a`. Ze stavu 0 se po `b` dá jít také do 4 a z něj po `a` do 3. Přijatá slova jsou `aa`, `ab` a `ba`. Všechna jsou obousměrná, takže vyhraje `aa`. Větev přes stav 1 může být ve vstupu první a cesta přes ni dává až `ab`.

## Kde to najdeš v programu

1. `main` načte každý řádek pomocí `getline`. Písmeno přepne aktuální seznam a následující čísla jsou jeho cíle. Přechody zapíše do `dopredu` a s obrácenou šipkou do `dozadu`.
2. `najdiSlovo` sleduje dvojice stavů. Levý stav je v původním automatu, pravý v obráceném. Obrácený automat má počáteční stavy ve všech původních stavech `F` a končí ve stavu 0. Při čtení stejného slova oba automaty ověřují podmínky současně.
3. BFS jde od koncových dvojic `(F, 0)` ke startům `(0, F)`. První vrstva má prázdné pokračování. Pro další vrstvu zkus `a` před všemi pokračováními z minulé vrstvy, pak `b` před všemi a tak dál. Minulá vrstva už je seřazena podle svých nejlepších slov, takže nové dvojice přibývají ve správném pořadí.
4. První dosažený start dává nejkratší a při shodě délek nejmenší slovo. Pole `dalsi` a `znakDoDalsiho` drží pro každou dvojici jeden krok až ke konci, ze kterých se slovo složí.
5. Tabulka `vyzkouseno` sdílí práci při hledání předchůdců. Pro stejnou trojici `(písmeno, pravý cílový stav, levý předchůdce)` je seznam dvojic předchůdců vždy stejný. Poprvé ho zpracujeme s nejlepším dostupným pokračováním.

## Jak program přizpůsobit

- Pro průnik dvou různých automatů změň zdroj přechodů vpravo a počáteční i koncové dvojice. Hotový vzor má kapitola [Zárodečná slova](13_zarodecna_slova.md).
- Pro jinou abecedu si předem urči pořadí znaků a změň mapování znaku na index. Zachovej smyčku přes znaky nad celou vrstvou BFS. Pouhé seřazení hran každého stavu může zvolit horší slovo ze stejně dlouhé větve.
- Pro otázku, zda slovo vůbec existuje, stačí zastavit u prvního startu a vrátit ano. U přechodů bez písmene nebo s různou délkou musíš upravit práci s vrstvami.

## Čas, paměť a hraniční zkoušky

Pro `T` přechodů vstupního automatu je horní mez času `O(S·N² + N·T)`. Jednu dvojici zpracujeme nanejvýš jednou pro každý znak. Při průchodu seznamem levých předchůdců se každý vstupní přechod opakuje nejvýše pro `N` pravých stavů. Díky `vyzkouseno` se také každý pravý seznam prochází nejvýše pro `N` levých předchůdců. Paměť je `O(S·N² + T)`.

Zkus koncový stav 0, několik koncových stavů, neseřazené cíle stejného písmene a ruční příklad, ve kterém má jeden prefix více cest.

## Co se upravilo proti skriptům

Kapitola obsahuje rozbor a příklady, takže jde o nově dopsanou implementaci v C++17. Na str. 63 jsou dvě nepřesnosti. Řazení hran uvnitř jednotlivých stavů obecně nestačí pro lexikografické minimum u nedeterministického automatu. Pokud má každý stav po `a` až `N` cílů, jedna dvojice může mít až `N²` přechodů po `a`, takže explicitní průnik může mít až `N⁴` hran po jediném znaku. Program staví jen vrstvy a nevytváří seznam těchto hran.

[C++17](../cpp/12_obousmerna_slova.cpp) · [První ukázkový vstup](../tests/12_obousmerna_slova/sample1.in) · [Skripta, str. 62–63](../../zdroje/pal_skripta.pdf#page=62) · [Automaty](../../algoritmy/automaty.md) · [Produkt stavů](../../algoritmy/produkt.md) · [BFS](../../algoritmy/bfs.md)
