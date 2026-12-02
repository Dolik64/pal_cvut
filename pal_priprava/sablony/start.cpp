// Spustitelny priklad: neorientovany nevazeny graf, nejkratsi cesta.
// Vstup: n m s t (vrcholy 1..n), pote m dvojic u v.
// Vystup: pocet hran, nebo -1. Toto NENI univerzalni format zkousky!
#include "grafy.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t))
        return 0;
    --s;
    --t;
    pal::Graph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto r = pal::bfs(g, {s});
    std::cout << (r.d[t] == pal::INF ? -1 : r.d[t]) << '\n';
}
