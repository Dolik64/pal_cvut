# Počítání Lehmerových generátorů

## Co počítáš

Lehmerův generátor dělá krok `další = R·aktuální mod M`. Pro prvočíselné `M` vystřídá všech `M-1` nenulových hodnot, jestliže je `R` **primitivní kořen**. To znamená, že mocniny `R` projdou všemi nenulovými zbytky, než se vrátí k 1. Pro každý vhodný prvočíselný modul hledej nejmenší takové `R`.

## Vstup a výstup

Vstup je jeden řádek `Mmax D`, kde `3 ≤ Mmax ≤ 4·10¹⁴` a `3 ≤ D ≤ 40`. Vhodný modul je prvočíslo `M ≤ Mmax`, pro které má `M-1` alespoň jednoho prvočíselného dělitele a všichni jsou nejvýše `D`. Vypiš `L Rmax`, počet vhodných modulů a největší ze zjištěných nejmenších kořenů. Modul 2 se vynechá, protože `M-1 = 1` žádné prvočíselné dělitele nemá.

## Zkus si to ručně

Pro `Mmax = 10` a `D = 3` zkoušej sudé součiny dvojek a trojek nejvýše 9. Jsou to 2, 4, 6 a 8. Po přidání jedné vzniknou moduly 3, 5, 7 a 9. Devítka je složená a kořen se nepočítá.

Pro `M = 7` je `M-1 = 2·3`. Kandidát `R = 2` má `2³ mod 7 = 1`, takže cyklus je příliš krátký. Pro `R = 3` vyjde `3³ mod 7 = 6` a `3² mod 7 = 2`. Ani jedno není 1, proto 3 vyhovuje. Pro moduly 3 a 5 stačí 2. Výstup je `3 3`.

## Kde to najdeš v programu

1. `main` vezme prvočísla `≤ D` a začne součinem 2. Pro všechny vhodné moduly je `M` liché, takže `M-1` je sudé.
2. `projdiSoucin` zkouší přidávat prvočísla v neklesajícím pořadí. Stejné prvočíslo může přidat znovu, a tím zvýšit jeho exponent. Tento postup sestaví každý povolený součin jednou. Zároveň pamatuje `soucinRuznych`, součin jeho různých prvočísel.
3. `nejmensiKoren` vyřadí násobky malých prvočísel a zkouší `R` od 2. Pro každý různý prvočinitel `p` čísla `M-1` zkontroluje `R^((M-1)/p) mod M`. Hodnota 1 znamená, že cyklus je kratší než `M-1`. Pro `p = 2` musí prvočíselný modul dát buď 1, nebo `M-1`, tedy zbytek odpovídající `-1`. Jiný zbytek už prokazuje složenost.
4. Když poloviční mocnina vyjde `-1`, celá mocnina `R^(M-1)` má zbytek 1. Když zároveň všechny kratší testy vyšly jinak než 1, má cyklus opravdu délku `M-1`. V tom případě obsahuje všechny nenulové zbytky, přičemž každý má násobicí inverzi. To je možné jen u prvočíselného modulu.
5. Pokud se do kandidáta 23 nenajde ani kořen ani důkaz složenosti, `jePrvocislo` použije Millerův–Rabinův test s devíti pevnými základy. Pro zadanou mez je test přesný. Funkce `umocniModulo` počítá mocniny opakovaným čtvercováním a `vynasobModulo` používá 128bitový mezivýsledek před dělením. [Důkaz meze pro devět základů](https://arxiv.org/abs/1207.0063)

## Jak program přizpůsobit

- Pro výpis jednotlivých generátorů přidej výpis `modul koren` v `projdiSoucin` při nenulovém kořenu. Pokud výstup vyžaduje seřazení podle `M`, ulož dvojice a nakonec je seřaď.
- Při větším `D` vytvoř seznam malých prvočísel sítem. Část s hledáním součinů se nemění, ale jejich počet může výrazně vzrůst.
- Chce-li úloha povolit i `M = 2`, připočti zvlášť `(2, 1)`. Jinak zachovej počáteční součin 2.
- U vyšší hranice modulu znovu ověř mez platnosti pevných základů v `jePrvocislo` a šířku mezivýsledků. Převod na `__uint128_t` patří před násobení.

## Čas, paměť a hraniční zkoušky

Každý povolený součin `M-1` vznikne jednou. Jeden test kandidáta na kořen stojí nejvýše `O(F·log M)`, je-li `F` počet různých faktorů součinu. Případný test prvočíselnosti přidá nejvýše devět podobných výpočtů mocnin. Celkový čas závisí na počtu povolených součinů a na tom, kolik kandidátů na kořen se u každého modulu zkusí. Paměť pro seznam faktorů a volání je `O(D + log Mmax)`. U největšího vstupu `400000000000000 40` trvala místní zkouška přibližně 10 sekund.

Zkus `Mmax = 3`, složený modul po přidání jedné, modul s opakovaným prvočinitelem v `M-1` a modul, kde nejmenší kořen není 2.

## Co se upravilo proti skriptům

V Javě na str. 84 funkce `solve` inicializuje počítadla na nulu a vrátí je bez volání generování součinů nebo `process`. V otištěné podobě by tedy dala `0 0` i pro ukázky. C++ doplňuje chybějící generování. Součin různých faktorů se v Javě vešel pouze do typu `int`, přestože už součin prvočísel 2 až 29 je 6 469 693 230. Také některé posuny v `mulmod` ze str. 83 převyšují rozsah `long`. Tady je součin faktorů 64bitový a modulární mezivýsledek 128bitový.

[C++17](../cpp/16_lehmer.cpp) · [První ukázkový vstup](../tests/16_lehmer/sample1.in) · [Skripta, str. 81–85](../../zdroje/pal_skripta.pdf#page=81) · [LCG, Lehmer a primitivní kořen](../../algoritmy/lcg.md) · [Prvočísla](../../algoritmy/prvocisla.md)
