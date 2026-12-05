#include <climits>
#include <iostream>
#include <deque>
#include <utility>
#include <optional>
#include <string>
#include <vector>

using namespace std;

struct NFA {
    int start = 0;
    vector<vector<vector<int>>> go;
    vector<vector<int>> eps;
    vector<char> final;
};

// Minimum nejprve podle délky, pak podle pořadí sloupců v abecedě.
optional<vector<int>> shortest_word(const NFA &a) {
    int n = a.go.size();
    int sigma = a.go[a.start].size();
    vector<vector<pair<int, int>>> reverseEdges(n);
    for (int u = 0; u < n; ++u) {
        for (int v : a.eps[u]) reverseEdges[v].emplace_back(u, 0);
        for (const auto &targets : a.go[u])
            for (int v : targets) reverseEdges[v].emplace_back(u, 1);
    }

    // Zpětné 0–1 BFS: epsilon stojí 0, přečtený znak stojí 1.
    vector<int> distance(n, INT_MAX);
    deque<int> q;
    for (int u = 0; u < n; ++u)
        if (a.final[u]) {
            distance[u] = 0;
            q.push_back(u);
        }
    vector<char> done(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        if (done[u]) continue;
        done[u] = 1;
        for (auto [v, cost] : reverseEdges[u]) {
            if (distance[u] + cost >= distance[v]) continue;
            distance[v] = distance[u] + cost;
            if (cost == 0) q.push_front(v);
            else q.push_back(v);
        }
    }
    if (distance[a.start] == INT_MAX) return nullopt;

    // Stav může být členem jen jedné vrstvy, dané jeho vzdáleností.
    vector<char> inserted(n);
    auto add = [&](vector<int> &states, int u) {
        if (!inserted[u]) {
            inserted[u] = 1;
            states.push_back(u);
        }
    };

    vector<int> active;
    add(active, a.start);
    vector<int> word;
    for (int remaining = distance[a.start]; remaining > 0; --remaining) {
        for (size_t i = 0; i < active.size(); ++i)
            for (int v : a.eps[active[i]])
                if (distance[v] == remaining) add(active, v);

        int chosen = sigma;
        for (int u : active)
            for (int c = 0; c < chosen; ++c)
                for (int v : a.go[u][c])
                    if (distance[v] == remaining - 1) {
                        chosen = c;
                        break;
                    }

        vector<int> next;
        for (int u : active)
            for (int v : a.go[u][chosen])
                if (distance[v] == remaining - 1) add(next, v);
        word.push_back(chosen);
        active = move(next);
    }
    return word;
}

int main() {
    // Ukázkové načtení nahraď formátem zadání. Sloupce jsou a, b.
    // Dvě větve po a přijímají ab a aa. Druhá větev vede na aa.
    NFA a;
    a.go.assign(5, vector<vector<int>>(2));
    a.eps = {{1}, {}, {}, {}, {}};
    a.go[1][0] = {2, 3};
    a.go[2][1] = {4};
    a.go[3][0] = {4};
    a.final = {0, 0, 0, 0, 1};
    const string abeceda = "ab";
    auto word = shortest_word(a);
    if (!word) cout << "NEEXISTUJE\n";
    else {
        for (int c : *word) cout << abeceda[c];
        cout << '\n';
    }
}
