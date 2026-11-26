// Incomplete Automaton: zkus kazdy start, pozitivni slova urci vsechny finalni stavy.
// Dlouhe behy znaku 'a' preskakujeme binarnim zdvihanim prechodu.
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int states, alphabet, finals, positives, negatives, length;
    if (!(cin >> states >> alphabet >> finals >> positives >> negatives >> length))
        return 0;
    vector<vector<int>> go(states, vector<int>(alphabet));
    for (int i = 0, q; i < states; ++i) {
        cin >> q;
        for (int c = 0; c < alphabet; ++c)
            cin >> go[q][c];
    }
    int levels = 1;
    while ((1LL << levels) <= length)
        ++levels;
    vector<vector<int>> jump(levels, vector<int>(states));
    for (int q = 0; q < states; ++q)
        jump[0][q] = go[q][0];
    for (int b = 1; b < levels; ++b)
        for (int q = 0; q < states; ++q)
            jump[b][q] = jump[b - 1][jump[b - 1][q]];
    vector<vector<char>> accepting(states, vector<char>(states));
    vector<int> count_final(states);
    vector<char> alive(states, true);
    for (int example = 0; example < positives + negatives; ++example) {
        string word;
        cin >> word;
        // Instrukce (pismeno, pocet). Komprimujeme pouze behy 'a'.
        vector<pair<int, int>> operations;
        for (int i = 0; i < static_cast<int>(word.size());) {
            if (word[i] != 'a') {
                operations.push_back({word[i] - 'a', 1});
                ++i;
            } else {
                int start = i;
                while (i < static_cast<int>(word.size()) && word[i] == 'a')
                    ++i;
                operations.push_back({0, i - start});
            }
        }
        for (int start = 0; start < states; ++start)
            if (alive[start]) {
                int q = start;
                for (auto [c, repetitions] : operations) {
                    if (c != 0)
                        q = go[q][c];
                    else
                        for (int b = 0; repetitions; ++b, repetitions >>= 1)
                            if (repetitions & 1)
                                q = jump[b][q];
                }
                if (example < positives) {
                    if (!accepting[start][q]) {
                        accepting[start][q] = true;
                        ++count_final[start];
                    }
                    if (count_final[start] > finals)
                        alive[start] = false;
                } else if (accepting[start][q])
                    alive[start] = false;
            }
    }
    for (int start = 0; start < states; ++start)
        if (alive[start] && count_final[start] == finals) {
            cout << start;
            for (int q = 0; q < states; ++q)
                if (accepting[start][q])
                    cout << ' ' << q;
            cout << '\n';
        }
}
