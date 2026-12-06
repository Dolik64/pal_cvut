#pragma once
#include <bits/stdc++.h>

namespace pal {
// KMP: přesné hledání jednoho vzoru v textu, včetně překryvů.
// pal::kmp("ababa", "aba") vrátí {0, 2}. Pozice jsou od nuly a měří se v bajtech.
// Prázdný vzor se shoduje na všech n+1 hranicích, včetně konce textu.
inline std::vector<int> kmp(const std::string &text, const std::string &p) {
    if (p.empty()) {
        std::vector<int> r(text.size() + 1);
        std::iota(r.begin(), r.end(), 0);
        return r;
    }
    // pi[i] udává délku nejdelšího vlastního začátku p[0..i], který je zároveň jeho koncem.
    // Při neshodě se vrátíme na tuto kratší shodu bez opětovného čtení textu.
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
            // i je konec shody. Zachováme použitelný konec vzoru pro překrývající se výskyty.
            r.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return r;
}

// Editační vzdálenost: počet vložení, smazání a případně náhrad jednotlivých znaků.
// pal::edit_row("abc", "xxabc").back() dá 2, protože porovnáváme celé řetězce.
// auto r = pal::edit_row(p, text, true) dovolí začít v libovolném místě textu.
// r[j] je nejnižší cena výskytu končícího těsně před j. Může odpovídat i prázdnému úseku.
// Čtvrtý argument false zakáže náhradu znaku. Výsledek drží ceny, pozice začátků neukládá.
inline std::vector<int> edit_row(const std::string &p, const std::string &text,
                                 bool substring = false, bool replace = true) {
    std::vector<int> prev(text.size() + 1), cur(text.size() + 1);
    // První řádek počítá cenu prázdného vzoru. Při hledání úseku je přeskočení začátku zdarma.
    if (!substring)
        std::iota(prev.begin(), prev.end(), 0);
    for (int i = 1; i <= (int)p.size(); ++i) {
        cur[0] = i;
        for (int j = 1; j <= (int)text.size(); ++j) {
            // Smazání nebo vložení stojí 1. Diagonála značí shodu či náhradu.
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

// Hamming: text prohlížíme po oknech délky vzoru. Povolí nejvýše k odlišných znaků
// na stejných pozicích. Hodí se pro náhrady bez vkládání a mazání.
// pal::hamming_matches("ababa", "aba", 0) vrátí {0, 2}. Čas roste jako počet oken × délka vzoru.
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

// Aho–Corasick hledej tehdy, když máš mnoho vzorů a jeden nebo více textů.
// Postup: pal::Aho ac; ac.add("aba", 0); ac.add("ba", 1); ac.build();
// Pak auto vyskyty = ac.matches(text);. Stavbu dělej jednou, texty můžeš hledat opakovaně.
// Vzory i text používají a..z. Vzory musejí být neprázdné. Duplicitám můžeš dát vlastní ID.
struct Aho {
    struct Node {
        std::array<int, 26> next;
        int fail = 0, outlink = -1;
        std::vector<int> ids;

        Node() { next.fill(-1); }
    };
    std::vector<Node> a{Node{}};
    bool built = false;

    // Převede písmeno a..z na sloupec 0..25. Jiný bajt vyvolá výjimku.
    static int symbol(char c) {
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("abeceda a..z");
        return c - 'a';
    }

    // Vlož vzor do stromu prefixů a u posledního uzlu ulož jeho ID. Volej před build().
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

    // Doplň přechody pro případ neshody. Volej jednou po vložení všech vzorů.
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
            // fail vede na nejdelší kratší konec, který je známým prefixem.
            // outlink nás přesouvá přímo na další uzel s dokončeným vzorem.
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

    // Vrátí (index posledního znaku od 0, ID vzoru) včetně překryvů.
    // Začátek dopočítej jako konec - délka_vzoru + 1. Délku si ulož podle ID při přidání.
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
