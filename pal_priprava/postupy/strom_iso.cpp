#include <bits/stdc++.h>

using Graph = std::vector<std::vector<int>>;

// Jednoduche neorientovane stromy bez barev. Kontroluje pocet hran a souvislost.
std::vector<int> centers(const std::vector<std::vector<int>> &g) {
    int n = g.size();
    if (!n)
        return {};
    long long edges = 0;
    for (auto &r : g)
        edges += r.size();
    if (edges != 2LL * (n - 1))
        throw std::invalid_argument("neni strom");
    std::vector<char> seen(n);
    std::vector<int> st{0};
    seen[0] = 1;
    int count = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        ++count;
        for (int v : g[u])
            if (!seen.at(v)) {
                seen[v] = 1;
                st.push_back(v);
            }
    }
    if (count != n)
        throw std::invalid_argument("nesouvisly strom");
    std::vector<int> d(n);
    std::queue<int> q;
    for (int u = 0; u < n; ++u) {
        d[u] = g[u].size();
        if (d[u] <= 1)
            q.push(u);
    }
    int left = n;
    while (left > 2) {
        int k = q.size();
        left -= k;
        while (k--) {
            int u = q.front();
            q.pop();
            for (int v : g[u])
                if (--d[v] == 1)
                    q.push(v);
        }
    }
    std::vector<int> r;
    while (!q.empty()) {
        r.push_back(q.front());
        q.pop();
    }
    return r;
}
// Sdileny slovnik pro oba porovnavane stromy; ID z oddelenych slovniku se neporovnavaji.
int rooted_type(const std::vector<std::vector<int>> &g, int root,
                       std::map<std::vector<int>, int> &dict) {
    int n = g.size();
    std::vector<int> parent(n, -1), order{root}, type(n);
    parent[root] = root;
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : g[u])
            if (parent[v] == -1) {
                parent[v] = u;
                order.push_back(v);
            }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        std::vector<int> children;
        for (int v : g[u])
            if (parent[v] == u)
                children.push_back(type[v]);
        std::sort(children.begin(), children.end());
        auto [it, inserted] = dict.emplace(children, dict.size());
        type[u] = it->second;
    }
    return type[root];
}
bool tree_isomorphic(const std::vector<std::vector<int>> &a,
                            const std::vector<std::vector<int>> &b) {
    if (a.size() != b.size())
        return false;
    if (a.empty())
        return true;
    auto ca = centers(a), cb = centers(b);
    if (ca.size() != cb.size())
        return false;
    std::map<std::vector<int>, int> dict;
    int t = rooted_type(a, ca[0], dict);
    for (int c : cb)
        if (rooted_type(b, c, dict) == t)
            return true;
    return false;
}

int main() {
    Graph a(4), b(4);
    auto pridej = [](Graph &g, int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    };
    // Dvě cesty se stejným tvarem a odlišným očíslováním vrcholů.
    pridej(a, 0, 1);
    pridej(a, 1, 2);
    pridej(a, 2, 3);
    pridej(b, 0, 2);
    pridej(b, 2, 3);
    pridej(b, 3, 1);

    std::cout << (tree_isomorphic(a, b) ? "ANO" : "NE") << '\n';
}
