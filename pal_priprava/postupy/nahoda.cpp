#include <cstdint>
#include <iostream>
#include <utility>

using u64 = std::uint64_t;

// Funkce f musí být deterministická a trajektorie musí vstoupit do cyklu.
// Floydův algoritmus použije O(mu + lambda) volání a konstantní paměť.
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

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    // Trajektorie 0 → 1 → 2 → 3 → 2 má předperiodu i periodu délky 2.
    auto next = [](u64 x) -> u64 { return x < 3 ? x + 1 : 2; };
    auto [prefix, period] = cycle(0, next);
    std::cout << prefix << ' ' << period << '\n';
}
