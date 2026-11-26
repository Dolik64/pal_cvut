// Matching Pairs: dve tabulky suffixu umozni kontrolu dvojice v O(1).
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int alphabet, length, k;
    string text;
    if (!(cin >> alphabet >> length >> k >> text))
        return 0;
    int n = static_cast<int>(text.size()), stride = n + 1;
    vector<int> lcp(stride * stride), mismatch(stride * stride);
    auto at = [stride](int i, int j) { return i * stride + j; };
    for (int i = n - 1; i >= 0; --i)
        for (int j = n - 1; j >= 0; --j) {
            bool equal = text[i] == text[j];
            lcp[at(i, j)] = equal ? 1 + lcp[at(i + 1, j + 1)] : 0;
            mismatch[at(i, j)] = !equal + mismatch[at(i + 1, j + 1)];
        }
    long long answer = 0;
    // Stejne dlouhe useky jsou neusporadana dvojice: levy zacina v i, pravy v j.
    for (int i = 0; i + length <= n; ++i)
        for (int j = i + length; j + length <= n; ++j)
            if (mismatch[at(i, j)] - mismatch[at(i + length, j + length)] == k)
                ++answer;
    // Pro K=0 jde o totozne useky a nic dalsiho nepricitame (viz priklad 2).
    if (k > 0) {
        int shorter = length - k;
        for (int i = 0; i + length <= n; ++i)
            for (int j = 0; j + shorter <= n; ++j) {
                if (!(i + length <= j || j + shorter <= i))
                    continue;
                int prefix = min(shorter, lcp[at(i, j)]);
                // Vymaz K znaku ihned za nejdelsim spolecnym prefixem.
                if (lcp[at(i + prefix + k, j + prefix)] >= shorter - prefix)
                    ++answer;
            }
    }
    cout << answer << '\n';
}
