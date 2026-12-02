# 22 · Síto, faktorizace a modulární aritmetika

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
