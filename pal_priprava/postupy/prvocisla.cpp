#include <cstdint>
#include <iostream>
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

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    for (int p : sieve(10))
        std::cout << p << '\n';
    for (auto [prime, exponent] : factor(72))
        std::cout << prime << ' ' << exponent << '\n';
    std::cout << pow_mod(18, 89, 11) << '\n';
}
