# 22 · Síto, faktorizace a modulární aritmetika

## A · Vyber variantu

Pro všechna prvočísla do rozumné horní meze použij síto, pro rozklad jednotlivého menšího čísla dělení a pro mocninu modulo `m` binární exponentiaci. Pro velké 64bitové součiny prvočísel může být dělení příliš pomalé.

## B · Připrav vstup

Síto čeká nezápornou mez `int n` a potřebuje paměť úměrnou `n`. Rozklad čeká `u64 n >= 1`. Pro mocninu dej nezáporné `a, e` a kladné `m` v typu `u64`. Kód mezisoučinu používá `__uint128_t` z GCC a Clangu.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/prvocisla.cpp -->

## D · Zavolej funkci a uprav výstup

`sieve(n)` vrátí prvočísla do `n` včetně. `factor(n)` vrátí dvojice prvočíslo a exponent, pro `n = 1` prázdný vektor. `pow_mod(a, e, m)` vrátí zbytek po dělení `a^e` modulem `m`. Ukázka tiskne čtyři prvočísla do 10, dva řádky rozkladu 72 a výsledek mocniny na posledním řádku.

Ukázkový program vytiskne

```text
2
3
5
7
2 3
3 2
8
```

## Podrobnosti a reference

**Čísla · C++ modul**

## Kdy tuto kartu otevřít

Mnoho dotazů na malá čísla → síto. Jedno střední číslo rozložit → zkus dělení do odmocniny. Obrovská exponentace modulo M → opakované čtvercování.

## Postup krok za krokem

1. Síto: označ 0,1 za neprvočísla. Pro každé dosud prvočíslo p škrtni násobky od p².
2. Faktorizace: opakovaně děl prvočíslem/dělitelem p a zapiš exponent. Jakmile p>n/p, zbytek n>1 je prvočíslo.
3. Mocnina: r=1 mod M; dokud e>0, pro liché e násob r základem, základ umocni na druhou modulo M, e půl.
4. GCD řeš Euklidem/std::gcd. LCM jako a/gcd(a,b)*b s kontrolou násobení.
5. Eulerovo φ(n): začni n, pro každý RŮZNÝ prvočinitel p proveď result=result/p*(p−1).

## Malý příklad

72=2³·3²; φ(72)=72/2·1/3·2=24. Při síti do 10 jsou prvočísla {2,3,5,7}. 18^89 mod 11=8 podle příkladu ze cvičení.

## Co přesně upravit pro nové zadání

`sieve(n)`, `factor(n)`, `pow_mod(a,e,m)`. Modul používá __uint128_t pro mezisoučin, dostupný v GCC/Clang, nikoli standardní C++17 všude. Pro množství rozkladů přidej síto nejmenšího prvočinitele. Pro interval [L,R] s velkým L lze segmentovaně škrtat pomocí prvočísel do √R.

## Čas a paměť

Síto O(N log log N), paměť O(N); dělení O(√n); mocnina O(log e) modulárních násobení. Velká 64bit semiprime trial division prakticky nezvládne.

## Kdy se tento postup pokazí

1 není prvočíslo. Výraz `(a*b)%m` může přetéct před modulo. Záporné zbytky normalizuj podle definice. Odhad π(n)≈n/ln n není přesný počet a nesmí se použít pro přesný výstup.

## Podklady a návaznosti

[pal07_2015, s. 16–23](../zdroje/prednasky/pal07_2015.pdf#page=16); [cvrndprimes, úlohy 6–14](../zdroje/cviceni/cvrndprimes.pdf#page=1).

[Otevřít C++ modul](../sablony/cisla.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
