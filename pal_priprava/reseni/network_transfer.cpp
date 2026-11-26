// Indukovany izomorfismus maleho grafu: presne hledani s prorezavanim.
#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m))
        return 0;
    vector<vector<char>> a(n, vector<char>(n));
    vector<int> da(n);
    for (int i = 0, u, v; i < m; ++i) {
        cin >> u >> v;
        a[u][v] = a[v][u] = true;
        ++da[u];
        ++da[v];
    }
    int h, e, f;
    cin >> h >> e >> f;
    vector<char> fast(h);
    for (int i = 0, v; i < f; ++i) {
        cin >> v;
        fast[v] = true;
    }
    vector<vector<char>> b(h, vector<char>(h));
    vector<vector<long long>> w(h, vector<long long>(h));
    vector<int> db(h);
    bool nonnegative = true;
    long long minimum_edge = LLONG_MAX;
    for (int i = 0, u, v; i < e; ++i) {
        long long c;
        cin >> u >> v >> c;
        b[u][v] = b[v][u] = true;
        w[u][v] = w[v][u] = c;
        ++db[u];
        ++db[v];
        nonnegative &= c >= 0;
        minimum_edge = min(minimum_edge, c);
    }
    vector<vector<char>> twin(n, vector<char>(n));
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v) {
            bool same = true;
            for (int x = 0; x < n; ++x)
                if (x != u && x != v && a[u][x] != a[v][x])
                    same = false;
            twin[u][v] = twin[v][u] = same;
        }
    vector<int> image(n, -1);
    vector<char> used(h);
    int best_fast = -1;
    long long best_cost = LLONG_MAX;
    function<void(int, int, long long)> search = [&](int depth, int found, long long cost) {
        if (depth == n) {
            if (found > best_fast || (found == best_fast && cost < best_cost)) {
                best_fast = found;
                best_cost = cost;
            }
            return;
        }
        int available_fast = 0;
        for (int v = 0; v < h; ++v)
            if (!used[v] && fast[v])
                ++available_fast;
        int upper = found + min(n - depth, available_fast);
        int remaining_edges = m;
        for (int u = 0; u < n; ++u)
            if (image[u] >= 0)
                for (int v = u + 1; v < n; ++v)
                    if (image[v] >= 0 && a[u][v])
                        --remaining_edges;
        long long lower_cost =
            cost + (minimum_edge == LLONG_MAX ? 0 : minimum_edge * remaining_edges);
        if (upper < best_fast || (nonnegative && upper == best_fast && lower_cost >= best_cost))
            return;
        int chosen = -1;
        vector<int> candidates;
        // Vyber nejvice omezeneho dosud neprirazeneho vrcholu.
        for (int u = 0; u < n; ++u)
            if (image[u] < 0) {
                vector<int> possible;
                for (int v = 0; v < h; ++v)
                    if (!used[v] && db[v] >= da[u] && h - 1 - db[v] >= n - 1 - da[u]) {
                        bool ok = true;
                        for (int x = 0; x < n && ok; ++x)
                            if (image[x] >= 0) {
                                if (a[u][x] != b[v][image[x]])
                                    ok = false;
                                // Zamenitelne vrcholy maleho grafu radi obrazy podle ID.
                                if (twin[u][x] && ((u < x) != (v < image[x])))
                                    ok = false;
                            }
                        if (ok)
                            possible.push_back(v);
                    }
                if (possible.empty())
                    return;
                if (chosen < 0 || possible.size() < candidates.size() ||
                    (possible.size() == candidates.size() && da[u] > da[chosen])) {
                    chosen = u;
                    candidates = move(possible);
                }
            }
        auto increment = [&](int v) {
            long long sum = 0;
            for (int x = 0; x < n; ++x)
                if (image[x] >= 0 && a[chosen][x])
                    sum += w[v][image[x]];
            return sum;
        };
        sort(candidates.begin(), candidates.end(), [&](int u, int v) {
            if (fast[u] != fast[v])
                return fast[u] > fast[v];
            return increment(u) < increment(v);
        });
        for (int v : candidates) {
            long long add = increment(v);
            image[chosen] = v;
            used[v] = true;
            search(depth + 1, found + fast[v], cost + add);
            used[v] = false;
            image[chosen] = -1;
        }
    };
    search(0, 0, 0);
    if (best_fast < 0) {
        cerr << "Zadani neurcuje vystup pro neexistujici obraz.\n";
        return 1;
    }
    cout << best_fast << ' ' << best_cost << '\n';
}
