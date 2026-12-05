#include <algorithm>
#include <iostream>
#include <optional>
#include <queue>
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

struct LongestResult {
    bool infinite;
    optional<vector<int>> word;
};

LongestResult longest_word(const DFA &a) {
    int n = a.go.size();
    vector<vector<int>> reverseEdges(n);
    for (int u = 0; u < n; ++u)
        for (int v : a.go[u])
            if (v != -1) reverseEdges[v].push_back(u);

    // Označ stavy, ze kterých vede cesta do některého koncového stavu.
    vector<char> toFinal(n);
    queue<int> q;
    for (int u = 0; u < n; ++u)
        if (a.final[u]) {
            toFinal[u] = 1;
            q.push(u);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : reverseEdges[u])
            if (!toFinal[v]) {
                toFinal[v] = 1;
                q.push(v);
            }
    }
    if (!toFinal[a.start]) return {false, nullopt};

    // Ponech jen stavy, které navíc lze navštívit ze startu.
    vector<int> reachable{a.start};
    vector<char> useful(n);
    useful[a.start] = 1;
    for (size_t i = 0; i < reachable.size(); ++i)
        for (int v : a.go[reachable[i]])
            if (v != -1 && toFinal[v] && !useful[v]) {
                useful[v] = 1;
                reachable.push_back(v);
            }

    vector<int> indegree(n);
    for (int u : reachable)
        for (int v : a.go[u])
            if (v != -1 && useful[v]) ++indegree[v];
    vector<int> order;
    for (int u : reachable)
        if (!indegree[u]) order.push_back(u);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : a.go[order[i]])
            if (v != -1 && useful[v] && --indegree[v] == 0)
                order.push_back(v);
    if (order.size() != reachable.size()) return {true, nullopt};

    vector<int> length(n, -1), chosen(n, -1);
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        if (a.final[u]) length[u] = 0;
        for (int c = 0; c < (int)a.go[u].size(); ++c) {
            int v = a.go[u][c];
            if (v != -1 && useful[v] && length[v] + 1 > length[u]) {
                length[u] = length[v] + 1;
                chosen[u] = c;
            }
        }
    }

    vector<int> word;
    for (int u = a.start; chosen[u] != -1; u = a.go[u][chosen[u]])
        word.push_back(chosen[u]);
    return {false, word};
}

int main() {
    // Ukázkové načtení nahraď formátem zadání. Sloupce jsou a, b.
    // Přijímá a, b, aa, ab. Stav 3 je past obsahující cyklus.
    DFA a{0, {{1, 2}, {2, 2}, {3, 3}, {3, 3}}, {0, 1, 1, 0}};
    const string abeceda = "ab";
    auto vypis = [&](const optional<vector<int>> &word) {
        if (!word) {
            cout << "NEEXISTUJE\n";
            return;
        }
        for (int c : *word) cout << abeceda[c];
        cout << '\n';
    };
    vypis(shortest_word(a));
    auto longest = longest_word(a);
    if (longest.infinite) cout << "NEKONECNY\n";
    else vypis(longest.word);
}
