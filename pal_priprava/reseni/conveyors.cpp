// CSR drzi vsechny sousedy v jednom poli, coz setri pamet velkych grafu.
// Kosaraju je iterativni: graf s milionem vrcholu nevycerpa rekurzivni zasobnik.
#include <algorithm>
#include <deque>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
struct Graph {
    vector<int> offset, to;
    Graph(int n, const vector<pair<int, int>> &edges, bool reverse = false)
        : offset(n + 1), to(edges.size()) {
        for (auto [u, v] : edges)
            ++offset[(reverse ? v : u) + 1];
        partial_sum(offset.begin(), offset.end(), offset.begin());
        auto next = offset;
        for (auto [u, v] : edges) {
            if (reverse)
                swap(u, v);
            to[next[u]++] = v;
        }
    }
};
vector<int> components(const Graph &g, const Graph &rg, int &count) {
    int n = static_cast<int>(g.offset.size()) - 1;
    vector<char> seen(n);
    vector<int> order, stack, next = g.offset;
    for (int root = 0; root < n; ++root)
        if (!seen[root]) {
            stack.push_back(root);
            seen[root] = true;
            while (!stack.empty()) {
                int u = stack.back();
                if (next[u] == g.offset[u + 1]) {
                    order.push_back(u);
                    stack.pop_back();
                } else {
                    int v = g.to[next[u]++];
                    if (!seen[v]) {
                        seen[v] = true;
                        stack.push_back(v);
                    }
                }
            }
        }
    vector<int> component(n, -1);
    count = 0;
    for (auto it = order.rbegin(); it != order.rend(); ++it)
        if (component[*it] == -1) {
            component[*it] = count;
            stack.push_back(*it);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int e = rg.offset[u]; e < rg.offset[u + 1]; ++e) {
                    int v = rg.to[e];
                    if (component[v] == -1) {
                        component[v] = count;
                        stack.push_back(v);
                    }
                }
            }
            ++count;
        }
    return component;
}

// Conveyor Reconfigurations: zdrojove SCC + vzdalenosti pri cenach 0/1.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, central;
    if (!(cin >> n >> m >> central))
        return 0;
    vector<pair<int, int>> edges(m);
    for (auto &[u, v] : edges)
        cin >> u >> v;
    Graph g(n, edges), rg(n, edges, true);
    int count = 0;
    auto component = components(g, rg, count);
    vector<char> incoming(count);
    for (auto [u, v] : edges)
        if (component[u] != component[v])
            incoming[component[v]] = true;
    vector<pair<int, int>>().swap(edges);
    const int INF = numeric_limits<int>::max() / 4;
    vector<int> dist(n, INF);
    vector<char> settled(n);
    deque<int> q;
    dist[central] = 0;
    q.push_front(central);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        if (settled[u])
            continue;
        settled[u] = true;
        // Puvodni smer je zdarma; v opacnem smeru platime jednu rekonfiguraci.
        for (int e = g.offset[u]; e < g.offset[u + 1]; ++e) {
            int v = g.to[e];
            if (dist[u] < dist[v]) {
                dist[v] = dist[u];
                q.push_front(v);
            }
        }
        for (int e = rg.offset[u]; e < rg.offset[u + 1]; ++e) {
            int v = rg.to[e];
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                q.push_back(v);
            }
        }
    }
    vector<int> cheapest(count, INF);
    for (int u = 0; u < n; ++u)
        cheapest[component[u]] = min(cheapest[component[u]], dist[u]);
    long long answer = 0;
    for (int c = 0; c < count; ++c)
        if (!incoming[c]) {
            if (cheapest[c] == INF) {
                cerr << "Centralni sklad nedosahne vsech zdrojovych komponent.\n";
                return 1;
            }
            answer += cheapest[c];
        }
    cout << answer << '\n';
}
