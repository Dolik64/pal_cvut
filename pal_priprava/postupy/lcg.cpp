#include <cstdint>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

using u64 = std::uint64_t;
// GCC a Clang uchovají celý mezisoučin v __uint128_t. Modul m je kladný.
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

// Zkoušení dělitelů do odmocniny může být pomalé pro velké součiny prvočísel.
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
// Vstup p musí být prvočíslo a 0 < a < p.
inline u64 prime_order(u64 a, u64 p) {
    if (p < 2 || a == 0 || a >= p)
        throw std::invalid_argument("a,p");
    u64 d = p - 1;
    for (auto [q, k] : factor(p - 1))
        while (d % q == 0 && pow_mod(a, d / q, p) == 1)
            d /= q;
    return d;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    std::cout << full_period_lcg(7, 5, 18) << '\n';
    std::cout << prime_order(5, 13) << '\n';
}
