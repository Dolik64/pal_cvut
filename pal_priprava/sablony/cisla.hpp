#pragma once
#include <bits/stdc++.h>
namespace pal {
using u64 = std::uint64_t;
// GNU/Clang __uint128_t: mezisoucin se neoreze pred modulo. m>0.
inline u64 mul_mod(u64 a, u64 b, u64 m) {
    if (!m)
        throw std::invalid_argument("m=0");
    return (__uint128_t)a * b % m;
}
inline u64 pow_mod(u64 a, u64 e, u64 m) {
    if (!m)
        throw std::invalid_argument("m=0");
    u64 r = 1 % m;
    for (a %= m; e; e >>= 1, a = mul_mod(a, a, m))
        if (e & 1)
            r = mul_mod(r, a, m);
    return r;
}
inline std::vector<int> sieve(int n) {
    if (n < 0)
        throw std::invalid_argument("n<0");
    std::vector<char> prime(n + 1, true);
    prime[0] = false;
    if (n)
        prime[1] = false;
    for (int p = 2; p <= n / p; ++p)
        if (prime[p])
            for (long long j = 1LL * p * p; j <= n; j += p)
                prime[j] = false;
    std::vector<int> r;
    for (int i = 2; i <= n; ++i)
        if (prime[i])
            r.push_back(i);
    return r;
}
// Deterministicke deleni: O(sqrt(n)); nehodí se na velke 64bit semiprime.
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
    if (n > 1)
        r.push_back({n, 1});
    return r;
}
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
// p MUSI byt prvocislo, 0<a<p. Prvociselnost nekontroluje.
inline u64 prime_order(u64 a, u64 p) {
    if (p < 2 || a == 0 || a >= p)
        throw std::invalid_argument("a,p");
    u64 d = p - 1;
    for (auto [q, k] : factor(p - 1))
        while (d % q == 0 && pow_mod(a, d / q, p) == 1)
            d /= q;
    return d;
}
// Floyd: f musi byt deterministicke a trajektorie musi vstoupit do cyklu.
// O(mu+lambda) volani, O(1) pamet. Nema casovy limit ani ochranu pro nekonecnou trajektorii.
template <class F> std::pair<u64, u64> cycle(u64 seed, F f) {
    u64 x = f(seed), y = f(f(seed));
    while (x != y) {
        x = f(x);
        y = f(f(y));
    }
    u64 mu = 0;
    x = seed;
    while (x != y) {
        x = f(x);
        y = f(y);
        ++mu;
    }
    u64 len = 1;
    y = f(x);
    while (y != x) {
        y = f(y);
        ++len;
    }
    return {mu, len};
}
} // namespace pal
