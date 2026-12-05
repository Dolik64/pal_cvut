#include <bits/stdc++.h>

using ll = long long;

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
Forest kruskal(int n, const std::vector<Edge> &e) {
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

int main() {
    int n = 3;
    std::vector<Edge> edges;
    // Každou neorientovanou hranu přidáme jednou jako {u, v, váha}.
    edges.push_back({0, 1, 2});
    edges.push_back({1, 2, 3});
    edges.push_back({0, 2, 10});

    Forest r = kruskal(n, edges);
    std::cout << r.weight << ' ' << r.components << '\n';
    for (int i : r.edges) {
        const Edge &e = edges[i];
        std::cout << e.u << ' ' << e.v << '\n';
    }
}
