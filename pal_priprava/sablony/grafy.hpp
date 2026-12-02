#pragma once
#include <bits/stdc++.h>
namespace pal {
using ll = long long;
constexpr ll INF = std::numeric_limits<ll>::max() / 4;
using Graph = std::vector<std::vector<int>>;
using WGraph = std::vector<std::vector<std::pair<int, ll>>>;
struct Paths {
    std::vector<ll> d;
    std::vector<int> parent;
};
// Vrcholy 0..n-1. Nedosazitelne = INF. Zdroje maji vzdalenost 0.
inline Paths bfs(const Graph &g, const std::vector<int> &sources) {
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
// Nezaporne vahy, vsechny konecne vzdalenosti musi byt < INF.
inline Paths dijkstra(const WGraph &g, const std::vector<int> &sources) {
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
inline Paths zero_one_bfs(const WGraph &g, int s) {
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
inline std::vector<int> restore_path(const Paths &r, int t) {
    if (r.d.at(t) == INF)
        return {};
    std::vector<int> p;
    for (int u = t; u != -1; u = r.parent[u])
        p.push_back(u);
    std::reverse(p.begin(), p.end());
    return p;
}
// nullopt znamena cyklus; prazdny graf ma platne prazdne poradi.
inline std::optional<std::vector<int>> topological(const Graph &g) {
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
struct SCC {
    int count;
    std::vector<int> id;
    Graph dag;
};
// Kosaraju bez rekurze, nepouziva hloubku systemoveho zasobniku.
inline SCC scc(const Graph &g) {
    int n = g.size();
    Graph rev(n);
    for (int u = 0; u < n; ++u)
        for (int v : g[u])
            rev[v].push_back(u);
    std::vector<char> seen(n);
    std::vector<int> order;
    for (int s = 0; s < n; ++s)
        if (!seen[s]) {
            std::vector<std::pair<int, size_t>> st{{s, 0}};
            seen[s] = 1;
            while (!st.empty()) {
                int u = st.back().first;
                size_t &i = st.back().second;
                if (i < g[u].size()) {
                    int v = g[u][i++];
                    if (!seen[v]) {
                        seen[v] = 1;
                        st.push_back({v, 0});
                    }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
    SCC r{0, std::vector<int>(n, -1), {}};
    std::reverse(order.begin(), order.end());
    for (int s : order)
        if (r.id[s] == -1) {
            std::vector<int> st{s};
            r.id[s] = r.count;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (int v : rev[u])
                    if (r.id[v] == -1) {
                        r.id[v] = r.count;
                        st.push_back(v);
                    }
            }
            ++r.count;
        }
    r.dag.resize(r.count);
    for (int u = 0; u < n; ++u)
        for (int v : g[u])
            if (r.id[u] != r.id[v])
                r.dag[r.id[u]].push_back(r.id[v]);
    // Deduplikace: vhodna pro cesty mezi komponentami, ne pro pocitani puvodnich hran.
    for (auto &row : r.dag) {
        std::sort(row.begin(), row.end());
        row.erase(std::unique(row.begin(), row.end()), row.end());
    }
    return r;
}
struct DSU {
    std::vector<int> p, sz;
    explicit DSU(int n) : p(n), sz(n, 1) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) {
        while (x != p[x]) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (sz[a] < sz[b])
            std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};
struct Edge {
    int u, v;
    ll w;
};
struct Forest {
    ll weight = 0;
    std::vector<int> edges;
    int components = 0;
};
// Vystupni indexy odkazuji do puvodniho pole hran. Soucet musi vejit do ll.
inline Forest kruskal(int n, const std::vector<Edge> &e) {
    DSU d(n);
    Forest r;
    r.components = n;
    std::vector<int> idx(e.size());
    std::iota(idx.begin(), idx.end(), 0);
    std::stable_sort(idx.begin(), idx.end(), [&](int a, int b) { return e[a].w < e[b].w; });
    for (int i : idx)
        if (d.unite(e[i].u, e[i].v)) {
            r.weight += e[i].w;
            r.edges.push_back(i);
            --r.components;
        }
    return r;
}
// Neorientovany multigraf; kazda hrana v seznamu jednou, smycky povoleny.
// Vraci vrcholy Eulerova tahu nebo nullopt. Pro m=0 vraci {0}, pro n=0 {}.
inline std::optional<std::vector<int>> euler(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v] = edges[i];
        adj.at(u).push_back({v, i});
        adj.at(v).push_back({u, i});
    }
    if (n == 0)
        return std::vector<int>{};
    std::vector<int> odd;
    int s = 0;
    for (int u = 0; u < n; ++u) {
        if (!adj[u].empty())
            s = u;
        if (adj[u].size() % 2)
            odd.push_back(u);
    }
    if (odd.size() != 0 && odd.size() != 2)
        return std::nullopt;
    if (!odd.empty())
        s = odd[0];
    std::vector<int> st{s}, answer, at(n);
    std::vector<char> used(edges.size());
    while (!st.empty()) {
        int u = st.back();
        while (at[u] < (int)adj[u].size() && used[adj[u][at[u]].second])
            ++at[u];
        if (at[u] == (int)adj[u].size()) {
            answer.push_back(u);
            st.pop_back();
        } else {
            auto [v, id] = adj[u][at[u]++];
            used[id] = 1;
            st.push_back(v);
        }
    }
    if (answer.size() != edges.size() + 1)
        return std::nullopt;
    std::reverse(answer.begin(), answer.end());
    return answer;
}
} // namespace pal
