// REFERENCNI RESENI PRO MALE VSTUPY. Nejde o rychle reseni plnych limitu.
// Respektuje i Replace pred Clip a vnorene Clip operace.
// Pri prilis velkem vstupu skonci s kodem 2, NIKOLIV s vymyslenym vysledkem.
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int rows, columns, declared, schemes, clip_factor, replace_factor;
    if (!(cin >> rows >> columns >> declared >> schemes >> clip_factor >> replace_factor))
        return 0;
    vector<string> matrix(rows), patterns(schemes);
    string target;
    for (auto &row : matrix)
        cin >> row;
    cin >> target;
    for (auto &p : patterns)
        cin >> p;
    string source, path;
    bool too_large = false;
    function<void(int, int)> generate = [&](int row, int column) {
        if (too_large)
            return;
        path.push_back(matrix[row][column]);
        if (row + 1 == rows) {
            source += path;
            if (source.size() > 80)
                too_large = true;
        } else
            for (int next = max(0, column - 1); next <= min(columns - 1, column + 1); ++next)
                generate(row + 1, next);
        path.pop_back();
    };
    for (int column = 0; column < columns; ++column)
        generate(0, column);
    int n = static_cast<int>(source.size()), length = static_cast<int>(target.size());
    long long total_pattern_length = 0;
    for (const auto &p : patterns)
        total_pattern_length += p.size();
    if (too_large || 1LL * n * n * n * n * total_pattern_length > 200000000) {
        cerr << "Toto je presny referencni algoritmus jen pro male vstupy; potrebujes rychlejsi "
                "reseni.\n";
        return 2;
    }
    if (declared != length)
        cerr << "LD neodpovida retezci; pouzivam skutecnou delku, jako v prikladu 2.\n";
    const long long INF = numeric_limits<long long>::max() / 8;
    vector<vector<long long>> erase(n + 1, vector<long long>(n + 1, INF));
    for (int i = 0; i <= n; ++i)
        erase[i][i] = 0;
    // erase[l][r]: cena uplneho odstraneni intervalu [l,r), ma-li vnejsi sousedy.
    for (int size = 1; size <= n; ++size)
        for (int left = 0; left + size <= n; ++left) {
            int right = left + size;
            long long best = INF;
            for (int split = left + 1; split < right; ++split)
                best = min(best, erase[left][split] + erase[split][right]);
            for (const auto &pattern : patterns) {
                int k = static_cast<int>(pattern.size());
                if (k > size)
                    continue;
                long long fee = clip_factor * ((pattern.front() - 'a' + 1) +
                                               (k > 1 ? pattern.back() - 'a' + 1 : 0));
                vector<long long> dp(n, INF);
                dp[left] = replace_factor * abs(source[left] - pattern[0]);
                for (int index = 1; index < k; ++index) {
                    vector<long long> next(n, INF);
                    for (int position = left + index; position < right; ++position)
                        for (int previous = left; previous < position; ++previous)
                            next[position] =
                                min(next[position],
                                    dp[previous] + erase[previous + 1][position] +
                                        replace_factor * abs(source[position] - pattern[index]));
                    dp.swap(next);
                }
                best = min(best, dp[right - 1] + fee);
            }
            erase[left][right] = best;
        }
    tuple<long long, int, int> optimum{INF, 0, 0};
    // Zachovane znaky finalniho retezce, mezery mezi nimi uplne smazeme.
    for (int start = 0; start < n; ++start) {
        vector<long long> dp(n, INF);
        dp[start] = replace_factor * abs(source[start] - target[0]);
        for (int index = 1; index < length; ++index) {
            vector<long long> next(n, INF);
            for (int position = start + index; position < n; ++position)
                for (int previous = start; previous < position; ++previous)
                    next[position] = min(
                        next[position], dp[previous] + erase[previous + 1][position] +
                                            replace_factor * abs(source[position] - target[index]));
            dp.swap(next);
        }
        for (int end = start + length - 1; end < n; ++end) {
            if (end - start + 1 == n)
                continue; // Operace na celem standardnim retezu jsou zakazane.
            optimum = min(optimum, make_tuple(dp[end], end - start + 1, start + 1));
        }
    }
    auto [cost, size, start] = optimum;
    if (cost >= INF) {
        cerr << "Nelze vyrobit cil z pripustneho kusu retezu.\n";
        return 1;
    }
    cout << start << ' ' << size << ' ' << cost << '\n';
}
