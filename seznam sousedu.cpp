#include <iostream>
#include <vector>
#include <utility>

using namespace std;

/*
============================================================
            PAL - SEZNAM SOUSEDU (ADJACENCY LIST)
============================================================

Použití:
    - grafy
    - stromy
    - BFS
    - DFS
    - hledání cyklů
    - hledání komponent
    - hledání cest

Indexování:
    0 až n-1 -> vector<vector<int>> adj(n);
    1 až n   -> vector<vector<int>> adj(n + 1);

Orientovaný graf:
    adj[u].push_back(v);

Neorientovaný graf:
    adj[u].push_back(v);
    adj[v].push_back(u);

============================================================
*/


// ========================================================
// 1. NAČTENÍ SEZNAMU HRAN
// ========================================================

vector<pair<int, int>> readEdges(int m) {

    vector<pair<int, int>> edges(m);

    for (int i = 0; i < m; ++i) {
        cin >> edges[i].first >> edges[i].second;
    }

    return edges;
}


// ========================================================
// 2. VYTVOŘENÍ SEZNAMU SOUSEDŮ
// ========================================================

vector<vector<int>> createGraph(
    int n,
    const vector<pair<int, int>>& edges,
    bool directed = false
) {
    // Každý vrchol dostane vlastní seznam sousedů
    vector<vector<int>> adj(n);

    for (const auto& [u, v] : edges) {

        // Hrana z u do v
        adj[u].push_back(v);

        // U neorientovaného grafu přidáme i opačný směr
        if (!directed) {
            adj[v].push_back(u);
        }
    }

    return adj;
}


// ========================================================
// 3. KONTROLNÍ VÝPIS SEZNAMU SOUSEDŮ
// ========================================================

void printGraph(const vector<vector<int>>& adj) {

    for (size_t u = 0; u < adj.size(); ++u) {

        cerr << "Vrchol " << u << ": ";

        for (int v : adj[u]) {
            cerr << v << ' ';
        }

        cerr << '\n';
    }
}


// ========================================================
// 4. VÝPOČET STUPŇŮ VRCHOLŮ
// ========================================================

vector<int> getDegrees(const vector<vector<int>>& adj) {

    vector<int> degree(adj.size());

    for (size_t u = 0; u < adj.size(); ++u) {

        // Stupeň = počet sousedů u neorientovaného grafu.
        // U orientovaného grafu jde o výstupní stupeň.
        degree[u] = adj[u].size();
    }

    return degree;
}


// ========================================================
// 5. NALEZENÍ LISTŮ NEORIENTOVANÉHO STROMU
// ========================================================

vector<int> getLeaves(const vector<vector<int>>& adj) {

    vector<int> leaves;

    for (size_t u = 0; u < adj.size(); ++u) {

        // V netriviálním neorientovaném stromu
        // má list právě jednoho souseda.
        if (adj[u].size() == 1) {
            leaves.push_back(u);
        }
    }

    return leaves;
}


// ========================================================
// 6. HLAVNÍ PROGRAM
// ========================================================

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Počet vrcholů a hran
    int n, m;
    cin >> n >> m;

    // Načtení hran
    vector<pair<int, int>> edges = readEdges(m);

    // Vytvoření neorientovaného grafu
    vector<vector<int>> adj = createGraph(n, edges);

    // Kontrolní výpis
    printGraph(adj);

    // Výpočet stupňů
    vector<int> degree = getDegrees(adj);

    // Nalezení vrcholů se stupněm 1
    vector<int> leaves = getLeaves(adj);

    // Zde bude samotný algoritmus úlohy.

    return 0;
}