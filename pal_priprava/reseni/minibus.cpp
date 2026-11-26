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

// Connection-Safe Minibus Trips: SCC -> bezpecne zastavky -> maximum na DAG.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m))
        return 0;
    vector<pair<int, int>> edges(m);
    for (auto &[u, v] : edges)
        cin >> u >> v;
    int count = 0;
    vector<int> component;
    {
        Graph g(n, edges), rg(n, edges, true);
        component = components(g, rg, count);
    } // Uvolneni grafu pred vytvorenim kondenzace.
    vector<char> safe(n, true);
    for (auto [u, v] : edges)
        if (component[u] != component[v]) {
            safe[u] = false;
            safe[v] = false; // OBA konce nebezpecne hrany!
        }
    vector<int> weight(count);
    for (int u = 0; u < n; ++u)
        weight[component[u]] += safe[u];
    for (auto &[u, v] : edges) {
        u = component[u];
        v = component[v];
    }
    edges.erase(remove_if(edges.begin(), edges.end(), [](auto e) { return e.first == e.second; }),
                edges.end());
    Graph dag(count, edges);
    vector<int> indegree(count), best = weight;
    for (auto [u, v] : edges)
        ++indegree[v];
    vector<pair<int, int>>().swap(edges);
    queue<int> q;
    for (int c = 0; c < count; ++c)
        if (!indegree[c])
            q.push(c);
    int answer = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        answer = max(answer, best[u]);
        for (int e = dag.offset[u]; e < dag.offset[u + 1]; ++e) {
            int v = dag.to[e];
            best[v] = max(best[v], best[u] + weight[v]);
            if (--indegree[v] == 0)
                q.push(v);
        }
    }
    cout << answer << '\n';
}
