# Počítání LCG bez průchodu všech modulů

[Kód](../reseni/counting_lcg.cpp) · [Zadání](../zadani/counting_lcg.txt)

M je součinem P různých prvočísel. Plná perioda nastává právě pro
`A=1 mod M` a `gcd(C,M)=1`. Modulo každého prvočísla musí generátor být
nenulový posun; násobitel jiný než 1 by měl pevný bod. Různé prvočíselné
periody se potom spojí na periodu M.

## Prefix faktorů a poslední prvočíslo

Rekurze vybere prvních P−1 prvočísel v rostoucím pořadí. Jejich součin označme d,
poslední prvočíslo q. Pak M=d*q a přípustný interval q plyne z mezí M a
podmínky q většího než předchozí prvočinitel.

Počet A je
`floor((Amax−1)/(d*q)) − floor((Amin−2)/(d*q))`.
Pro Amin=1 má druhý člen hodnotu −1; v C++ to kód ošetřuje explicitně.

Nejprve inkluzí–exkluzí spočítáme počet C nesoudělných s d. Od něj odečteme
ta C, která jsou dělitelná q. Jelikož q je nový faktor, tyto násobky q mají
tvar q*t, kde `gcd(t,d)=1`. Opět jde o inkluzi–exkluzi, tentokrát s členy
`floor(Cmax/(s*q)) − floor((Cmin−1)/(s*q))` pro dělitele s čísla d.

## Proč není třeba procházet každé q

Všechny závislosti na q jsou celočíselné podíly `floor(K/q)`. Je-li tento
podíl k>0, zůstává stejný až do `floor(K/k)`. Program najde nejbližší změnu
mezi všemi použitými podíly a celý interval započítá najednou. Počet prvočísel
v něm je `pi(konec)−pi(zacatek−1)`.

`PrimeCounter` počítá pi přesným Lehmerovým algoritmem se sítem, funkcí phi
a cache. Tento Lehmerův algoritmus pro počítání prvočísel je jiný než
Lehmerovy pseudonáhodné generátory v sousední úloze.

## Úpravy a meze

Pro tuto kartu doporučuji přebírat celý matematický postup. Nahrazení
„různých prvočísel“ obecnými prvočíselnými mocninami by změnilo podmínky periody.
Intervalové krajní body a případ Amin=1 nesmějí být odstraněny jako drobnosti.

Čas závisí na počtu prefixů faktorů, počtu intervalů konstantních podílů
a dotazech na pi. Inkluze–exkluze pro prefix má `2^(P−1)` členů.
Paměť tvoří síto, malá tabulka phi a cache dotazů. Největší hodnoty byly
ověřeny samostatnými dotazy na pi, ale konkrétní čas v BRUTE je stále potřeba
ověřit na jeho datech a limitu.
