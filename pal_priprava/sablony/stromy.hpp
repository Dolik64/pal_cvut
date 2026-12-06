#pragma once
#include <bits/stdc++.h>

namespace pal {
// Hledej jedno nebo dvě centra stromu, třeba před porovnáním stromů bez daného kořene.
// Vstup je jednoduchý neorientovaný strom. Ulož každou hranu do obou seznamů sousedů.
// pal::centers(g) vrátí čísla center. Cesta 0–1–2–3 má centra {1,2}, v případně jiném pořadí.
// Funkce kontroluje souvislost a počet záznamů hran. Prázdný graf vrátí prázdný výsledek.
inline std::vector<int> centers(const std::vector<std::vector<int>> &g) {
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
    // Odebíráme celou vrstvu listů naráz. Poslední jeden nebo dva vrcholy jsou centra.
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

// Porovnej dva stromy s předepsanými kořeny. Připrav map<vector<int>,int> slovnik.
// Volej pal::rooted_type(a, korenA, slovnik) a pal::rooted_type(b, korenB, slovnik).
// Stejné ID znamená shodný tvar jen při použití téže mapy. Předpoklad je neprázdný
// neorientovaný strom s platným kořenem, bez barev a bez důrazu na pořadí dětí.
inline int rooted_type(const std::vector<std::vector<int>> &g, int root,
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
    // Opačným pořadím dostane každý syn typ dřív než jeho rodič.
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        std::vector<int> children;
        for (int v : g[u])
            if (parent[v] == u)
                children.push_back(type[v]);
        // Seřazené typy dětí popisují tvar podstromu nezávisle na očíslování a pořadí.
        std::sort(children.begin(), children.end());
        auto [it, inserted] = dict.emplace(children, dict.size());
        type[u] = it->second;
    }
    return type[root];
}

// Potřebuješ zjistit, zda mají dva neobarvené stromy bez daného kořene stejný tvar.
// pal::tree_isomorphic(a,b) vrátí true, když lze vrcholy přejmenovat a zachovat hrany.
// Používej seznamy s oběma směry každé hrany. Pro obecné grafy otevři kartu graf_iso.
inline bool tree_isomorphic(const std::vector<std::vector<int>> &a,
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
    // Izomorfismus zachovává centra. Kořen ca[0] proto zkusíme proti všem centrům b.
    for (int c : cb)
        if (rooted_type(b, c, dict) == t)
            return true;
    return false;
}

} // namespace pal
