# Určení LCG z posloupnosti vygenerovaných čísel

## Co počítáš

Máš několik výstupů za sebou a hledáš parametry `A C M` z předpisu `další = (A·aktuální + C) mod M`. Zápis `mod M` znamená, že výsledek převedeš na zbytek od `0` do `M-1`. LCG má **plnou periodu**, pokud před návratem na začátek vystřídá všech `M` hodnot. Zadání omezuje `M` na druhou mocninu součinu různých prvočísel od 5 do `Pmax`.

## Vstup a výstup

Na prvním řádku jsou `Pmax Mmax N`. Druhý řádek má `N` po sobě jdoucích výstupů generátoru. Platí `Pmax ≤ 503`, `25 ≤ Mmax ≤ 2·10¹⁸` a `10 ≤ N ≤ 30`. Vypiš přesně `A C M` oddělené mezerou. Zadání zaručuje jedinou trojici.

## Zkus si to ručně

V první ukázce zkus `M = 25`. První čísla jsou `10, 14, 8`, tedy rozdíly `4, -6`. Druhý rozdíl zapsaný jako zbytek je `19`. Hledáš `A`, aby `4·A` mělo zbytek `19`. Číslo `19` je zároveň **inverze** čtyřky, protože `4·19 mod 25 = 1`. Vynásob proto `19·19 mod 25` a dostaneš `A = 11`. Z první dvojice pak `C = (14 - 11·10) mod 25 = 4`. Další krok dává `(11·14 + 4) mod 25 = 8`.

## Kde to najdeš v programu

1. `main` spočítá rozdíly sousedních hodnot `d[i]`. Odečtením dvou kroků generátoru vypadne posun `C`, takže `d[i+1] = A·d[i] mod M` ve smyslu stejných zbytků.
2. `vyberPrvocisla` získá společný násobek správného `M` jako největšího společného dělitele výrazů `d[i-1]·d[i+1] - d[i]²`. Každý `p²` ze správného modulu ho musí dělit. Když jsou všechny výrazy nula, tato podmínka nic nevyloučí. Navíc pro faktor `p` platí `A = 1 mod p`, tedy `p` dělí `d[1] - d[0]`. Protože `d[0] = C mod p` a `C` musí být s `M` nesoudělné, `p` nesmí dělit `d[0]`.
3. `hledej` vybírá podmnožiny zbývajících prvočísel. Vyzkouší jen modul `součin²` větší než největší prvek posloupnosti a nejvýše `Mmax`.
4. `vyzkousejModul` používá `inverze` k určení `A` z prvních dvou rozdílů, spočítá `C` z první dvojice hodnot a přehraje celou posloupnost. V původní úloze už výběr faktorů zaručuje nesoudělnost `C` a `M`, jakmile ověříme dělitelnost `A-1` součinem prvočísel. Platný výsledek ukončí celé hledání.

## Jak program přizpůsobit

- Pokud je `M` dané, použij vzorce v `vyzkousejModul` přímo. Pro vstup bez záruky plné periody před voláním `inverze` ověř `gcd(d[0], M) == 1`. Jinak použij obecné řešení lineární kongruence, která může mít více řešení.
- Při jiné formě modulu uprav `hledej` i filtr `p²`. Pokud smí být `M` dělitelné 4, plná perioda navíc vyžaduje, aby 4 dělila `A-1`.
- Pro velká čísla zachovej převod na `__int128_t` před násobením. Násobení dvou hodnot do `2·10¹⁸` se do `long long` nevejde ani při následném `% M`. `zbytek` převádí i záporné rozdíly do správného intervalu.

## Čas, paměť a hraniční zkoušky

Po sítu a filtru navštíví algoritmus jen součiny podmnožin faktorů, které se vejdou pod odmocninu z `Mmax`. Je-li takových součinů `K`, zkoušky stojí nejvýše `O(K·(P + N + log Mmax))`, kde `P` je počet zbývajících prvočísel. Člen `P` pokrývá pokusy přidat další faktor. Když filtr nic nevyřadí, počet podmnožin může rychle růst. Paměť včetně síta je `O(Pmax + N)`, hloubka hledání je počet různých faktorů, které se vejdou do součinu.

Zkus záporný rozdíl, modul jen o jedna větší než nejvyšší prvek, konstantní rozdíly při `A = 1` a velký modul nad `10¹⁸`.

## Co se upravilo proti skriptům

Str. 72 popisuje hledání invertovatelného rozdílu jako odhad. U platného generátoru vyhoví každý sousední rozdíl, protože je po dělení každým prvočinitelem modulu shodný s `C`. V C++ kontrolujeme ostrou podmínku `M > max(x)` přímo. GCD z rozdílů přidává filtr prvků před hledáním a nahrazuje procházení většiny nevhodných podmnožin.

[C++17](../cpp/14_urceni_lcg.cpp) · [První ukázkový vstup](../tests/14_urceni_lcg/sample1.in) · [Skripta, str. 70–75](../../zdroje/pal_skripta.pdf#page=70) · [LCG a perioda](../../algoritmy/lcg.md) · [Prvočísla](../../algoritmy/prvocisla.md)
