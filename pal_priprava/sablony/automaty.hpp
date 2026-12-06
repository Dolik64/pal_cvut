#pragma once
#include <bits/stdc++.h>

namespace pal {
// DFA použij, když z jednoho stavu vede po stejném znaku nejvýše jedna šipka.
// Stavy čísluj od 0. Zvol abecedu např. "ab" a přechody ukládej do sloupců v tomto pořadí.
// Pro n stavů a k znaků vytvoř go jako n řádků po k hodnotách -1. final má n nul.
// Pro šipku u → v po znaku c nastav go[u][c] = v, koncový stav označ final[u] = 1.
struct DFA {
    int start = 0;
    std::vector<std::vector<int>> go;
    std::vector<char> final;
};

// Když úloha hledá nejkratší přijímané slovo v DFA, volej auto w = pal::shortest_word(a).
// !w znamená, že žádné slovo neexistuje. w->empty() znamená platné prázdné slovo.
// Pro neprázdný výsledek vypisuj for (int c : *w) std::cout << abeceda[c];
// Pokud je abeceda seřazená podle zadání, při shodě délek vyhraje první slovo v tomto pořadí.
inline std::optional<std::vector<int>> shortest_word(const DFA &a) {
    int n = a.go.size();
    // par: -2 = ještě neviděn, -1 = start. letter ukládá znak použitý při příchodu.
    std::vector<int> par(n, -2), letter(n);
    std::queue<int> q;
    q.push(a.start);
    par.at(a.start) = -1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        // Poprvé jsme v koncovém stavu. Z rodičů složíme slovo od konce a otočíme ho.
        if (a.final[u]) {
            std::vector<int> w;
            while (par[u] != -1) {
                w.push_back(letter[u]);
                u = par[u];
            }
            std::reverse(w.begin(), w.end());
            return w;
        }
        for (int c = 0; c < (int)a.go[u].size(); ++c) {
            int v = a.go[u][c];
            if (v != -1 && par[v] == -2) {
                par[v] = u;
                letter[v] = c;
                q.push(v);
            }
        }
    }
    return std::nullopt;
}

// Doplň chybějící přechody před doplňkem jazyka či produktem. Volej auto b = pal::complete(a).
// b je kopie automatu. Pokud chybí šipka, přesměruje se do nového nekoncového stavu.
// Z této pasti už každý znak vede zpět do pasti. Vstup musí mít alespoň jeden stav.
inline DFA complete(DFA a) {
    int n = a.go.size(), sigma = a.go.at(0).size();
    bool missing = false;
    for (auto &row : a.go)
        for (int &v : row)
            if (v == -1) {
                v = n;
                missing = true;
            }
    if (missing) {
        a.go.push_back(std::vector<int>(sigma, n));
        a.final.push_back(false);
    }
    return a;
}

// Dvě pravidla nad jedním slovem řeš společným automatem. Oba vstupy musejí mít
// stejnou abecedu ve stejném pořadí. Volej pal::product(a, b, '&') pro průnik,
// '|' pro sjednocení, '-' pro slova přijímaná a a odmítaná b.
// Výsledné DFA předej např. do shortest_word. Velikost je n*m stavů po doplnění pastí.
inline DFA product(DFA a, DFA b, char mode = '&') {
    a = complete(a);
    b = complete(b);
    int n = a.go.size(), m = b.go.size(), k = a.go[0].size();
    if ((int)b.go[0].size() != k || 1LL * n * m > INT_MAX)
        throw std::invalid_argument("abeceda/velikost produktu");
    if (mode != '&' && mode != '|' && mode != '-')
        throw std::invalid_argument("mode");
    DFA r;
    r.start = a.start * m + b.start;
    r.go.assign(n * m, std::vector<int>(k));
    r.final.resize(n * m);
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < m; ++v) {
            // Dvojice (u,v) má číslo u*m+v. Jeden znak posune oba automaty najednou.
            int z = u * m + v;
            r.final[z] = mode == '&'   ? (a.final[u] && b.final[v])
                         : mode == '|' ? (a.final[u] || b.final[v])
                                       : (a.final[u] && !b.final[v]);
            for (int c = 0; c < k; ++c)
                r.go[z][c] = a.go[u][c] * m + b.go[v][c];
        }
    return r;
}

// NFA použij, když jeden znak může ze stavu vést do více cílů nebo existují epsilon šipky.
// go[u][c] je seznam cílů po znaku s indexem c, eps[u] jsou cíle bez přečtení znaku.
// Pro n stavů připrav n řádků go po k prázdných seznamech a eps.resize(n), final.resize(n).
// Přechod přidáš go[u][c].push_back(v), epsilon šipku eps[u].push_back(v).
struct NFA {
    int start = 0;
    std::vector<std::vector<std::vector<int>>> go;
    std::vector<std::vector<int>> eps;
    std::vector<char> final;
};

// Epsilon uzávěr. V active[u] označ 1 všechny výchozí stavy a volej pal::closure(a, active).
// Vrácená maska zahrnuje i všechny stavy dosažitelné bez přečtení znaku.
inline std::vector<char> closure(const NFA &a, std::vector<char> active) {
    std::vector<int> st;
    for (int u = 0; u < (int)active.size(); ++u)
        if (active[u])
            st.push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        // Každý stav přidáváme nejvýše jednou, takže skončíme i při epsilon cyklu.
        for (int v : a.eps[u])
            if (!active[v]) {
                active[v] = 1;
                st.push_back(v);
            }
    }
    return active;
}

// Test, zda NFA přijímá celé zadané slovo. Volej pal::accepts(a, word).
// word je seznam indexů znaků, např. {0, 1, 0} pro "aba" v abecedě "ab".
// Prázdný vektor testuje epsilon. Stačí jedna větev, která po celém slově skončí v konci.
inline bool accepts(const NFA &a, const std::vector<int> &word) {
    std::vector<char> active(a.go.size());
    active.at(a.start) = 1;
    active = closure(a, active);
    for (int c : word) {
        std::vector<char> next(a.go.size());
        for (int u = 0; u < (int)a.go.size(); ++u)
            if (active[u])
                for (int v : a.go[u].at(c))
                    next[v] = 1;
        // Po jednom znaku lze opět následovat libovolný počet epsilon šipek.
        active = closure(a, next);
    }
    for (int u = 0; u < (int)a.go.size(); ++u)
        if (active[u] && a.final[u])
            return true;
    return false;
}

} // namespace pal
