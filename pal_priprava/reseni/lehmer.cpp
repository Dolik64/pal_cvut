// D-hladka cisla M-1 -> prvociselnost M -> nejmensi primitivni koren.
// GCC/Clang: __uint128_t zajistuje presne modularni nasobeni.
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>
using namespace std;
using u64 = uint64_t;
u64 power(u64 a, u64 exponent, u64 modulus) {
    u64 result = 1;
    while (exponent) {
        if (exponent & 1)
            result = static_cast<u64>((__uint128_t)result * a % modulus);
        a = static_cast<u64>((__uint128_t)a * a % modulus);
        exponent >>= 1;
    }
    return result;
}
bool prime(u64 n) {
    if (n < 2)
        return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0)
            return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) {
        d >>= 1;
        ++s;
    }
    // Deterministicka sada bazi pro 64bitove cele hodnoty.
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0)
            continue;
        u64 x = power(a % n, d, n);
        if (x == 1 || x == n - 1)
            continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = static_cast<u64>((__uint128_t)x * x % n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite)
            return false;
    }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    u64 maximum;
    int d;
    if (!(cin >> maximum >> d))
        return 0;
    vector<int> primes;
    for (int p = 2; p <= d; ++p) {
        bool ok = true;
        for (int q = 2; q * q <= p; ++q)
            if (p % q == 0)
                ok = false;
        if (ok)
            primes.push_back(p);
    }
    u64 count = 0, largest_root = 0;
    function<void(int, u64, unsigned)> generate = [&](int index, u64 value, unsigned factors) {
        if (index == static_cast<int>(primes.size())) {
            u64 modulus = value + 1;
            if (!prime(modulus))
                return;
            u64 root = 2;
            for (;; ++root) {
                bool ok = true;
                for (int i = 0; i < static_cast<int>(primes.size()) && ok; ++i) {
                    if (factors >> i & 1)
                        ok = power(root, value / primes[i], modulus) != 1;
                }
                if (ok)
                    break;
            }
            ++count;
            largest_root = max(largest_root, root);
            return;
        }
        generate(index + 1, value, factors);
        while (value <= (maximum - 1) / primes[index]) {
            value *= primes[index];
            generate(index + 1, value, factors | (1U << index));
        }
    };
    // M=2 je vylouceno prazdnou mnozinou faktoru M-1. Ostatni prvocisla M jsou licha.
    for (u64 value = 2; value <= maximum - 1;) {
        generate(1, value, 1);
        if (value > (maximum - 1) / 2)
            break;
        value *= 2;
    }
    cout << count << ' ' << largest_root << '\n';
}
