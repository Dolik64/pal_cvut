#include <bitset>
#include <cstdint>
#include <iostream>

// Převody mezi pořadím od nuly a maskou v Grayově kódu.
inline std::uint64_t gray(std::uint64_t rank) { return rank ^ (rank >> 1); }
inline std::uint64_t gray_rank(std::uint64_t g) {
    std::uint64_t r = 0;
    for (; g; g >>= 1)
        r ^= g;
    return r;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const int n = 3;
    const int weight[n] = {5, 10, 20};
    std::uint64_t old = 0;
    int sum = 0;
    for (std::uint64_t rank = 0; rank < (std::uint64_t{1} << n); ++rank) {
        auto mask = gray(rank);
        auto diff = old ^ mask;
        if (diff != 0) {
            // Počet nul zprava je index jediného změněného bitu.
            int bit = __builtin_ctzll(diff);
            sum += (mask & diff) ? weight[bit] : -weight[bit];
        }
        std::cout << std::bitset<n>(mask) << ' ' << sum << ' ' << gray_rank(mask) << '\n';
        old = mask;
    }
}
