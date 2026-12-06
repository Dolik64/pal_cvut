#pragma once
#include <bits/stdc++.h>

namespace pal {
using u64 = std::uint64_t;

// Když potřebuješ (a*b) % m a součin může přetéct uint64_t, volej pal::mul_mod(a,b,m).
// m musí být kladné. GNU/Clang __uint128_t udrží celý součin až do výpočtu zbytku.
inline u64 mul_mod(u64 a, u64 b, u64 m) {
    if (!m)
        throw std::invalid_argument("m=0");
    return (__uint128_t)a * b % m;
}

// Mocnina modulo, například pal::pow_mod(2, 10, 7) == 2. Vyžaduje m > 0.
// Pro velké exponenty používá postupné čtvercování. Počet kroků roste s počtem bitů exponentu.
inline u64 pow_mod(u64 a, u64 e, u64 m) {
    if (!m)
        throw std::invalid_argument("m=0");
    u64 r = 1 % m;
    // Každý bit e říká, zda do výsledku připojit právě aktuální mocninu a.
    for (a %= m; e; e >>= 1, a = mul_mod(a, a, m))
        if (e & 1)
            r = mul_mod(r, a, m);
    return r;
}

// Použij, pokud chceš všechna prvočísla do rozumné meze n a vejde se pole n+1 položek.
// pal::sieve(10) vrátí {2,3,5,7}. Mez n je včetně, 0 a 1 prvočísla nejsou.
inline std::vector<int> sieve(int n) {
    if (n < 0)
        throw std::invalid_argument("n<0");
    std::vector<char> prime(n + 1, true);
    prime[0] = false;
    if (n)
        prime[1] = false;
    for (int p = 2; p <= n / p; ++p)
        if (prime[p])
            // Menší násobky už vyškrtla menší prvočísla, začni tedy od p*p.
            for (long long j = 1LL * p * p; j <= n; j += p)
                prime[j] = false;
    std::vector<int> r;
    for (int i = 2; i <= n; ++i)
        if (prime[i])
            r.push_back(i);
    return r;
}

// Rozlož kladné n na prvočinitele. pal::factor(12) vrátí {{2,2},{3,1}}, tedy 2² * 3.
// Dvojice je (prvočinitel, exponent). Pro 1 je seznam prázdný, pro 0 funkce hlásí chybu.
// Zkouší dělitele až do odmocniny z aktuálního zbytku. Pro velké 64bitové vstupy může být pomalá.
inline std::vector<std::pair<u64, int>> factor(u64 n) {
    if (!n)
        throw std::invalid_argument("factor(0)");
    std::vector<std::pair<u64, int>> r;
    for (u64 p = 2; p <= n / p; p += (p == 2 ? 1 : 2))
        if (n % p == 0) {
            int k = 0;
            do {
                n /= p;
                ++k;
            } while (n % p == 0);
            r.push_back({p, k});
        }
    // Po vyčerpání malých dělitelů je každý zbývající zbytek větší než 1 prvočíslem.
    if (n > 1)
        r.push_back({n, 1});
    return r;
}

// Pro generátor x -> (a*x + c) % m testuj, zda má periodu přesně m.
// pal::full_period_lcg(5,1,8) vrátí true. Pro Lehmerův generátor sleduj prime_order.
// Podle Hullovy–Dobellovy věty musí být c nesoudělné s m, a-1 dělitelné všemi
// prvočiniteli m a také čtyřmi, pokud je m dělitelné čtyřmi. Čas závisí na factor(m).
inline bool full_period_lcg(u64 a, u64 c, u64 m) {
    if (!m)
        throw std::invalid_argument("m=0");
    if (m == 1)
        return true;
    if (std::gcd(c, m) != 1)
        return false;
    for (auto [p, k] : factor(m))
        if (a % p != 1)
            return false;
    return m % 4 != 0 || a % 4 == 1;
}

// Najdi nejmenší kladné d takové, že a^d % p == 1. Volej pal::prime_order(a,p).
// p musí být ověřené prvočíslo a 0 < a < p. Funkce předpokládá prvočíselnost p.
// Např. řád 2 modulo 7 je 3. Výsledek p-1 znamená, že a je primitivní kořen modulo p.
inline u64 prime_order(u64 a, u64 p) {
    if (p < 2 || a == 0 || a >= p)
        throw std::invalid_argument("a,p");
    // Řád dělí p-1. Prvočinitel můžeme z kandidáta odstranit, pokud mocnina stále dává 1.
    u64 d = p - 1;
    for (auto [q, k] : factor(p - 1))
        while (d % q == 0 && pow_mod(a, d / q, p) == 1)
            d /= q;
    return d;
}

// Floyd: zjisti, po kolika krocích začne cyklus v posloupnosti seed, f(seed), f(f(seed)), ...
// Např. auto [zacatek, delka] = pal::cycle(0, [](pal::u64 x) { return (x+1)%3; });
// Vyjde začátek 0 a délka 3. f musí být deterministická a posloupnost musí vstoupit do cyklu.
// Potřebuje O(zacatek + delka) volání f a konstantní paměť. Bez cyklu nemusí skončit.
template <class F> std::pair<u64, u64> cycle(u64 seed, F f) {
    // Jeden ukazatel jde jednou, druhý dvakrát rychleji. Sejdou se uvnitř cyklu.
    u64 x = f(seed), y = f(f(seed));
    while (x != y) {
        x = f(x);
        y = f(f(y));
    }
    // Od startu a od místa srážky stejnou rychlostí dojdeme na začátek cyklu.
    u64 mu = 0;
    x = seed;
    while (x != y) {
        x = f(x);
        y = f(y);
        ++mu;
    }
    // Z prvního cyklického stavu obejdi přesně jedno celé kolo.
    u64 len = 1;
    y = f(x);
    while (y != x) {
        y = f(y);
        ++len;
    }
    return {mu, len};
}

} // namespace pal
