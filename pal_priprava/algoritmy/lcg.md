# 23 · LCG, Lehmer, perioda a primitivní kořen

**Čísla · C++ modul**

## Kdy tuto kartu otevřít

Posloupnost x←(a·x+c) mod m, požadavek plné periody, hledání parametrů nebo násobicí generátor s prvočíselným modulem.

## Postup krok za krokem

1. Rozliš smíšený LCG (c může být nenulové) a Lehmerův násobicí generátor (c=0).
2. Plná perioda m pro LCG: gcd(c,m)=1; každé různé prvočíslo p dělící m dělí a−1; je-li m dělitelné 4, musí 4 dělit a−1.
3. Pro Lehmer s prvočíslem p a nenulovým seedem je perioda řád a modulo p.
4. Začni d=p−1. Pro každý různý prvočinitel q čísla p−1 opakovaně děl d číslem q, pokud a^(d/q) mod p=1.
5. Plná Lehmerova perioda p−1 znamená, že a je primitivní kořen.

## Malý příklad

LCG a=7,c=5,m=18 má plnou periodu: gcd(5,18)=1, 2 i 3 dělí 6, podmínka 4 není potřeba. Lehmer a=5,p=13 má periodu 4, nikoli 12.

## Co přesně upravit pro nové zadání

`full_period_lcg(a,c,m)` a `prime_order(a,p)`; druhá funkce PŘEDPOKLÁDÁ prvočíslo p. Pro rychlý skok o t kroků slož afinní transformace: (a,b)∘(c,d)=(ac,ad+b) mod m a použij binární mocnění. Nevyžaduje inverzi a−1, která nemusí existovat.

## Čas a paměť

Podmínky LCG vyžadují rozklad m, řád rozklad p−1 a O(log p) kroků mocnění pro každé zkoušení. Faktorizace může být hlavní cena.

## Kdy se tento postup pokazí

Perioda kombinovaného generátoru nemusí být součin period: pro dvojici stavů je to za vhodného startu lcm; pozorovaná výstupní hodnota může mít ještě kratší periodu. Nulový seed Lehmeru zůstává nulový.

## Podklady a návaznosti

[pal07_2015, s. 5–14](../zdroje/prednasky/pal07_2015.pdf#page=5); [cvrndprimes 4–5](../zdroje/cviceni/cvrndprimes.pdf#page=1); [Counting LCG](../karty/counting_lcg.md); [Lehmer](../karty/lehmer.md).

[Otevřít C++ modul](../sablony/cisla.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
