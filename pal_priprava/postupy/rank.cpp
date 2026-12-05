#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

// Lexikografické pořadí od nuly pro různé hodnoty 0..n-1. Platí pro n <= 20.
inline std::vector<unsigned long long> factorials(int n) {
    if (n < 0 || n > 20)
        throw std::invalid_argument("n mimo 0..20");
    std::vector<unsigned long long> f(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i;
    return f;
}
inline unsigned long long perm_rank(const std::vector<int> &p) {
    int n = p.size();
    auto f = factorials(n);
    std::vector<char> used(n);
    unsigned long long r = 0;
    for (int i = 0; i < n; ++i) {
        int x = p[i];
        if (x < 0 || x >= n || used[x])
            throw std::invalid_argument("neni permutace");
        int less = 0;
        for (int v = 0; v < x; ++v)
            less += !used[v];
        r += less * f[n - 1 - i];
        used[x] = 1;
    }
    return r;
}
inline std::vector<int> perm_unrank(int n, unsigned long long r) {
    auto f = factorials(n);
    if (r >= f[n])
        throw std::invalid_argument("rank");
    std::vector<int> rem(n), p;
    std::iota(rem.begin(), rem.end(), 0);
    for (int i = n; i > 0; --i) {
        int k = r / f[i - 1];
        r %= f[i - 1];
        p.push_back(rem[k]);
        rem.erase(rem.begin() + k);
    }
    return p;
}
// Binomické koeficienty pro n <= 60 se vejdou do unsigned long long.
inline unsigned long long choose(int n, int k) {
    if (n < 0 || n > 60)
        throw std::invalid_argument("n mimo 0..60");
    if (k < 0 || k > n)
        return 0;
    k = std::min(k, n - k);
    unsigned long long r = 1;
    for (int i = 1; i <= k; ++i)
        r = r * (n - k + i) / i;
    return r;
}
// Vybrané indexy 0..n-1 vzestupně, lexikografické pořadí seznamu.
inline unsigned long long subset_rank(int n, const std::vector<int> &s) {
    choose(n, 0);
    unsigned long long r = 0;
    int prev = -1, k = s.size();
    for (int i = 0; i < k; ++i) {
        if (s[i] <= prev || s[i] >= n)
            throw std::invalid_argument("podmnozina");
        for (int v = prev + 1; v < s[i]; ++v)
            r += choose(n - v - 1, k - i - 1);
        prev = s[i];
    }
    return r;
}
inline std::vector<int> subset_unrank(int n, int k, unsigned long long r) {
    if (k < 0 || k > n || r >= choose(n, k))
        throw std::invalid_argument("rank/k");
    std::vector<int> s;
    int v = 0;
    for (int i = 0; i < k; ++i) {
        while (true) {
            auto block = choose(n - v - 1, k - i - 1);
            if (r < block)
                break;
            r -= block;
            ++v;
        }
        s.push_back(v++);
    }
    return s;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const std::vector<int> permutation = {1, 0, 2}, subset = {1, 3};
    auto p = perm_rank(permutation);
    auto s = subset_rank(4, subset);
    std::cout << p << ' ' << s << '\n';

    auto restored_permutation = perm_unrank(3, p);
    std::cout << restored_permutation[0] << ' ' << restored_permutation[1]
              << ' ' << restored_permutation[2] << '\n';
    auto restored_subset = subset_unrank(4, 2, s);
    std::cout << restored_subset[0] << ' ' << restored_subset[1] << '\n';
}
