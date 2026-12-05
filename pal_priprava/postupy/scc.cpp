#include <bits/stdc++.h>

using Graph = std::vector<std::vector<int>>;

struct SCC {
    int count;
    std::vector<int> id;
    Graph dag;
};
// Kosaraju bez rekurze, nepouziva hloubku systemoveho zasobniku.
SCC scc(const Graph &g) {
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

int main() {
    Graph g(4);
    // Přidáváme pouze orientovanou hranu u -> v.
    g[0].push_back(1);
    g[1].push_back(0);
    g[1].push_back(2);
    g[2].push_back(3);
    g[3].push_back(2);

    SCC c = scc(g);
    std::cout << c.count << '\n';
    for (int id : c.id)
        std::cout << id << ' ';
    std::cout << '\n';
    for (int u = 0; u < c.count; ++u)
        for (int v : c.dag[u])
            std::cout << u << " -> " << v << '\n';
}
