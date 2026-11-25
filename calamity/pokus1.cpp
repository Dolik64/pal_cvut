#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

// Struktura pro hranu (silnici)
struct Edge {
    int u, v;
};

// Disjoint Set Union (Union-Find) pro Kruskalův algoritmus
struct DSU {
    vector<int> parent;
    vector<int> rnk;

    void init(int n) {
        parent.resize(n + 1);
        rnk.assign(n + 1, 0);
        int i = 1;
        if (i <= n) {
            do {
                parent[i] = i;
                i++;
            } while (i <= n);
        }
    }

    int find(int i) {
        // Hledání kořene s kompresí cesty (path halving) pomocí do-while
        if (parent[i] != i) {
            do {
                parent[i] = parent[parent[i]];
                i = parent[i];
            } while (parent[i] != i);
        }
        return i;
    }

    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (rnk[root_i] < rnk[root_j]) {
                parent[root_i] = root_j;
            } else if (rnk[root_i] > rnk[root_j]) {
                parent[root_j] = root_i;
            } else {
                parent[root_j] = root_i;
                rnk[root_i]++;
            }
            return true;
        }
        return false;
    }
};

int main() {
    // Zrychlení C++ I/O operací (zásadní pro velké vstupy)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T, D, R;
    // POZOR: Zadání definuje pořadí T (města), D (okresy), R (silnice)
    if (!(cin >> T >> D >> R)) return 0;

    vector<vector<int>> adj(T + 1);
    // Přihrádky pro hrany podle ceny (cena je vždy 1 až 250)
    vector<Edge> edges_by_cost[251];

    // 1. Načtení silnic
    if (R > 0) {
        int i = 0;
        do {
            int u, v, c;
            cin >> u >> v >> c;
            adj[u].push_back(v);
            adj[v].push_back(u);
            edges_by_cost[c].push_back({u, v});
            i++;
        } while (i < R);
    }

    // 2. Vícezdrojové BFS (Multi-source BFS) pro přiřazení měst do okresů
    vector<int> dist(T + 1, -1);
    vector<int> district(T + 1, 0);
    // Statický kruhový/lineární buffer místo std::queue pro maximální rychlost
    vector<int> q(T + 5);
    int q_head = 0, q_tail = 0;

    // Vložíme okresní města 1 až D ve vzestupném pořadí jejich ID.
    // Tím automaticky vyřešíme podmínku: při stejné vzdálenosti vyhrává menší ID.
    if (D > 0) {
        int d = 1;
        do {
            dist[d] = 0;
            district[d] = d;
            q[q_tail++] = d;
            d++;
        } while (d <= D);
    }

    if (q_head < q_tail) {
        do {
            int u = q[q_head++];
            const auto& neighbors = adj[u];
            size_t sz = neighbors.size();
            if (sz > 0) {
                size_t j = 0;
                do {
                    int v = neighbors[j];
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        district[v] = district[u];
                        q[q_tail++] = v;
                    }
                    j++;
                } while (j < sz);
            }
        } while (q_head < q_tail);
    }

    // 3. Fáze 1 a Fáze 2 pomocí Kruskalova algoritmu s Bucket Sortem
    DSU dsu;
    dsu.init(T);

    // Přihrádky pro hrany mezi různými okresy (pro 2. fázi)
    vector<Edge> inter_edges[251];
    long long total_cost = 0;

    // FÁZE 1: Minimální kostra uvnitř každého okresu zvlášť
    int c = 1;
    do {
        const auto& bucket = edges_by_cost[c];
        size_t sz = bucket.size();
        if (sz > 0) {
            size_t j = 0;
            do {
                Edge e = bucket[j];
                if (district[e.u] == district[e.v]) {
                    // Hrana uvnitř jednoho okresu -> zpracujeme hned v 1. fázi
                    if (dsu.unite(e.u, e.v)) {
                        total_cost += c;
                    }
                } else {
                    // Hrana mezi dvěma různými okresy -> odložíme na 2. fázi
                    inter_edges[c].push_back(e);
                }
                j++;
            } while (j < sz);
        }
        c++;
    } while (c <= 250);

    // FÁZE 2: Propojení jednotlivých okresů do jednoho celku
    c = 1;
    do {
        const auto& bucket = inter_edges[c];
        size_t sz = bucket.size();
        if (sz > 0) {
            size_t j = 0;
            do {
                Edge e = bucket[j];
                if (dsu.unite(e.u, e.v)) {
                    total_cost += c;
                }
                j++;
            } while (j < sz);
        }
        c++;
    } while (c <= 250);

    // Výpis celkové minimální ceny
    cout << total_cost << "\n";

    return 0;
}