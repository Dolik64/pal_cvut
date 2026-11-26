// Certifikat 0 otevira vrchol, 1 jej zavira. Dva koreny certifikatu spojime hranou.
// Centra nasledne prepocitame, kanonicke typy jsou presne vektory typu deti.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;
struct Hash {
    size_t operator()(const vector<int> &a) const {
        size_t h = 0;
        for (int x : a)
            h ^= size_t(x) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nmin, nmax, hmin, hmax;
    if (!(cin >> nmin >> nmax >> hmin >> hmax))
        return 0;
    unordered_map<vector<int>, int, Hash> intern;
    vector<char> in_first;
    long long answer = 0;
    for (int which = 0; which < 2; ++which) {
        string code;
        cin >> code;
        vector<pair<int, int>> edges;
        vector<int> stack, roots;
        int n = 0;
        for (char c : code) {
            if (c == '0') {
                int u = n++;
                if (stack.empty())
                    roots.push_back(u);
                else
                    edges.push_back({stack.back(), u});
                stack.push_back(u);
            } else if (c == '1' && !stack.empty())
                stack.pop_back();
            else {
                cerr << "Neplatny certifikat.\n";
                return 1;
            }
        }
        if (!stack.empty() || roots.empty() || roots.size() > 2) {
            cerr << "Neplatny pocet korenu certifikatu.\n";
            return 1;
        }
        if (roots.size() == 2)
            edges.push_back({roots[0], roots[1]});
        vector<int> offset(n + 1), to(2 * edges.size());
        for (auto [u, v] : edges) {
            ++offset[u + 1];
            ++offset[v + 1];
        }
        partial_sum(offset.begin(), offset.end(), offset.begin());
        auto next = offset;
        for (auto [u, v] : edges) {
            to[next[u]++] = v;
            to[next[v]++] = u;
        }
        vector<pair<int, int>>().swap(edges);
        vector<int>().swap(next);
        string().swap(code);
        vector<int> degree(n), order;
        order.reserve(n);
        for (int u = 0; u < n; ++u) {
            degree[u] = offset[u + 1] - offset[u];
            if (degree[u] <= 1)
                order.push_back(u);
        }
        int remaining = n;
        size_t head = 0;
        while (remaining > 2) {
            size_t end = order.size();
            remaining -= static_cast<int>(end - head);
            while (head < end) {
                int u = order[head++];
                for (int e = offset[u]; e < offset[u + 1]; ++e)
                    if (--degree[to[e]] == 1)
                        order.push_back(to[e]);
            }
        }
        vector<int> centers(order.begin() + head, order.end()), parent(n, -1);
        vector<int>().swap(degree);
        order.clear();
        for (int c : centers) {
            parent[c] = -2;
            order.push_back(c);
        }
        for (size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            for (int e = offset[u]; e < offset[u + 1]; ++e) {
                int v = to[e];
                if (parent[v] == -1) {
                    parent[v] = u;
                    order.push_back(v);
                }
            }
        }
        vector<int> size(n, 1), height(n), type(n, -1), children;
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int u = *it;
            children.clear();
            bool valid = true;
            for (int e = offset[u]; e < offset[u + 1]; ++e) {
                int v = to[e];
                if (parent[v] == u) {
                    size[u] += size[v];
                    height[u] = max(height[u], height[v] + 1);
                    children.push_back(type[v]);
                    valid &= type[v] >= 0;
                }
            }
            if (size[u] > nmax || height[u] > hmax || !valid)
                continue;
            sort(children.begin(), children.end());
            auto [entry, inserted] = intern.emplace(children, static_cast<int>(intern.size()));
            type[u] = entry->second;
            if (inserted)
                in_first.push_back(false);
            if (parent[u] == -2 || size[u] < nmin || height[u] < hmin)
                continue;
            if (which == 0)
                in_first[type[u]] = true;
            else if (in_first[type[u]])
                ++answer;
        }
    }
    cout << answer << '\n';
}
