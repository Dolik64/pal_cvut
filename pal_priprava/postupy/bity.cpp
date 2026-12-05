#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<std::size_t> shift_and(const std::string &text, const std::string &pattern) {
    if (pattern.empty() || pattern.size() > 64)
        throw std::invalid_argument("délka vzoru musí být 1 až 64");

    // Maska znaku označuje všechny jeho pozice ve vzoru.
    std::array<std::uint64_t, 256> mask{};
    for (std::size_t i = 0; i < pattern.size(); ++i)
        mask[static_cast<unsigned char>(pattern[i])] |= std::uint64_t{1} << i;

    std::uint64_t state = 0;
    const auto full_match = std::uint64_t{1} << (pattern.size() - 1);
    std::vector<std::size_t> starts;
    for (std::size_t i = 0; i < text.size(); ++i) {
        // Posun prodlouží rozpracované shody, bit 0 zkusí nový začátek.
        state = ((state << 1) | 1) & mask[static_cast<unsigned char>(text[i])];
        if (state & full_match)
            starts.push_back(i + 1 - pattern.size());
    }
    return starts;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    for (auto start : shift_and("ababa", "aba"))
        std::cout << start << '\n';
    return 0;
}
