// Ukázka použití modulu grafy.hpp. Hledá nejmenší počet hran mezi s a t.
// Na prvním řádku čeká n m s t, potom m dvojic u v. Čísla vrcholů jsou od 1 do n.
// Například vstup 3 2 1 3 a hrany 1 2, 2 3 dají výsledek 2.
// Při úpravě pro zkoušku srovnej formát vstupu, směry hran a výpis nedosažitelnosti.
#include "grafy.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, s, t;
    if (!(std::cin >> n >> m >> s >> t))
        return 0;
    // Modul používá indexy od nuly. Převeď start, cíl i všechny konce hran.
    --s;
    --t;
    pal::Graph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        // Obousměrná silnice. Pro jednosměrnou šipku u → v ponech jen první vložení.
        g[u].push_back(v);
        g[v].push_back(u);
    }
    // Seznam zdrojů má jediný prvek s. Vzdálenost INF vypíšeme jako -1.
    auto r = pal::bfs(g, {s});
    std::cout << (r.d[t] == pal::INF ? -1 : r.d[t]) << '\n';
}
