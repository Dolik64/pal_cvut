#pragma once
#include <bits/stdc++.h>
namespace pal {
// Znaky jsou indexy 0..sigma-1, razene podle pozadovane abecedy. -1 = chybejici prechod.
struct DFA {
    int start = 0;
    std::vector<std::vector<int>> go;
    std::vector<char> final;
};
// Nejkratsi prijimane slovo; mezi stejne dlouhymi lexikograficky prvni.
// nullopt = prazdny jazyk; prazdny vector = epsilon.
inline std::optional<std::vector<int>> shortest_word(const DFA &a) {
    int n = a.go.size();
    std::vector<int> par(n, -2), letter(n);
    std::queue<int> q;
    q.push(a.start);
    par.at(a.start) = -1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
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
// mode: '&' prunik, '|' sjednoceni, '-' A bez B; doplni chybejici prechody pastmi.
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
            int z = u * m + v;
            r.final[z] = mode == '&'   ? (a.final[u] && b.final[v])
                         : mode == '|' ? (a.final[u] || b.final[v])
                                       : (a.final[u] && !b.final[v]);
            for (int c = 0; c < k; ++c)
                r.go[z][c] = a.go[u][c] * m + b.go[v][c];
        }
    return r;
}
// NFA simulace, epsilon hrany zvlast; libovolny pocet stavu, bez determinizace.
struct NFA {
    int start = 0;
    std::vector<std::vector<std::vector<int>>> go;
    std::vector<std::vector<int>> eps;
    std::vector<char> final;
};
inline std::vector<char> closure(const NFA &a, std::vector<char> active) {
    std::vector<int> st;
    for (int u = 0; u < (int)active.size(); ++u)
        if (active[u])
            st.push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : a.eps[u])
            if (!active[v]) {
                active[v] = 1;
                st.push_back(v);
            }
    }
    return active;
}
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
        active = closure(a, next);
    }
    for (int u = 0; u < (int)a.go.size(); ++u)
        if (active[u] && a.final[u])
            return true;
    return false;
}
} // namespace pal
