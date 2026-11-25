#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;
using Edge = pair<int, int>;

// Sousedi vrcholu v lezi v to[offset[v] ... offset[v + 1]).
struct Graph {
    vector<int> offset, to;

    Graph(int n, const vector<Edge>& edges) : offset(n + 1), to(edges.size()) {
        if (edges.empty()) return;
        size_t i = 0;
        do {
            ++offset[edges[i].first + 1];
        } while (++i < edges.size());

        partial_sum(offset.begin(), offset.end(), offset.begin());
        auto next = offset;
        i = 0;
        do {
            auto [u, v] = edges[i];
            to[next[u]++] = v;
        } while (++i < edges.size());
    }
};

vector<int> finish_order(const Graph& g, int n) {
    vector<char> seen(n);
    vector<int> order;
    vector<pair<int, int>> stack;  // (vrchol, dalsi hrana k prozkoumani)
    if (n == 0) return order;
    int root = 0;
    do {
        if (seen[root]) continue;
        seen[root] = true;
        stack.emplace_back(root, g.offset[root]);
        while (!stack.empty()) {
            auto& [u, next] = stack.back();
            if (next == g.offset[u + 1]) {
                order.push_back(u);
                stack.pop_back();
                continue;
            }
            int v = g.to[next++];
            if (!seen[v]) {
                seen[v] = true;
                stack.emplace_back(v, g.offset[v]);
            }
        }
    } while (++root < n);
    return order;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, a, p;
    if (!(cin >> n >> m >> a >> p)) return 0;
    --p;
    vector<int> starts(a);
    if (!starts.empty()) {
        size_t i = 0;
        do {
            cin >> starts[i];
            --starts[i];
        } while (++i < starts.size());
    }
    vector<Edge> edges(m);
    if (!edges.empty()) {
        size_t i = 0;
        do {
            auto& [u, v] = edges[i];
            cin >> u >> v;
            --u;
            --v;
        } while (++i < edges.size());
    }

    vector<int> component(n, -1), weight;
    {
        auto order = finish_order(Graph(n, edges), n);
        if (!edges.empty()) {
            size_t i = 0;
            do {
                swap(edges[i].first, edges[i].second);
            } while (++i < edges.size());
        }
        Graph reverse_graph(n, edges);
        vector<int> stack;
        // Cisla komponent rostou v topologickem poradi puvodniho grafu.
        auto it = order.rbegin();
        if (it != order.rend()) {
            do {
                int root = *it;
                if (component[root] != -1) continue;
                int id = static_cast<int>(weight.size());
                weight.push_back(0);
                stack.push_back(root);
                component[root] = id;
                while (!stack.empty()) {
                    int u = stack.back();
                    stack.pop_back();
                    ++weight[id];
                    int i = reverse_graph.offset[u];
                    int end = reverse_graph.offset[u + 1];
                    if (i == end) continue;
                    do {
                        int v = reverse_graph.to[i];
                        if (component[v] == -1) {
                            component[v] = id;
                            stack.push_back(v);
                        }
                    } while (++i < end);
                }
            } while (++it != order.rend());
        }
    }

    // Vratime hranam puvodni smer a ponechame jen prechody mezi komponentami.
    if (!edges.empty()) {
        size_t i = 0;
        do {
            Edge& edge = edges[i];
            edge = Edge{component[edge.second], component[edge.first]};
        } while (++i < edges.size());
    }
    edges.erase(remove_if(edges.begin(), edges.end(),
                          [](Edge e) { return e.first == e.second; }), edges.end());
    int k = static_cast<int>(weight.size());
    Graph dag(k, edges);
    vector<Edge>().swap(edges);

    int goal = component[p];
    if (!starts.empty()) {
        size_t i = 0;
        do {
            starts[i] = component[starts[i]];
        } while (++i < starts.size());
    }
    sort(starts.begin(), starts.end());
    starts.erase(unique(starts.begin(), starts.end()), starts.end());

    // best[c] je nejvetsi pocet ruznych mist na spolecne ceste z c do cile.
    vector<int> best(k);
    best[goal] = weight[goal];
    if (goal > 0) {
        int c = goal;
        do {
            --c;
            int suffix = 0;
            int i = dag.offset[c];
            int end = dag.offset[c + 1];
            if (i == end) continue;
            do {
                suffix = max(suffix, best[dag.to[i]]);
            } while (++i < end);
            if (suffix > 0) best[c] = weight[c] + suffix;
        } while (c > 0);
    }

    // Jeden bit na startovni komponentu. Po davkach staci jedno slovo na vrchol DAGu.
    vector<uint64_t> mask(k);
    vector<char> common(k, true);
    if (!starts.empty()) {
        size_t base = 0;
        do {
            size_t count = min(size_t{64}, starts.size() - base);
            uint64_t full = UINT64_MAX >> (64 - count);
            fill(mask.begin(), mask.end(), 0);
            size_t bit = 0;
            do {
                mask[starts[base + bit]] |= uint64_t{1} << bit;
            } while (++bit < count);

            int c = 0;
            do {
                common[c] = common[c] && mask[c] == full;
                if (mask[c] == 0 || best[c] == 0) continue;
                int i = dag.offset[c];
                int end = dag.offset[c + 1];
                if (i == end) continue;
                do {
                    mask[dag.to[i]] |= mask[c];
                } while (++i < end);
            } while (++c <= goal);
            base += count;
        } while (base < starts.size());
    }

    int answer = 0;
    int c = 0;
    do {
        if (common[c]) answer = max(answer, best[c]);
    } while (++c <= goal);
    cout << answer << '\n';
}


