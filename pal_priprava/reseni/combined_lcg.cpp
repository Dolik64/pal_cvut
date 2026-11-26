// Vyber R modulu. Kompatibilita: gcd((p-1)/2,(q-1)/2)==1.
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int low, high, r;
    if (!(cin >> low >> high >> r))
        return 0;
    vector<int> smallest(high + 1);
    for (int p = 2; p <= high; ++p)
        if (!smallest[p]) {
            smallest[p] = p;
            if (1LL * p * p <= high)
                for (int x = p * p; x <= high; x += p)
                    if (!smallest[x])
                        smallest[x] = p;
        }
    vector<int> values;
    for (int p = low; p <= high; ++p)
        if (smallest[p] == p) {
            int x = p - 1;
            bool square = false;
            while (x > 1) {
                int q = smallest[x], power = 0;
                while (x % q == 0) {
                    x /= q;
                    ++power;
                }
                if (q != 2 && power >= 2)
                    square = true;
            }
            if (square)
                values.push_back((p - 1) / 2);
        }
    int n = static_cast<int>(values.size()), words = (n + 63) / 64;
    vector<vector<uint64_t>> compatible(n, vector<uint64_t>(words));
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v)
            if (gcd(values[u], values[v]) == 1)
                compatible[u][v / 64] |= uint64_t(1)
                                         << (v % 64); // Jen rostouci indexy, bez permutaci.
    function<long long(const vector<uint64_t> &, int)> count =
        [&](const vector<uint64_t> &candidates, int need) -> long long {
        int available = 0;
        for (auto bits : candidates)
            available += __builtin_popcountll(bits);
        if (available < need)
            return 0;
        if (need == 1)
            return available;
        long long answer = 0;
        for (int w = 0; w < words; ++w) {
            uint64_t bits = candidates[w];
            while (bits) {
                int v = 64 * w + __builtin_ctzll(bits);
                bits &= bits - 1;
                if (available-- < need)
                    break;
                vector<uint64_t> next(words);
                for (int j = w; j < words; ++j)
                    next[j] = candidates[j] & compatible[v][j];
                answer += count(next, need - 1);
            }
        }
        return answer;
    };
    vector<uint64_t> all(words, ~uint64_t(0));
    if (words && n % 64)
        all.back() = (uint64_t(1) << (n % 64)) - 1;
    cout << count(all, r) << '\n';
}
