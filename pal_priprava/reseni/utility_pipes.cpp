// Utility Pipes: nejblizsi huby -> nerozhodnute farmy -> MST kazde oblasti.
// Samostatny program C++17. Vrcholy vstupu jsou cislovane od 0.
#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
struct Edge {
    int u, v, w;
};
struct DSU {
    vector<int> parent, size;
    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m))
        return 0;
    vector<Edge> edges(m);
    vector<vector<pair<int, int>>> graph(n);
    for (auto &e : edges) {
        cin >> e.u >> e.v >> e.w;
        graph[e.u].push_back({e.v, e.w});
        graph[e.v].push_back({e.u, e.w});
    }
    const ll INF = numeric_limits<ll>::max() / 4;
    vector<ll> dist(n, INF);
    // owner = -1: zatim neznamy; -2: dva nebo vice nejblizsich hubu.
    vector<int> owner(n, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    int hubs;
    cin >> hubs;
    for (int i = 0, h; i < hubs; ++i) {
        cin >> h;
        dist[h] = 0;
        owner[h] = h;
        pq.push({0, h});
    }
    // 1. Dijkstra z vice zdroju: zjisti pouze vzdalenosti.
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u])
            continue;
        for (auto [v, w] : graph[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    // 2. Po hranach nejkratsich cest prenes identitu zdroje.
    // Kladne vahy zarucuji, ze vsechny predchudce uz mame zpracovane.
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return dist[a] < dist[b]; });
    for (int u : order)
        for (auto [v, w] : graph[u]) {
            if (dist[u] == INF || dist[u] + w != dist[v])
                continue;
            if (owner[v] == -1)
                owner[v] = owner[u];
            else if (owner[v] != owner[u])
                owner[v] = -2;
        }
    int undecided = count(owner.begin(), owner.end(), -2);
    // 3. Pro cenu potrubi pouzij vsechny vnitrni hrany, ne jen nejkratsi cesty!
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) { return a.w < b.w; });
    DSU dsu(n);
    ll cost = 0;
    for (auto e : edges)
        if (owner[e.u] >= 0 && owner[e.u] == owner[e.v] && dsu.unite(e.u, e.v))
            cost += e.w;
    cout << cost << ' ' << undecided << '\n';
}
