#include "../sablony/automaty.hpp"
#include "../sablony/cisla.hpp"
#include "../sablony/grafy.hpp"
#include "../sablony/kombinatorika.hpp"
#include "../sablony/retezce.hpp"
#include "../sablony/stromy.hpp"
using namespace std;
long long checks = 0;
void check(bool b) {
    ++checks;
    if (!b)
        throw runtime_error("kontrola " + to_string(checks));
}
mt19937 rng(20261202);
int ri(int n) { return rng() % n; }
int edit_brute(string a, string b,
               bool replace = true) { // plna matice, nezavisla od valcovanych radku
    vector<vector<int>> d(a.size() + 1, vector<int>(b.size() + 1));
    for (int i = 0; i <= (int)a.size(); ++i)
        d[i][0] = i;
    for (int j = 0; j <= (int)b.size(); ++j)
        d[0][j] = j;
    for (int i = 1; i <= (int)a.size(); ++i)
        for (int j = 1; j <= (int)b.size(); ++j)
            d[i][j] = min({d[i - 1][j] + 1, d[i][j - 1] + 1,
                           d[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0
                                              : replace            ? 1
                                                                   : 1000)});
    return d.back().back();
}
string word(int n) {
    string s;
    while (n--)
        s += char('a' + ri(3));
    return s;
}
bool dfa_accept(const pal::DFA &a, const vector<int> &w) {
    int u = a.start;
    for (int c : w) {
        u = a.go[u][c];
        if (u == -1)
            return false;
    }
    return a.final[u];
}
bool nfa_brute(const pal::NFA &a, const vector<int> &w) { // dosazitelnost v grafu (pozice,stav)
    int n = a.go.size();
    vector<vector<bool>> seen(w.size() + 1, vector<bool>(n));
    queue<pair<int, int>> q;
    q.push({0, a.start});
    seen[0][a.start] = true;
    while (!q.empty()) {
        auto [i, u] = q.front();
        q.pop();
        if (i == (int)w.size() && a.final[u])
            return true;
        for (int v : a.eps[u])
            if (!seen[i][v]) {
                seen[i][v] = true;
                q.push({i, v});
            }
        if (i < (int)w.size())
            for (int v : a.go[u][w[i]])
                if (!seen[i + 1][v]) {
                    seen[i + 1][v] = true;
                    q.push({i + 1, v});
                }
    }
    return false;
}
int main() {
    // Nahodne orientovane grafy: Floyd jako oracle pro vsechny vzdalenosti a SCC.
    for (int z = 0; z < 300; ++z) {
        int n = 1 + ri(9);
        pal::Graph g(n);
        pal::WGraph wg(n), binary(n);
        vector<vector<long long>> d(n, vector<long long>(n, pal::INF));
        for (int i = 0; i < n; ++i) {
            d[i][i] = 0;
            for (int j = 0; j < n; ++j)
                if (ri(4) == 0) {
                    int w = ri(10);
                    g[i].push_back(j);
                    wg[i].push_back({j, w});
                    binary[i].push_back({j, w % 2});
                    d[i][j] = min(d[i][j], (long long)w);
                }
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (d[i][k] != pal::INF && d[k][j] != pal::INF)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        auto c = pal::scc(g);
        check(pal::topological(c.dag).has_value());
        for (int i = 0; i < n; ++i) {
            auto r = pal::dijkstra(wg, {i});
            check(r.d == d[i]);
            auto zb = pal::zero_one_bfs(binary, i);
            check(zb.d == pal::dijkstra(binary, {i}).d);
            auto b = pal::bfs(g, {i});
            for (int j = 0; j < n; ++j) {
                check((c.id[i] == c.id[j]) == (d[i][j] != pal::INF && d[j][i] != pal::INF));
                check((b.d[j] != pal::INF) == (d[i][j] != pal::INF));
                auto path = pal::restore_path(b, j);
                check(path.empty() == (b.d[j] == pal::INF));
                if (!path.empty())
                    check((int)path.size() == b.d[j] + 1);
            }
        }
        auto m = pal::dijkstra(wg, {0, n - 1});
        auto b = pal::bfs(g, {0, n - 1});
        auto b0 = pal::bfs(g, {0}), b1 = pal::bfs(g, {n - 1});
        for (int j = 0; j < n; ++j) {
            check(m.d[j] == min(d[0][j], d[n - 1][j]));
            check(b.d[j] == min(b0.d[j], b1.d[j]));
        }
        bool cyc = false;
        for (int i = 0; i < n; ++i)
            for (int j : g[i])
                if (d[j][i] != pal::INF)
                    cyc = true;
        auto ord = pal::topological(g);
        check(bool(ord) == !cyc);
        if (ord) {
            vector<int> pos(n);
            for (int i = 0; i < n; ++i)
                pos[(*ord)[i]] = i;
            for (int i = 0; i < n; ++i)
                for (int j : g[i])
                    check(pos[i] < pos[j]);
        }
    }
    // MST: enumerace vsech podmnozin hran pozadovane velikosti, zaporne vahy a nesouvislost.
    for (int z = 0; z < 180; ++z) {
        int n = 1 + ri(6), m = ri(10);
        vector<pal::Edge> e;
        for (int i = 0; i < m; ++i)
            e.push_back({ri(n), ri(n), ri(20) - 10});
        auto r = pal::kruskal(n, e);
        pal::Graph full(n);
        for (auto x : e) {
            full[x.u].push_back(x.v);
            full[x.v].push_back(x.u);
        }
        int comps = pal::scc(full).count;
        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << m); ++mask)
            if (__builtin_popcount((unsigned)mask) == n - comps) {
                pal::Graph sub(n);
                long long sum = 0;
                for (int i = 0; i < m; ++i)
                    if (mask >> i & 1) {
                        auto x = e[i];
                        sub[x.u].push_back(x.v);
                        sub[x.v].push_back(x.u);
                        sum += x.w;
                    }
                if (pal::scc(sub).count == comps)
                    best = min(best, sum);
            }
        check(r.weight == best);
        check(r.components == comps);
        check((int)r.edges.size() == n - comps);
    }
    // Euler: nezavisle podminky existence, potom kontrola spotrebovani multiset hran.
    for (int z = 0; z < 300; ++z) {
        int n = 1 + ri(8), m = ri(15);
        vector<pair<int, int>> e;
        pal::Graph g(n);
        vector<int> deg(n);
        map<pair<int, int>, int> counts;
        for (int i = 0; i < m; ++i) {
            int u = ri(n), v = ri(n);
            e.push_back({u, v});
            g[u].push_back(v);
            g[v].push_back(u);
            ++deg[u];
            ++deg[v];
            ++counts[minmax(u, v)];
        }
        int odd = 0, s = 0;
        for (int i = 0; i < n; ++i) {
            odd += deg[i] % 2;
            if (deg[i])
                s = i;
        }
        auto reach = pal::bfs(g, {s});
        bool connected = true;
        for (int i = 0; i < n; ++i)
            if (deg[i] && reach.d[i] == pal::INF)
                connected = false;
        auto p = pal::euler(n, e);
        check(bool(p) == (connected && (odd == 0 || odd == 2)));
        if (p) {
            check(p->size() == e.size() + 1);
            for (int i = 1; i < (int)p->size(); ++i)
                check(--counts[minmax((*p)[i - 1], (*p)[i])] >= 0);
            for (auto [x, c] : counts)
                check(c == 0);
        }
    }
    check(pal::euler(0, {})->empty());
    check(pal::scc({}).count == 0);
    // Stromy: permutace vsech vrcholu jako nezavisly presny oracle.
    for (int z = 0; z < 100; ++z) {
        int n = 1 + ri(7);
        pal::Graph a(n), b(n);
        for (int i = 1; i < n; ++i) {
            int x = ri(i), y = ri(i);
            a[i].push_back(x);
            a[x].push_back(i);
            b[i].push_back(y);
            b[y].push_back(i);
        }
        vector<vector<int>> ma(n, vector<int>(n)), mb = ma;
        for (int u = 0; u < n; ++u) {
            for (int v : a[u])
                ma[u][v] = 1;
            for (int v : b[u])
                mb[u][v] = 1;
        }
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        bool found = false;
        do {
            bool ok = true;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (ma[i][j] != mb[p[i]][p[j]])
                        ok = false;
            if (ok) {
                found = true;
                break;
            }
        } while (next_permutation(p.begin(), p.end()));
        check(pal::tree_isomorphic(a, b) == found);
    }
    // Presne/approx retezce proti naive oknum a vsem substringum.
    for (int z = 0; z < 500; ++z) {
        string t = word(ri(15)), p = word(ri(7));
        vector<int> hits, hm;
        int k = ri(5);
        for (int i = 0; i + (int)p.size() <= (int)t.size(); ++i) {
            string s = t.substr(i, p.size());
            if (s == p)
                hits.push_back(i);
            int d = 0;
            for (int j = 0; j < (int)p.size(); ++j)
                d += (s[j] != p[j]);
            if (d <= k)
                hm.push_back(i);
        }
        check(pal::kmp(t, p) == hits);
        check(pal::hamming_matches(t, p, k) == hm);
        for (bool replace : {false, true}) {
            auto r = pal::edit_row(p, t, false, replace);
            check(r.back() == edit_brute(p, t, replace));
            auto sub = pal::edit_row(p, t, true, replace);
            for (int j = 0; j <= (int)t.size(); ++j) {
                int best = 100000;
                for (int i = 0; i <= j; ++i)
                    best = min(best, edit_brute(p, t.substr(i, j - i), replace));
                check(sub[j] == best);
            }
        }
        pal::Aho a;
        vector<string> pats;
        for (int i = 0; i < 5; ++i) {
            pats.push_back(word(1 + ri(5)));
            a.add(pats.back(), i);
        }
        a.build();
        auto got = a.matches(t);
        vector<pair<int, int>> expected;
        for (int id = 0; id < 5; ++id)
            for (int i = 0; i + (int)pats[id].size() <= (int)t.size(); ++i)
                if (t.substr(i, pats[id].size()) == pats[id])
                    expected.push_back({i + (int)pats[id].size() - 1, id});
        sort(got.begin(), got.end());
        sort(expected.begin(), expected.end());
        check(got == expected);
    }
    // Automaty: jazyk produktu proti dvema oddelenym simulacim; NFA proti grafu pozice x stav.
    for (int z = 0; z < 100; ++z) {
        pal::DFA a, b;
        for (auto ptr : {&a, &b}) {
            int n = 1 + ri(4);
            ptr->go.assign(n, vector<int>(2));
            ptr->final.resize(n);
            for (int i = 0; i < n; ++i) {
                ptr->final[i] = ri(2);
                for (int c = 0; c < 2; ++c)
                    ptr->go[i][c] = ri(n + 1) - 1;
            }
        }
        pal::NFA nf;
        int n = 1 + ri(5);
        nf.go.assign(n, vector<vector<int>>(2));
        nf.eps.resize(n);
        nf.final.resize(n);
        for (int i = 0; i < n; ++i) {
            nf.final[i] = ri(2);
            for (int j = 0; j < n; ++j) {
                if (ri(5) == 0)
                    nf.eps[i].push_back(j);
                for (int c = 0; c < 2; ++c)
                    if (ri(5) == 0)
                        nf.go[i][c].push_back(j);
            }
        }
        auto sw = pal::shortest_word(a);
        optional<vector<int>> expected;
        for (int len = 0; len <= 5; ++len)
            for (int mask = 0; mask < (1 << len); ++mask) {
                vector<int> w;
                for (int i = len - 1; i >= 0; --i)
                    w.push_back((mask >> i) & 1);
                if (!expected && dfa_accept(a, w))
                    expected = w;
                check(pal::accepts(nf, w) == nfa_brute(nf, w));
            }
        check(sw == expected); // minimalni cesta DFA ma nejvyse n-1 hran
        for (char mode : {'&', '|', '-'}) {
            auto p = pal::product(a, b, mode);
            for (int len = 0; len <= 5; ++len)
                for (int mask = 0; mask < (1 << len); ++mask) {
                    vector<int> w;
                    for (int i = len - 1; i >= 0; --i)
                        w.push_back(mask >> i & 1);
                    bool x = dfa_accept(a, w), y = dfa_accept(b, w);
                    check(dfa_accept(p, w) == (mode == '&'   ? (x && y)
                                               : mode == '|' ? (x || y)
                                                             : (x && !y)));
                }
        }
    }
    // Rank/unrank proti skutecnemu lexikografickemu poradi, ne jen vzajemne inverzi.
    for (int n = 0; n <= 8; ++n) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        unsigned long long rank = 0;
        do {
            check(pal::perm_rank(p) == rank);
            check(pal::perm_unrank(n, rank) == p);
            ++rank;
        } while (next_permutation(p.begin(), p.end()));
        check(rank == pal::factorials(n).back());
    }
    for (int n = 0; n <= 12; ++n)
        for (int k = 0; k <= n; ++k) {
            vector<vector<int>> all;
            for (int mask = 0; mask < (1 << n); ++mask)
                if (__builtin_popcount((unsigned)mask) == k) {
                    vector<int> s;
                    for (int i = 0; i < n; ++i)
                        if (mask >> i & 1)
                            s.push_back(i);
                    all.push_back(s);
                }
            sort(all.begin(), all.end());
            check(all.size() == pal::choose(n, k));
            for (size_t r = 0; r < all.size(); ++r) {
                check(pal::subset_rank(n, all[r]) == r);
                check(pal::subset_unrank(n, k, r) == all[r]);
            }
        }
    for (uint64_t r = 0; r < 65536; ++r) {
        check(pal::gray_rank(pal::gray(r)) == r);
        if (r)
            check(__builtin_popcountll(pal::gray(r) ^ pal::gray(r - 1)) == 1);
    }
    vector<int> primes;
    for (int n = 2; n <= 10000; ++n) {
        bool prime = true;
        for (int d = 2; d <= n / d; ++d)
            if (n % d == 0)
                prime = false;
        if (prime)
            primes.push_back(n);
        auto f = pal::factor(n);
        uint64_t prod = 1;
        for (auto [p, k] : f) {
            for (int j = 0; j < k; ++j)
                prod *= p;
        }
        check(prod == (uint64_t)n);
    }
    check(primes == pal::sieve(10000));
    check(pal::sieve(0).empty());
    for (int z = 0; z < 500; ++z) {
        uint64_t a = ri(200), c = ri(200), m = 1 + ri(50);
        auto f = [&](uint64_t x) { return (a * x + c) % m; };
        map<uint64_t, int> at;
        uint64_t x = ri(m), seed = x;
        int steps = 0;
        while (!at.count(x)) {
            at[x] = steps++;
            x = f(x);
        }
        auto cyc = pal::cycle(seed, f);
        check(cyc.first == (uint64_t)at[x]);
        check(cyc.second == (uint64_t)(steps - at[x]));
        bool full = true;
        for (uint64_t s = 0; s < m; ++s) {
            set<uint64_t> seen;
            uint64_t y = s;
            while (!seen.count(y)) {
                seen.insert(y);
                y = f(y);
            }
            if (seen.size() != m || y != s)
                full = false;
        }
        check(pal::full_period_lcg(a, c, m) == full);
        uint64_t e = ri(30), r = 1 % m;
        for (uint64_t i = 0; i < e; ++i)
            r = r * a % m;
        check(pal::pow_mod(a, e, m) == r);
    }
    for (int p : pal::sieve(100))
        for (int a = 1; a < p; ++a) {
            int x = a % p, ord = 1;
            while (x != 1) {
                x = x * a % p;
                ++ord;
            }
            check(pal::prime_order(a, p) == (uint64_t)ord);
        }
    check(pal::mul_mod(UINT64_MAX - 1, UINT64_MAX - 1, UINT64_MAX) == 1);
    // Hloubka bez rekurze, vahy nad int, hranicni ranky.
    pal::Graph chain(100000);
    for (int i = 1; i < 100000; ++i)
        chain[i - 1].push_back(i);
    check(pal::scc(chain).count == 100000);
    check(pal::bfs(chain, {0}).d.back() == 99999);
    pal::WGraph big(3);
    big[0] = {{1, 3000000000LL}};
    big[1] = {{2, 3000000000LL}};
    check(pal::dijkstra(big, {0}).d[2] == 6000000000LL);
    check(pal::perm_rank(pal::perm_unrank(20, pal::factorials(20)[20] - 1)) ==
          pal::factorials(20)[20] - 1);
    auto last = pal::choose(60, 30) - 1;
    check(pal::subset_rank(60, pal::subset_unrank(60, 30, last)) == last);
    cout << "OK " << checks << " kontrol; seed 20261202\n";
}
