#pragma once
#include <bits/stdc++.h>

namespace pal {
using ll = long long;

constexpr ll INF = std::numeric_limits<ll>::max() / 4;

// Seznamy sousedů: Graph g(n) vytvoří n vrcholů číslovaných od 0.
// Pro šipku u → v zapiš g[u].push_back(v). Pro obousměrnou hranu přidej i opačný směr.
using Graph = std::vector<std::vector<int>>;

// Vážený graf: g[u].push_back({v, cena}) uloží cíl a cenu hrany.
using WGraph = std::vector<std::vector<std::pair<int, ll>>>;

struct Paths {
    std::vector<ll> d;       // d[v] je vzdálenost nebo cena. INF znamená nedosažitelný vrchol.
    std::vector<int> parent; // Odkud jsme přišli. Start a nedosažitelný vrchol mají -1.
};

// BFS: chceš nejmenší počet kroků a každý přechod stojí jeden krok.
// Zavolej auto r = pal::bfs(g, {s}); nebo předej seznam několika startů.
// r.d[v] je vzdálenost od nejbližšího startu. Cestu vrátí restore_path(r, v).
// Prochází seznamy sousedů v čase O(n + m).
inline Paths bfs(const Graph &g, const std::vector<int> &sources) {
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    std::queue<int> q;
    for (int s : sources)
        if (r.d.at(s) == INF) {
            r.d[s] = 0;
            q.push(s);
        }
    // Fronta nejprve zpracuje vzdálenost 0, potom 1, potom 2 atd.
    // Vzdálenost nastavíme hned při vložení, aby se vrchol do fronty nedostal dvakrát.
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (r.d[v] == INF) {
                r.d[v] = r.d[u] + 1;
                r.parent[v] = u;
                q.push(v);
            }
    }
    return r;
}

// Dijkstra: chceš nejmenší součet nezáporných cen podél cesty.
// Připrav WGraph g(n), přidávej dvojice {cíl, cena} a volej pal::dijkstra(g, {s}).
// r.d[v] je cena, INF znamená nedosažitelnost. Skutečné konečné ceny musejí být pod INF.
// Pro záporné hrany použij jiný postup. Jestli všechny ceny jsou 0 nebo 1, stačí zero_one_bfs.
inline Paths dijkstra(const WGraph &g, const std::vector<int> &sources) {
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    using Item = std::pair<ll, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    for (auto &row : g)
        for (auto [v, w] : row)
            if (w < 0 || w >= INF)
                throw std::invalid_argument("vaha");
    for (int s : sources)
        if (r.d.at(s) == INF) {
            r.d[s] = 0;
            q.push({0, s});
        }
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        // Halda může obsahovat i starý záznam s vyšší cenou. Ten zahodíme.
        if (d != r.d[u])
            continue;
        for (auto [v, w] : g[u])
            if (d <= INF - w && d + w < r.d[v]) {
                r.d[v] = d + w;
                r.parent[v] = u;
                q.push({r.d[v], v});
            }
    }
    return r;
}

// Nejlevnější cesta, pokud hrany stojí pouze 0 nebo 1.
// Připrav WGraph stejně jako pro Dijkstru a zavolej pal::zero_one_bfs(g, start).
// Výsledek Paths čti stejně. Pro cenu 2 ani zápornou cenu tato funkce neplatí.
inline Paths zero_one_bfs(const WGraph &g, int s) {
    for (auto &row : g)
        for (auto [v, w] : row)
            if (w != 0 && w != 1)
                throw std::invalid_argument("vaha neni 0/1");
    Paths r{std::vector<ll>(g.size(), INF), std::vector<int>(g.size(), -1)};
    std::deque<std::pair<ll, int>> q;
    r.d.at(s) = 0;
    q.push_back({0, s});
    while (!q.empty()) {
        auto [d, u] = q.front();
        q.pop_front();
        if (d != r.d[u])
            continue;
        for (auto [v, w] : g[u])
            if (d + w < r.d[v]) {
                r.d[v] = d + w;
                r.parent[v] = u;
                // Nulový krok zachová současnou cenu. Jedničkový patří za levnější vrcholy.
                if (w == 0)
                    q.push_front({r.d[v], v});
                else
                    q.push_back({r.d[v], v});
            }
    }
    return r;
}

// Po bfs, dijkstra nebo zero_one_bfs zavolej pal::restore_path(r, cil).
// Vrátí seznam vrcholů od vybraného startu k cíli včetně. Prázdný seznam znamená nedosažitelnost.
// Vrací jednu nalezenou cestu. Při shodách nemusí mít nejmenší čísla vrcholů.
inline std::vector<int> restore_path(const Paths &r, int t) {
    if (r.d.at(t) == INF)
        return {};
    std::vector<int> p;
    for (int u = t; u != -1; u = r.parent[u])
        p.push_back(u);
    std::reverse(p.begin(), p.end());
    return p;
}

// Topologické pořadí: použij pro úlohy typu „A musí být hotové před B“
// nebo když chceš v orientovaném grafu počítat hodnoty od předchůdců k následníkům.
// Graph g(n); g[a].push_back(b); znamená, že A musí být před B. Nevkládej opačnou šipku.
// auto ord = pal::topological(g);
// if (!ord) { /* V závislostech je cyklus. */ }
// else { for (int u : *ord) { /* Zpracuj u, všichni potřební předchůdci už proběhli. */ } }
// Např. 0 → 2 a 1 → 2 znamená, že 2 je až za oběma. Pořadí 0 a 1 může být libovolné.
// Prázdný graf vrací existující prázdné pořadí. Čas a paměť navíc jsou O(n+m) a O(n).
inline std::optional<std::vector<int>> topological(const Graph &g) {
    // deg[v] počítá, kolik předchůdců v ještě čeká na zpracování.
    std::vector<int> deg(g.size()), ord;
    std::queue<int> q;
    for (auto &row : g)
        for (int v : row)
            ++deg[v];
    for (int u = 0; u < (int)g.size(); ++u)
        if (!deg[u])
            q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        // u už splnilo všechny závislosti. Jeho následníkům ubyde jedna povinnost.
        ord.push_back(u);
        for (int v : g[u])
            if (--deg[v] == 0)
                q.push(v);
    }
    // Pokud něco zbylo a žádný vrchol nemá splněné závislosti, zbylé hrany obsahují cyklus.
    if (ord.size() != g.size())
        return std::nullopt;
    return ord;
}

struct SCC {
    int count;           // Kolik skupin vzniklo.
    std::vector<int> id; // id[u] je číslo skupiny vrcholu u, od 0 do count-1.
    Graph dag;           // Hrany mezi skupinami. Stejné šipky jsou sloučené.
};

// SCC: seskup vrcholy orientovaného grafu tak, aby se v každé skupině dalo cestovat oběma směry.
// Zavolej auto r = pal::scc(g);. Vrcholy a, b jsou ve stejné skupině, když r.id[a] == r.id[b].
// r.dag je nový graf bez cyklů. Na něm můžeš použít topological(r.dag) a počítat mezi skupinami.
// Kosaraju používá dva grafové průchody s vlastním zásobníkem, takže zvládne i hluboký graf.
inline SCC scc(const Graph &g) {
    int n = g.size();
    Graph rev(n);
    for (int u = 0; u < n; ++u)
        for (int v : g[u])
            rev[v].push_back(u);
    // První průchod: vrchol zapisujeme až po dokončení všech jeho potomků.
    std::vector<char> seen(n);
    std::vector<int> order;
    for (int s = 0; s < n; ++s)
        if (!seen[s]) {
            std::vector<std::pair<int, size_t>> st{{s, 0}};
            seen[s] = 1;
            while (!st.empty()) {
                int u = st.back().first;
                size_t &i = st.back().second;
                if (i < g[u].size()) {
                    int v = g[u][i++];
                    if (!seen[v]) {
                        seen[v] = 1;
                        st.push_back({v, 0});
                    }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
    SCC r{0, std::vector<int>(n, -1), {}};
    // Druhý průchod: ber nejpozději dokončené vrcholy a jdi po obrácených šipkách.
    // Jedna dosud nepřiřazená záplava odpovídá jedné silné komponentě.
    std::reverse(order.begin(), order.end());
    for (int s : order)
        if (r.id[s] == -1) {
            std::vector<int> st{s};
            r.id[s] = r.count;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (int v : rev[u])
                    if (r.id[v] == -1) {
                        r.id[v] = r.count;
                        st.push_back(v);
                    }
            }
            ++r.count;
        }
    r.dag.resize(r.count);
    for (int u = 0; u < n; ++u)
        for (int v : g[u])
            if (r.id[u] != r.id[v])
                r.dag[r.id[u]].push_back(r.id[v]);
    // Sluč opakované šipky. Pokud potřebuješ počet původních hran, počítej je z g a r.id.
    for (auto &row : r.dag) {
        std::sort(row.begin(), row.end());
        row.erase(std::unique(row.begin(), row.end()), row.end());
    }
    return r;
}

// DSU drží skupiny prvků, které se postupně spojují, například při přidávání hran.
// pal::DSU d(n); založí n samostatných skupin. d.find(a)==d.find(b) testuje společnou skupinu.
// d.unite(a,b) skupiny spojí a vrací true právě tehdy, když byly různé.
struct DSU {
    std::vector<int> p, sz;

    explicit DSU(int n) : p(n), sz(n, 1) { std::iota(p.begin(), p.end(), 0); }

    // Najdi reprezentanta skupiny. Cestou zkracujeme odkazy pro další dotazy.
    int find(int x) {
        while (x != p[x]) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        // Připoj menší skupinu pod větší, aby se odkazy zbytečně neprohlubovaly.
        if (sz[a] < sz[b])
            std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

// Jedna neorientovaná hrana {odkud, kam, cena}. Pro Kruskala ji ulož jen jednou.
struct Edge {
    int u, v;
    ll w;
};

// Výsledek Kruskala. edges jsou indexy ve vstupním seznamu, nikoli dvojice vrcholů.
struct Forest {
    ll weight = 0;
    std::vector<int> edges;
    int components = 0;
};

// Kruskal: nejlevnější kostra neorientovaného grafu, například výběr kabelů.
// Zavolej auto r = pal::kruskal(n, hrany); pro vector<pal::Edge> a vrcholy 0..n-1.
// r.weight je součet cen vybraných hran. U neprázdného grafu r.components == 1 znamená kostru.
// Pokud zbylo více skupin, výsledkem je les. Záporné váhy jsou povolené, součet musí vejít do ll.
inline Forest kruskal(int n, const std::vector<Edge> &e) {
    DSU d(n);
    Forest r;
    r.components = n;
    std::vector<int> idx(e.size());
    std::iota(idx.begin(), idx.end(), 0);
    // Řadíme indexy podle ceny, aby výsledek odkazoval do původního vstupu.
    std::stable_sort(idx.begin(), idx.end(), [&](int a, int b) { return e[a].w < e[b].w; });
    // Ber nejlevnější hranu spojující různé skupiny. Uvnitř skupiny by vznikl cyklus.
    for (int i : idx)
        if (d.unite(e[i].u, e[i].v)) {
            r.weight += e[i].w;
            r.edges.push_back(i);
            --r.components;
        }
    return r;
}

// Eulerův tah: chceš projít každou hranu právě jednou. Vrchol smíš navštívit opakovaně.
// Zavolej auto tah = pal::euler(n, hrany);. Každou neorientovanou hranu vlož jednou jako {u,v}.
// Smyčky i paralelní hrany jsou povolené. Vrací posloupnost vrcholů nebo nullopt, když tah neexistuje.
// Bez hran vrací {0}, pokud n > 0. Pro n == 0 vrací platný prázdný tah.
inline std::optional<std::vector<int>> euler(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v] = edges[i];
        adj.at(u).push_back({v, i});
        adj.at(v).push_back({u, i});
    }
    if (n == 0)
        return std::vector<int>{};
    std::vector<int> odd;
    int s = 0;
    for (int u = 0; u < n; ++u) {
        if (!adj[u].empty())
            s = u;
        if (adj[u].size() % 2)
            odd.push_back(u);
    }
    // Dva liché stupně určují konce otevřeného tahu. Při nulovém počtu tah tvoří okruh.
    if (odd.size() != 0 && odd.size() != 2)
        return std::nullopt;
    if (!odd.empty())
        s = odd[0];
    std::vector<int> st{s}, answer, at(n);
    std::vector<char> used(edges.size());
    while (!st.empty()) {
        int u = st.back();
        while (at[u] < (int)adj[u].size() && used[adj[u][at[u]].second])
            ++at[u];
        // Když z u nezbývá volná hrana, připoj ho do výsledku odzadu.
        if (at[u] == (int)adj[u].size()) {
            answer.push_back(u);
            st.pop_back();
        } else {
            auto [v, id] = adj[u][at[u]++];
            used[id] = 1;
            st.push_back(v);
        }
    }
    // Pokud některá hrana leží v jiné součásti grafu, tímto průchodem jsme ji nenavštívili.
    if (answer.size() != edges.size() + 1)
        return std::nullopt;
    std::reverse(answer.begin(), answer.end());
    return answer;
}

} // namespace pal
