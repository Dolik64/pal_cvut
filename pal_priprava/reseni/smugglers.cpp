// Podmnoziny vrcholu -> presne tridy izomorfismu -> disjunktni dvojice.
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <unordered_map>
#include <vector>
using namespace std;
struct Shape {
    array<unsigned, 7> adj{};
    vector<uint32_t> masks;
};
struct TrieNode {
    int child[2] = {-1, -1};
    uint32_t common = ~uint32_t(0);
    int last = -1, leaf = -1;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p, c;
    if (!(cin >> n >> m >> p >> c))
        return 0;
    vector<uint32_t> graph(n);
    for (int i = 0, u, v; i < m; ++i) {
        cin >> u >> v;
        graph[u] |= 1U << v;
        graph[v] |= 1U << u;
    }
    vector<Shape> classes;
    unordered_map<uint32_t, int> cache;
    map<vector<uint64_t>, vector<int>> buckets;
    vector<int> selected;
    function<void(int, int, uint32_t)> enumerate = [&](int first, int edge_count, uint32_t mask) {
        int depth = static_cast<int>(selected.size());
        if (edge_count > c || n - first < p - depth)
            return;
        if (depth < p) {
            for (int v = first; v <= n - (p - depth); ++v) {
                selected.push_back(v);
                enumerate(v + 1, edge_count + __builtin_popcount(graph[v] & mask),
                          mask | (1U << v));
                selected.pop_back();
            }
            return;
        }
        if (edge_count != c)
            return;
        array<unsigned, 7> adj{};
        uint32_t code = 0;
        int bit = 0;
        for (int u = 0; u < p; ++u)
            for (int v = u + 1; v < p; ++v, ++bit)
                if (graph[selected[u]] >> selected[v] & 1) {
                    adj[u] |= 1U << v;
                    adj[v] |= 1U << u;
                    code |= 1U << bit;
                }
        unsigned reached = 1, old = 0;
        while (old != reached) {
            old = reached;
            for (int u = 0; u < p; ++u)
                if (reached >> u & 1)
                    reached |= adj[u];
        }
        if (reached != (1U << p) - 1)
            return;
        int id = -1;
        auto cached = cache.find(code);
        if (cached != cache.end())
            id = cached->second;
        else {
            vector<uint64_t> signatures(p);
            vector<int> degree(p), order(p);
            iota(order.begin(), order.end(), 0);
            for (int u = 0; u < p; ++u)
                degree[u] = __builtin_popcount(adj[u]);
            for (int u = 0; u < p; ++u) {
                signatures[u] = degree[u];
                for (int v = 0; v < p; ++v)
                    if (adj[u] >> v & 1)
                        signatures[u] += uint64_t(1) << (3 + 3 * degree[v]);
            }
            auto key = signatures;
            sort(key.begin(), key.end());
            sort(order.begin(), order.end(),
                 [&](int u, int v) { return signatures[u] > signatures[v]; });
            for (int candidate : buckets[key]) {
                const auto &target = classes[candidate].adj;
                vector<int> mapping(p, -1);
                unsigned used = 0;
                function<bool(int)> match = [&](int level) {
                    if (level == p)
                        return true;
                    int u = order[level];
                    for (int v = 0; v < p; ++v)
                        if (!(used >> v & 1) && __builtin_popcount(target[v]) == degree[u]) {
                            bool ok = true;
                            for (int x = 0; x < p; ++x)
                                if (mapping[x] >= 0 &&
                                    ((adj[u] >> x & 1) != (target[v] >> mapping[x] & 1)))
                                    ok = false;
                            if (!ok)
                                continue;
                            mapping[u] = v;
                            used |= 1U << v;
                            if (match(level + 1))
                                return true;
                            used ^= 1U << v;
                            mapping[u] = -1;
                        }
                    return false;
                };
                if (match(0)) {
                    id = candidate;
                    break;
                }
            }
            if (id < 0) {
                id = static_cast<int>(classes.size());
                classes.push_back({adj, {}});
                buckets[key].push_back(id);
            }
            cache[code] = id;
        }
        classes[id].masks.push_back(mask);
    };
    enumerate(0, 0, 0);
    vector<vector<int>> answers;
    for (auto &group : classes) {
        auto &masks = group.masks;
        if (masks.size() < 2)
            continue;
        uint32_t common = ~uint32_t(0);
        for (auto mask : masks)
            common &= mask;
        if (common)
            continue; // Napriklad vsechny hvezdy se stejnym stredem.
        vector<TrieNode> trie(1);
        for (int i = 0; i < static_cast<int>(masks.size()); ++i) {
            int node = 0;
            trie[node].common &= masks[i];
            trie[node].last = i;
            for (int b = n - 1; b >= 0; --b) {
                int branch = (masks[i] >> b) & 1;
                if (trie[node].child[branch] < 0) {
                    int next = static_cast<int>(trie.size());
                    trie[node].child[branch] = next;
                    trie.emplace_back();
                }
                node = trie[node].child[branch];
                trie[node].common &= masks[i];
                trie[node].last = i;
            }
            trie[node].leaf = i;
        }
        for (int i = 0; i < static_cast<int>(masks.size()); ++i) {
            function<void(int, int)> query = [&](int node, int bit) {
                if (node < 0 || trie[node].last <= i || (trie[node].common & masks[i]))
                    return;
                if (bit < 0) {
                    uint32_t a = masks[i], b = masks[trie[node].leaf];
                    if (__builtin_ctz(a) > __builtin_ctz(b))
                        swap(a, b);
                    vector<int> row;
                    for (int v = 0; v < n; ++v)
                        if (a >> v & 1)
                            row.push_back(v);
                    for (int v = 0; v < n; ++v)
                        if (b >> v & 1)
                            row.push_back(v);
                    answers.push_back(move(row));
                    return;
                }
                query(trie[node].child[0], bit - 1);
                if (!(masks[i] >> bit & 1))
                    query(trie[node].child[1], bit - 1);
            };
            query(0, n - 1);
        }
    }
    sort(answers.begin(), answers.end());
    for (const auto &row : answers) {
        for (size_t i = 0; i < row.size(); ++i) {
            if (i)
                cout << ' ';
            cout << row[i];
        }
        cout << '\n';
    }
}
