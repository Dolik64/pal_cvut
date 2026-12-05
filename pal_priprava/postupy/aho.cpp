#include <array>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ID vzoru se vypíše i tehdy, když vzor tvoří koncovku jiného vzoru.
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
    // Dvojice (index posledního znaku, ID vzoru), včetně překryvů.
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

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const std::string text = "aaaa";
    const std::vector<std::string> patterns = {"a", "aaa"};
    Aho aho;
    for (int id = 0; id < static_cast<int>(patterns.size()); ++id)
        aho.add(patterns[id], id);
    aho.build();
    for (auto [end, id] : aho.matches(text)) {
        int start = end + 1 - static_cast<int>(patterns[id].size());
        std::cout << start << ' ' << end + 1 << ' ' << id << '\n';
    }
}
