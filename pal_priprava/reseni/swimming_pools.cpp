// Dvakrat SCC: nejprve bezpecnost, potom vzajemna dostupnost jen silnymi vrcholy.
// BFS pouziva bitove mnoziny, aby neprochazela milion hran pro kazdy zdroj.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>
using namespace std;
vector<int> scc(const vector<vector<int>> &g, const vector<vector<int>> &rg) {
    int n = static_cast<int>(g.size());
    vector<int> order, stack, next(n), comp(n, -1);
    vector<char> seen(n);
    for (int root = 0; root < n; ++root)
        if (!seen[root]) {
            stack.push_back(root);
            seen[root] = true;
            while (!stack.empty()) {
                int u = stack.back();
                if (next[u] == static_cast<int>(g[u].size())) {
                    order.push_back(u);
                    stack.pop_back();
                } else {
                    int v = g[u][next[u]++];
                    if (!seen[v]) {
                        seen[v] = true;
                        stack.push_back(v);
                    }
                }
            }
        }
    int id = 0;
    for (auto it = order.rbegin(); it != order.rend(); ++it)
        if (comp[*it] < 0) {
            comp[*it] = id;
            stack.push_back(*it);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int v : rg[u])
                    if (comp[v] < 0) {
                        comp[v] = id;
                        stack.push_back(v);
                    }
            }
            ++id;
        }
    return comp;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m))
        return 0;
    vector<vector<int>> g(n), rg(n);
    vector<pair<int, int>> edges(m);
    for (auto &[u, v] : edges) {
        cin >> u >> v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }
    auto comp = scc(g, rg);
    vector<char> strong(n, true);
    for (auto [u, v] : edges)
        if (comp[u] != comp[v])
            strong[u] = false; // Jen ODCHOZI slaba hrana.
    for (auto &row : g)
        row.clear();
    for (auto &row : rg)
        row.clear();
    for (auto [u, v] : edges)
        if (strong[u] && strong[v]) {
            g[u].push_back(v);
            rg[v].push_back(u);
        }
    comp = scc(g, rg);
    vector<int> size(n);
    int largest = 0;
    for (int u = 0; u < n; ++u)
        if (strong[u])
            largest = max(largest, ++size[comp[u]]);
    int words = (n + 63) / 64;
    vector<uint64_t> adjacency(n * words);
    for (auto [u, v] : edges)
        if (strong[u] && strong[v] && comp[u] == comp[v] && size[comp[u]] == largest)
            adjacency[u * words + v / 64] |= uint64_t(1) << (v % 64);
    vector<long long> cost(n);
    for (int source = 0; source < n; ++source)
        if (strong[source] && size[comp[source]] == largest) {
            vector<uint64_t> seen(words), next_layer(words);
            vector<int> frontier{source};
            seen[source / 64] |= uint64_t(1) << (source % 64);
            int depth = 0;
            while (!frontier.empty()) {
                fill(next_layer.begin(), next_layer.end(), 0);
                for (int u : frontier)
                    for (int w = 0; w < words; ++w)
                        next_layer[w] |= adjacency[u * words + w];
                frontier.clear();
                ++depth;
                for (int w = 0; w < words; ++w) {
                    uint64_t bits = next_layer[w] & ~seen[w];
                    seen[w] |= bits;
                    while (bits) {
                        int bit = __builtin_ctzll(bits), v = w * 64 + bit;
                        bits &= bits - 1;
                        frontier.push_back(v);
                        cost[source] += 2LL * depth;
                        cost[v] += depth;
                    }
                }
            }
        }
    long long best = numeric_limits<long long>::max();
    int count = 0;
    for (int u = 0; u < n; ++u)
        if (strong[u] && size[comp[u]] == largest) {
            if (cost[u] < best) {
                best = cost[u];
                count = 1;
            } else if (cost[u] == best)
                ++count;
        }
    cout << count << ' ' << largest - 1 << ' ' << best << '\n';
}
