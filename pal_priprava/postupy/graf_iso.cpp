#include <bits/stdc++.h>

using Matrix = std::vector<std::vector<bool>>;

// Jednoduché neorientované grafy bez smyček. Vrátí první nalezené zobrazení.
std::optional<std::vector<int>> najdi_vzor(const Matrix &vzor, const Matrix &host,
                                          bool indukovany = true) {
    int k = vzor.size(), n = host.size();
    if (k > n)
        return std::nullopt;

    std::vector<int> stupen_vzoru(k), stupen_hostitele(n), poradi(k);
    std::iota(poradi.begin(), poradi.end(), 0);
    for (int u = 0; u < k; ++u)
        stupen_vzoru[u] = std::count(vzor[u].begin(), vzor[u].end(), true);
    for (int v = 0; v < n; ++v)
        stupen_hostitele[v] = std::count(host[v].begin(), host[v].end(), true);
    std::sort(poradi.begin(), poradi.end(), [&](int a, int b) {
        return stupen_vzoru[a] > stupen_vzoru[b];
    });

    std::vector<int> obraz(k, -1);
    std::vector<bool> pouzity(n);
    auto hledej = [&](auto &&self, int i) -> bool {
        if (i == k)
            return true;
        int u = poradi[i];
        for (int v = 0; v < n; ++v) {
            if (pouzity[v] || stupen_hostitele[v] < stupen_vzoru[u])
                continue;
            bool sedi = true;
            for (int j = 0; j < i; ++j) {
                int x = poradi[j];
                if ((indukovany || vzor[u][x]) && vzor[u][x] != host[v][obraz[x]]) {
                    sedi = false;
                    break;
                }
            }
            if (!sedi)
                continue;
            obraz[u] = v;
            pouzity[v] = true;
            if (self(self, i + 1))
                return true;
            pouzity[v] = false;
            obraz[u] = -1;
        }
        return false;
    };
    if (!hledej(hledej, 0))
        return std::nullopt;
    return obraz;
}

int main() {
    Matrix vzor(3, std::vector<bool>(3)), host(4, std::vector<bool>(4));
    auto pridej = [](Matrix &g, int u, int v) {
        g[u][v] = g[v][u] = true;
    };
    // Vzor je třívrcholová cesta. Hostitel je čtyřvrcholový cyklus.
    pridej(vzor, 0, 1);
    pridej(vzor, 1, 2);
    pridej(host, 0, 1);
    pridej(host, 1, 2);
    pridej(host, 2, 3);
    pridej(host, 3, 0);

    auto obraz = najdi_vzor(vzor, host);
    if (!obraz) {
        std::cout << "NE\n";
        return 0;
    }
    for (int v : *obraz)
        std::cout << v << ' ';
    std::cout << '\n';
}
