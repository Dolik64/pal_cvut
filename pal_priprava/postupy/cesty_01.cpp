#include <bits/stdc++.h>

using ll = long long;
constexpr ll INF = std::numeric_limits<ll>::max() / 4;
using WGraph = std::vector<std::vector<std::pair<int, ll>>>;
struct Paths {
    std::vector<ll> d;
    std::vector<int> parent;
};
Paths zero_one_bfs(const WGraph &g, int s) {
    for (auto &row : g)
        for (auto [v, w] : row)
            if (w != 0 && w != 1)
                throw std::invalid_argument("vaha neni 0/1");
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    std::deque<std::pair<ll, int>> q;
    r.d.at(s) = 0;
    q.push_back({0, s});
    while (!q.empty()) {
        auto [d, u] = q.front();
        q.pop_front();
        if (d != r.d[u])
            continue;
        for (auto [v, w] : g[u])
            if (d + w < r.d[v]) {
                r.d[v] = d + w;
                r.parent[v] = u;
                if (w == 0)
                    q.push_front({r.d[v], v});
                else
                    q.push_back({r.d[v], v});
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
    // Orientované hrany u -> v ukládáme jako dvojice {v, cena 0 nebo 1}.
    g[0].push_back({1, 1});
    g[0].push_back({2, 0});
    g[2].push_back({1, 0});
    int start = 0, cil = 1;
    Paths r = zero_one_bfs(g, start);

    if (r.d[cil] == INF) {
        std::cout << "nedosazitelny\n";
        return 0;
    }
    std::cout << r.d[cil] << '\n';
    for (int u : restore_path(r, cil))
        std::cout << u << ' ';
    std::cout << '\n';
}
