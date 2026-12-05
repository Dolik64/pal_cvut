#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Po úplné shodě zachováme nejdelší možný překryv.
inline std::vector<int> kmp(const std::string &text, const std::string &p) {
    if (p.empty()) {
        std::vector<int> r(text.size() + 1);
        std::iota(r.begin(), r.end(), 0);
        return r;
    }
    std::vector<int> pi(p.size()), r;
    for (int i = 1, j = 0; i < (int)p.size(); ++i) {
        while (j && p[i] != p[j])
            j = pi[j - 1];
        if (p[i] == p[j])
            ++j;
        pi[i] = j;
    }
    for (int i = 0, j = 0; i < (int)text.size(); ++i) {
        while (j && text[i] != p[j])
            j = pi[j - 1];
        if (text[i] == p[j])
            ++j;
        if (j == (int)p.size()) {
            r.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return r;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const std::string text = "aaaaa", pattern = "aaa";
    for (int start : kmp(text, pattern))
        std::cout << start << '\n';
}
