#include <bits/stdc++.h>

using ll = long long;
constexpr ll INF = std::numeric_limits<ll>::max() / 4;
using Graph = std::vector<std::vector<int>>;
struct Paths {
    std::vector<ll> d;
    std::vector<int> parent;
};
// Vrcholy 0..n-1. Nedosazitelne = INF. Zdroje maji vzdalenost 0.
Paths bfs(const Graph &g, const std::vector<int> &sources) {
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    std::queue<int> q;
    for (int s : sources)
        if (r.d.at(s) == INF) {
            r.d[s] = 0;
            q.push(s);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (r.d[v] == INF) {
                r.d[v] = r.d[u] + 1;
                r.parent[v] = u;
                q.push(v);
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
    Graph g(5);
    // Ukázkové neorientované hrany zapíšeme oběma směry.
    for (int u = 0; u < 3; ++u) {
        g[u].push_back(u + 1);
        g[u + 1].push_back(u);
    }
    const std::vector<int> sources{0, 3};
    int cil = 2;
    Paths r = bfs(g, sources);

    if (r.d[cil] == INF) {
        std::cout << "nedosazitelny\n";
        return 0;
    }
    std::cout << r.d[cil] << '\n';
    for (int u : restore_path(r, cil))
        std::cout << u << ' ';
    std::cout << '\n';
}
