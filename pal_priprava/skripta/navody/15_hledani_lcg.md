# Hledání lineárních kongruentních generátorů

## Co počítáš

Znáš jeden krok `x0 → x1` generátoru `x1 = (A·x0 + C) mod M`. Spočítej, pro kolik modulů `M` existuje vyhovující generátor s plnou periodou. Modul má přesně `F` **různých prvočíselných dělitelů**. Například `18 = 2·3²` má dva, přestože se trojka opakuje. Pro každé `M` vyžaduje zadání nejmenší možné `A > 1` splňující podmínky dělitelnosti. Pak je `C` určené krokem jednoznačně.

## Vstup a výstup

Na jediném řádku je `F Mmax x0 x1`, kde `1 ≤ F ≤ 8`, `2 ≤ Mmax ≤ 10⁹` a obě hodnoty jsou mezi 0 a `Mmax-1`. Hledaný modul musí být větší než obě hodnoty a nejvýše `Mmax`. Vypiš jediný počet vyhovujících trojic `A C M`.

## Zkus si to ručně

Pro `2 20 7 6` zkus `M = 18`. Každý faktor 2 a 3 musí dělit `A-1`, takže nejmenší `A > 1` je 7. Číslo 18 není dělitelné 4, žádná další podmínka se nepřidává. Z kroku dostaneme `C = (6 - 7·7) mod 18 = 11`. Číslo 11 není násobek 2 ani 3, takže generátor vyhovuje.

Zkus teď `M = 12`. Číslo `A-1` musí být dělitelné 2, 3 i 4. Nejmenší možnost je `A = 13`, která nesplňuje `A < M`. Modul se tedy vůbec nepočítá.

## Kde to najdeš v programu

1. `pripravPrvocisla` použije síto jen do meze z `mezPrvocisel`. Pro každý faktor `p` platí `A = 1 mod p`, tedy `C = x1 - x0 mod p`. Pokud `p` dělí rozdíl, dělilo by i `C` a plná perioda by nebyla možná. Takové prvočíslo rovnou vyřadíme.
2. `spocitej` volí `F` různých prvočísel vzestupně a pro každé zkouší možné exponenty. Vzestupné pořadí počítá každý rozklad jen jednou. Pokračuje jen tehdy, když se do `Mmax` vejdou i všechny ještě nevybrané faktory.
3. `dovolujeA` ověřuje, že už má modul nějaký faktor navíc oproti nejmenšímu možnému `A-1`. To vyžaduje čtverec lichého prvočísla nebo alespoň `2³`. Při `4 | M` už totiž `A-1` samo obsahuje dvě dvojky.
4. `posledniPrvocislo` kontroluje rozsah modulu. Pokud už vyšší exponent některého faktoru umožnil `A < M`, pro poslední prvočíslo může stačit exponent 1. Všechny takové volby v intervalu se rovnou započítají dvěma binárními hledáními v seznamu. Mocniny s exponentem alespoň 2 se ověří po jedné.

Nejmenší `A-1` je součin různých prvočísel modulu, při `4 | M` ještě krát 2. Tento základ dělí `M`, takže `A < M` právě tehdy, když je `M` aspoň dvojnásobný základ. Vyhovující modul proto určuje právě jedno `A` a jedno `C`. Počítání může proběhnout bez jejich výpisu.

## Jak program přizpůsobit

- Pro výpis trojic místo pouhého počtu v `posledniPrvocislo` projdi požadovaný interval po jednotlivých prvočíslech. Uchovávej součin různých faktorů. Pro každé `M` z něj spočítej `A` a pak `C = (x1 - A·x0) mod M` v intervalu `[0, M)`.
- Pokud zadání chce všechna přípustná `A`, přičti počet kladných násobků základu, které po přidání jedné zůstanou menší než `M`. Stejný filtr dělitelů rozdílu platí i pro všechny tyto násobky.
- U jiné podmínky na periodu si ověř, zda dál platí `A = 1 mod p`. Na této vlastnosti stojí vyřazení prvočísel i celé započítávání bez simulace.

## Čas, paměť a hraniční zkoušky

Síto do meze `B` stojí `O(B·log log B)` času a `O(B)` paměti. Dále záleží na počtu navštívených částečných rozkladů a na počtu zkoušených mocnin posledního prvočísla. Pro poslední faktor s exponentem 1 stojí celý rozsah `O(log P)`, kde `P` je počet prvočísel v seznamu. Hloubka volání je nejvýše `F`. Pro vstup `2 1000000000 0 1` bylo při místní zkoušce největší síto přibližně 43 MiB celkové paměti procesu.

Zkus `F = 1`, moduly 4 a 8, `x0 = x1` a rozdíl dělitelný některým prvočíslem. Pro rozsah stavů zkus, aby bylo `x0` téměř `Mmax`.

## Co se upravilo proti skriptům

Java na str. 79–80 generuje kandidátní moduly a ověřuje jejich parametry po jednom. Tato verze odvodí přípustné moduly předem z podmínek plné periody. Pro `F = 1` nemusí stavět síto až do `Mmax`, protože prvočíselný modul bez vyššího exponentu nedovoluje požadované `A`. Na str. 79 je kontrola `a > m` psaná neostře a výraz pro `c` vrátí u nulového zbytku `m`. Java tento nulový případ následně vyřadí testem dělitelnosti. Případ `a = m` při daném tvaru `A` nevznikne.

[C++17](../cpp/15_hledani_lcg.cpp) · [První ukázkový vstup](../tests/15_hledani_lcg/sample1.in) · [Skripta, str. 76–80](../../zdroje/pal_skripta.pdf#page=76) · [LCG a perioda](../../algoritmy/lcg.md) · [Prvočísla](../../algoritmy/prvocisla.md)
