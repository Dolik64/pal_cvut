#include <bits/stdc++.h>

using Graph = std::vector<std::vector<int>>;

struct DfsResult {
    std::vector<int> finished;
    bool cycle = false;
};

DfsResult dfs(const Graph &g) {
    // Stav vrcholu je 0 (nenavštívený), 1 (otevřený) nebo 2 (dokončený).
    std::vector<int> state(g.size());
    DfsResult r;
    for (int s = 0; s < static_cast<int>(g.size()); ++s) {
        if (state[s])
            continue;
        std::vector<std::pair<int, std::size_t>> stack{{s, 0}};
        state[s] = 1;
        while (!stack.empty()) {
            int u = stack.back().first;
            std::size_t &next = stack.back().second;
            if (next == g[u].size()) {
                state[u] = 2;
                r.finished.push_back(u);
                stack.pop_back();
                continue;
            }
            int v = g[u][next++];
            if (state[v] == 1)
                r.cycle = true;
            if (state[v] == 0) {
                state[v] = 1;
                stack.push_back({v, 0});
            }
        }
    }
    return r;
}

int main() {
    Graph g(3);
    // Orientovaný cyklus 1 -> 2 -> 1.
    g[0].push_back(1);
    g[1].push_back(2);
    g[2].push_back(1);

    DfsResult r = dfs(g);
    std::cout << (r.cycle ? "cyklus" : "bez cyklu") << '\n';
    for (int u : r.finished)
        std::cout << u << ' ';
    std::cout << '\n';
}
