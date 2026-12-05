#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

// Funkce visit dostává rostoucí seznam indexů. Pro k=0 ho dostane jednou prázdný.
template <class Visit>
void for_subsets(int n, int k, Visit visit) {
    if (n < 0 || k < 0 || k > n)
        throw std::invalid_argument("požadujeme 0 <= k <= n");

    std::vector<int> picked(k);
    std::iota(picked.begin(), picked.end(), 0);
    while (true) {
        visit(picked);
        int i = k - 1;
        while (i >= 0 && picked[i] == n - k + i)
            --i;
        if (i < 0)
            return;
        ++picked[i];
        for (int j = i + 1; j < k; ++j)
            picked[j] = picked[j - 1] + 1;
    }
}

// Vypíše různé permutace hodnot. Stejné hodnoty můžeš zastoupit různými indexy.
template <class Visit>
void for_permutations(std::vector<int> values, Visit visit) {
    std::sort(values.begin(), values.end());
    do {
        visit(values);
    } while (std::next_permutation(values.begin(), values.end()));
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    auto print = [](const std::vector<int> &items) {
        for (std::size_t i = 0; i < items.size(); ++i)
            std::cout << (i ? " " : "") << items[i];
        std::cout << '\n';
    };
    for_subsets(3, 2, print);
    for_permutations({1, 1, 2}, print);
    return 0;
}
