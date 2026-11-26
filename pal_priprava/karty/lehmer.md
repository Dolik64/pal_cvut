# Lehmerovy generátory s malými prvočiniteli modulu minus jedna

[Kód](../reseni/lehmer.cpp) · [Zadání](../zadani/lehmer.txt)

Zadání požaduje prvočíselné M, jehož M−1 má neprázdnou množinu prvočinitelů
nejvýše D, a nejmenší primitivní kořen R pro každé takové M.

## Generování kandidátů

M=2 je vyloučeno prázdnou množinou faktorů čísla 1. Ostatní prvočíselné moduly
jsou liché. Proto generujeme všechny možné kladné mocniny 2 a k nim podle
pevného pořadí přidáváme mocniny dalších prvočísel nejvýše D. Každý součin
vznikne jednou. Bitová maska nese množinu jeho různých prvočíselných faktorů.

Před násobením testujeme `value <= (maximum-1)/p`, aby součin nepřetekl ani
nepřekročil povolený modul. Kandidáta M=value+1 otestujeme na prvočíselnost.

## Prvočíselnost a kořeny

Millerův–Rabinův test používá sedm bází určených pro 64bitové hodnoty.
Jejich rozsah uvádí [záznam deterministických bází](https://miller-rabin.appspot.com/).
Násobení modulo M používá `__uint128_t`, rozšíření GCC a Clangu. Samotný
64bitový součin před operací modulo pro limit této úlohy nestačí.

Kořeny zkoušíme vzestupně od 2. R vyhovuje, pokud pro každý různý faktor p
čísla M−1 platí `R^((M−1)/p) mod M != 1`. První takový R je hledané minimum.
Výstup počítá počet vhodných modulů a maximum jejich minimálních kořenů.

## Úpravy a výkon

Pro jiné omezení faktorů změň seznam povolených prvočísel. Pokud bude M moci
být složené, test kořene ze zadání už nelze beze změny použít.

Čas závisí na počtu generovaných hladkých čísel a na počtu zkoušených kořenů.
Jedno modulární mocnění potřebuje `O(log M)` násobení. Nejde o průchod všech
čísel do Mmax, přesto může být nejširší kombinace Mmax a D náročná. Před
adaptací na jiné limity změř počet kandidátů a runtime.
