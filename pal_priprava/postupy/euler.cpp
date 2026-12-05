#include <bits/stdc++.h>

// Neorientovany multigraf; kazda hrana v seznamu jednou, smycky povoleny.
// Vraci vrcholy Eulerova tahu nebo nullopt. Pro m=0 vraci {0}, pro n=0 {}.
std::optional<std::vector<int>> euler(int n, const std::vector<std::pair<int, int>> &edges) {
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

int main() {
    int n = 2;
    std::vector<std::pair<int, int>> edges;
    // Dvě samostatné paralelní hrany. Každou do seznamu přidáme jednou.
    edges.emplace_back(0, 1);
    edges.emplace_back(0, 1);
    auto tah = euler(n, edges);
    if (!tah) {
        std::cout << "tah neexistuje\n";
        return 0;
    }
    for (int u : *tah)
        std::cout << u << ' ';
    std::cout << '\n';
}
