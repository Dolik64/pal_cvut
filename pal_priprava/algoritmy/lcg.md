# 23 · LCG, Lehmer, perioda a primitivní kořen

## A · Vyber variantu

Pro otázku, zda smíšený LCG má plnou periodu `m`, použij Hullovu–Dobellovu podmínku. Pro skutečnou periodu Lehmerova generátoru s prvočíselným modulem a nenulovým počátečním stavem použij multiplikativní řád.

## B · Připrav vstup

Pro první variantu načti nezáporné `a, c` a kladné `m` v typu `u64`. Pro druhou ověř podmínky zadání: `p` je prvočíslo, `0 < a < p` a počáteční stav je nenulový modulo `p`. Při nulovém počátečním stavu zůstane násobicí LCG v nule a perioda je 1.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/lcg.cpp -->

## D · Zavolej funkci a uprav výstup

`full_period_lcg(a, c, m)` vrací `true` právě pro plnou periodu, samotnou kratší periodu nepočítá. `prime_order(a, p)` vrací délku periody nenulového Lehmerova generátoru. Při požadavku na primitivní kořen porovnej výsledek s `p - 1`. Ukázka tiskne `1` pro plnou periodu prvního generátoru a `4` pro periodu Lehmerova generátoru.

Ukázkový program vytiskne

```text
1
4
```

## Podrobnosti a reference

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
