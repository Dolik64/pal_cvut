#include <bits/stdc++.h>

using ll = long long;
constexpr ll INF = std::numeric_limits<ll>::max() / 4;
using WGraph = std::vector<std::vector<std::pair<int, ll>>>;
struct Paths {
    std::vector<ll> d;
    std::vector<int> parent;
};
// Nezaporne vahy, vsechny konecne vzdalenosti musi byt < INF.
Paths dijkstra(const WGraph &g, const std::vector<int> &sources) {
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    using Item = std::pair<ll, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    for (auto &row : g)
        for (auto [v, w] : row)
            if (w < 0 || w >= INF)
                throw std::invalid_argument("vaha");
    for (int s : sources)
        if (r.d.at(s) == INF) {
            r.d[s] = 0;
            q.push({0, s});
        }
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d != r.d[u])
            continue;
        for (auto [v, w] : g[u])
            if (d <= INF - w && d + w < r.d[v]) {
                r.d[v] = d + w;
                r.parent[v] = u;
                q.push({r.d[v], v});
            }
    }
    return r;
}
std::vector<int> restore_path(const Paths &r, int t) {
    if (r.d.at(t) == INF)
        return {};
    std::vector<int> p;
    for (int u = t; u != -1; u = r.parent[u])
        p.push_back(u);
    std::reverse(p.begin(), p.end());
    return p;
}

int main() {
    WGraph g(4);
    // Orientované hrany u -> v ukládáme jako dvojice {v, váha}.
    g[0].push_back({1, 8});
    g[0].push_back({2, 1});
    g[2].push_back({1, 1});
    int start = 0, cil = 1;
    Paths r = dijkstra(g, {start});

    if (r.d[cil] == INF) {
        std::cout << "nedosazitelny\n";
        return 0;
    }
    std::cout << r.d[cil] << '\n';
    for (int u : restore_path(r, cil))
        std::cout << u << ' ';
    std::cout << '\n';
}
