#include <algorithm>
#include <climits>
#include <iostream>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Znaky jsou indexy 0..sigma-1, razene podle pozadovane abecedy. -1 = chybejici prechod.
struct DFA {
    int start = 0;
    vector<vector<int>> go;
    vector<char> final;
};
// Nejkratsi prijimane slovo; mezi stejne dlouhymi lexikograficky prvni.
// nullopt = prazdny jazyk; prazdny vector = epsilon.
optional<vector<int>> shortest_word(const DFA &a) {
    int n = a.go.size();
    vector<int> par(n, -2), letter(n);
    queue<int> q;
    q.push(a.start);
    par.at(a.start) = -1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (a.final[u]) {
            vector<int> w;
            while (par[u] != -1) {
                w.push_back(letter[u]);
                u = par[u];
            }
            reverse(w.begin(), w.end());
            return w;
        }
        for (int c = 0; c < (int)a.go[u].size(); ++c) {
            int v = a.go[u][c];
            if (v != -1 && par[v] == -2) {
                par[v] = u;
                letter[v] = c;
                q.push(v);
            }
        }
    }
    return nullopt;
}
DFA complete(DFA a) {
    int n = a.go.size(), sigma = a.go.at(0).size();
    bool missing = false;
    for (auto &row : a.go)
        for (int &v : row)
            if (v == -1) {
                v = n;
                missing = true;
            }
    if (missing) {
        a.go.push_back(vector<int>(sigma, n));
        a.final.push_back(false);
    }
    return a;
}
// mode: '&' prunik, '|' sjednoceni, '-' A bez B; doplni chybejici prechody pastmi.
DFA product(DFA a, DFA b, char mode = '&') {
    a = complete(a);
    b = complete(b);
    int n = a.go.size(), m = b.go.size(), k = a.go[0].size();
    if ((int)b.go[0].size() != k || 1LL * n * m > INT_MAX)
        throw invalid_argument("abeceda/velikost produktu");
    if (mode != '&' && mode != '|' && mode != '-')
        throw invalid_argument("mode");
    DFA r;
    r.start = a.start * m + b.start;
    r.go.assign(n * m, vector<int>(k));
    r.final.resize(n * m);
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < m; ++v) {
            int z = u * m + v;
            r.final[z] = mode == '&'   ? (a.final[u] && b.final[v])
                         : mode == '|' ? (a.final[u] || b.final[v])
                                       : (a.final[u] && !b.final[v]);
            for (int c = 0; c < k; ++c)
                r.go[z][c] = a.go[u][c] * m + b.go[v][c];
        }
    return r;
}
int main() {
    // Ukázkové načtení nahraď formátem zadání. Sloupce jsou a, b.
    DFA a{0, {{1, 0}, {0, 1}}, {1, 0}};  // Sudý počet a.
    DFA b{0, {{0, 1}, {1, 1}}, {0, 1}};  // Obsahuje b.
    const string abeceda = "ab";
    auto slovo = shortest_word(product(a, b, '&'));
    if (!slovo) {
        cout << "NEEXISTUJE\n";
    } else {
        for (int c : *slovo) cout << abeceda[c];
        cout << '\n';
    }
}
