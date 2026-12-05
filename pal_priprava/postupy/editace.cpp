#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// U hledání podřetězce je přeskočení libovolného prefixu textu zdarma.
inline std::vector<int> edit_row(const std::string &p, const std::string &text,
                                 bool substring = false, bool replace = true) {
    std::vector<int> prev(text.size() + 1), cur(text.size() + 1);
    if (!substring)
        std::iota(prev.begin(), prev.end(), 0);
    for (int i = 1; i <= (int)p.size(); ++i) {
        cur[0] = i;
        for (int j = 1; j <= (int)text.size(); ++j) {
            cur[j] = std::min(prev[j] + 1, cur[j - 1] + 1);
            if (p[i - 1] == text[j - 1])
                cur[j] = std::min(cur[j], prev[j - 1]);
            else if (replace)
                cur[j] = std::min(cur[j], prev[j - 1] + 1);
        }
        prev.swap(cur);
    }
    return prev;
}
inline std::vector<int> hamming_matches(const std::string &t, const std::string &p, int k) {
    std::vector<int> r;
    for (int i = 0; i + (int)p.size() <= (int)t.size(); ++i) {
        int d = 0;
        for (int j = 0; j < (int)p.size(); ++j)
            d += (t[i + j] != p[j]);
        if (d <= k)
            r.push_back(i);
    }
    return r;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const std::string pattern = "abc", text = "xxabc";
    const int k = 0;
    std::cout << edit_row(pattern, text, false, true).back() << '\n';
    auto costs = edit_row(pattern, text, true, true);
    for (int end = 0; end < static_cast<int>(costs.size()); ++end)
        if (costs[end] <= k)
            std::cout << end << '\n';
    for (int start : hamming_matches("abxaa", "aba", 1))
        std::cout << start << '\n';
}
