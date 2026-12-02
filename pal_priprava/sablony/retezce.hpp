#pragma once
#include <bits/stdc++.h>
namespace pal {
// Byte retezce (ASCII); prazdny vzor odpovida vsem n+1 hranicim.
inline std::vector<int> kmp(const std::string &text, const std::string &p) {
    if (p.empty()) {
        std::vector<int> r(text.size() + 1);
        std::iota(r.begin(), r.end(), 0);
        return r;
    }
    std::vector<int> pi(p.size()), r;
    for (int i = 1, j = 0; i < (int)p.size(); ++i) {
        while (j && p[i] != p[j])
            j = pi[j - 1];
        if (p[i] == p[j])
            ++j;
        pi[i] = j;
    }
    for (int i = 0, j = 0; i < (int)text.size(); ++i) {
        while (j && text[i] != p[j])
            j = pi[j - 1];
        if (text[i] == p[j])
            ++j;
        if (j == (int)p.size()) {
            r.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return r;
}
// substring=false: posledni hodnota je LD(pattern,text).
// substring=true: r[j] je minimum LD(pattern,text[i..j)) pro 0<=i<=j.
// Nevraci vsechny zacatky; hodnoty jsou minimalni ceny, ne pocty operaci konkretni editace.
inline std::vector<int> edit_row(const std::string &p, const std::string &text,
                                 bool substring = false, bool replace = true) {
    std::vector<int> prev(text.size() + 1), cur(text.size() + 1);
    if (!substring)
        std::iota(prev.begin(), prev.end(), 0);
    for (int i = 1; i <= (int)p.size(); ++i) {
        cur[0] = i;
        for (int j = 1; j <= (int)text.size(); ++j) {
            cur[j] = std::min(prev[j] + 1, cur[j - 1] + 1);
            if (p[i - 1] == text[j - 1])
                cur[j] = std::min(cur[j], prev[j - 1]);
            else if (replace)
                cur[j] = std::min(cur[j], prev[j - 1] + 1);
        }
        prev.swap(cur);
    }
    return prev;
}
inline std::vector<int> hamming_matches(const std::string &t, const std::string &p, int k) {
    std::vector<int> r;
    for (int i = 0; i + (int)p.size() <= (int)t.size(); ++i) {
        int d = 0;
        for (int j = 0; j < (int)p.size(); ++j)
            d += (t[i + j] != p[j]);
        if (d <= k)
            r.push_back(i);
    }
    return r;
}
// Aho-Corasick pro a..z. Vloz vsechny NEPRAZDNE vzory, jednou build(), pak dotazy.
// Duplicitni vzory maji samostatna ID. Bez kopirovani vystupnich seznamu do kazdeho uzlu.
struct Aho {
    struct Node {
        std::array<int, 26> next;
        int fail = 0, outlink = -1;
        std::vector<int> ids;
        Node() { next.fill(-1); }
    };
    std::vector<Node> a{Node{}};
    bool built = false;
    static int symbol(char c) {
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("abeceda a..z");
        return c - 'a';
    }
    void add(const std::string &p, int id) {
        if (built || p.empty())
            throw std::invalid_argument("add pred build, neprazdny vzor");
        int u = 0;
        for (char ch : p) {
            int c = symbol(ch);
            if (a[u].next[c] == -1) {
                int v = a.size();
                a[u].next[c] = v;
                a.emplace_back();
            }
            u = a[u].next[c];
        }
        a[u].ids.push_back(id);
    }
    void build() {
        if (built)
            throw std::logic_error("build pouze jednou");
        built = true;
        std::queue<int> q;
        for (int c = 0; c < 26; ++c) {
            int v = a[0].next[c];
            if (v == -1)
                a[0].next[c] = 0;
            else
                q.push(v);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            int f = a[u].fail;
            a[u].outlink = a[f].ids.empty() ? a[f].outlink : f;
            for (int c = 0; c < 26; ++c) {
                int v = a[u].next[c];
                if (v == -1)
                    a[u].next[c] = a[f].next[c];
                else {
                    a[v].fail = a[f].next[c];
                    q.push(v);
                }
            }
        }
    }
    // Dvojice (index posledniho znaku, ID vzoru), vcetne prekryvu.
    std::vector<std::pair<int, int>> matches(const std::string &t) const {
        if (!built)
            throw std::logic_error("chybi build");
        std::vector<std::pair<int, int>> r;
        int u = 0;
        for (int i = 0; i < (int)t.size(); ++i) {
            u = a[u].next[symbol(t[i])];
            for (int v = u; v != -1; v = a[v].outlink)
                for (int id : a[v].ids)
                    r.push_back({i, id});
        }
        return r;
    }
};
} // namespace pal
