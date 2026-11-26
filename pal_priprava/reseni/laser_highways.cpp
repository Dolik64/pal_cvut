// Laser Highways: BFS vrstvy -> slouceni nizsi vrstvy do korene -> Kruskal.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>
using namespace std;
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
    int n, m, capital;
    if (!(cin >> n >> m >> capital))
        return 0;
    vector<Edge> edges(m);
    vector<vector<int>> graph(n);
    for (auto &e : edges) {
        cin >> e.u >> e.v >> e.w;
        graph[e.u].push_back(e.v);
        graph[e.v].push_back(e.u);
    }
    vector<int> layer(n, -1);
    queue<int> q;
    layer[capital] = 0;
    q.push(capital);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u])
            if (layer[v] == -1) {
                layer[v] = layer[u] + 1;
                q.push(v);
            }
    }
    // Kazda vrstva ma vlastni ulohu: propojit mesta k libovolnym sestupum.
    // Nizsi konec kazde sestupne hrany nahradime spolecnym virtualnim korenem.
    // Jako jeho cislo lze pouzit capital: puvodni vrstva 0 ma jen tento vrchol.
    for (auto &e : edges) {
        if (layer[e.u] < layer[e.v])
            e.u = capital;
        else if (layer[e.v] < layer[e.u])
            e.v = capital;
    }
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) { return a.w < b.w; });
    DSU dsu(n);
    long long cost = 0;
    for (auto e : edges)
        if (dsu.unite(e.u, e.v))
            cost += e.w;
    cout << cost << '\n';
}
