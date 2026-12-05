#include <bits/stdc++.h>

using Graph = std::vector<std::vector<int>>;

using ll = long long;
using WGraph = std::vector<std::vector<std::pair<int, ll>>>;

// nullopt znamena cyklus; prazdny graf ma platne prazdne poradi.
std::optional<std::vector<int>> topological(const Graph &g) {
    std::vector<int> deg(g.size()), ord;
    std::queue<int> q;
    for (auto &row : g)
        for (int v : row)
            ++deg[v];
    for (int u = 0; u < (int)g.size(); ++u)
        if (!deg[u])
            q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ord.push_back(u);
        for (int v : g[u])
            if (--deg[v] == 0)
                q.push(v);
    }
    if (ord.size() != g.size())
        return std::nullopt;
    return ord;
}

int main() {
    Graph g(4);
    WGraph vahy(4);
    // Pro topologické pořadí stačí cíl, pro DP použijeme i váhu.
    auto pridej = [&](int u, int v, ll w) {
        g[u].push_back(v);
        vahy[u].push_back({v, w});
    };
    pridej(0, 1, -5);
    pridej(0, 2, 2);
    pridej(1, 2, 10);
    int start = 0, cil = 2;

    auto poradi = topological(g);
    if (!poradi) {
        std::cout << "cyklus\n";
        return 0;
    }
    // Prázdná hodnota znamená, že ze startu ještě žádnou cestu neznáme.
    std::vector<std::optional<ll>> best(g.size());
    best[start] = 0;
    for (int u : *poradi) {
        if (!best[u])
            continue;
        for (auto [v, w] : vahy[u]) {
            ll kandidat = *best[u] + w;
            if (!best[v] || kandidat > *best[v])
                best[v] = kandidat;
        }
    }
    if (best[cil])
        std::cout << *best[cil] << '\n';
    else
        std::cout << "nedosazitelny\n";
}
