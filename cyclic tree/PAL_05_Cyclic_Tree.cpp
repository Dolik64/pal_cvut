#include <algorithm>
#include <iostream>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;
using Graph = vector<vector<int>>;
using Event = pair<int, int>; // (hloubka spolecneho predka, vzdalenost po cyklu)

/*
 PAL - ISOMORPHISM OF TREES WITH A CYCLE
 N vrcholu, M neorientovanych hran, dva izomorfni grafy.
 Delka pricneho cyklu K = M - N + 1.

 1. Odstranovani listu -> 2-core.
 2. Najdeme pricny cyklus (ne libovolny cyklus!).
 3. Odstranime jeho hrany -> puvodni strom.
 4. Zvolime invariantni koren: stred podstromu spojujiciho K.
 5. Kanonicke typy podstromu a informace o hierarchii vrcholu K.
 6. KMP najde vsechna platna otoceni i obraceni poradi cyklu.

 Vsechny rucni cykly pouzivaji do-while. Pred prazdnou kolekci
 je vzdy kontrola, protoze telo cyklu by se jinak provedlo jednou.
 Nepouzivame rekurzi nad grafem (N muze byt 250 000).
*/

Graph read_graph(int n, int m) {
    Graph adj(n);
    int i = 0;
    if (m > 0) do {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    } while (++i < m);
    return adj;
}

// 2-core: maximalni podgraf, ve kterem maji vsechny vrcholy stupen >= 2.
vector<char> get_core(const Graph& adj) {
    int n = (int)adj.size();
    vector<int> degree(n), q;
    vector<char> alive(n, true);
    int u = 0;
    if (n > 0) do {
        degree[u] = (int)adj[u].size();
        if (degree[u] <= 1) q.push_back(u);
    } while (++u < n);

    size_t head = 0;
    if (!q.empty()) do {
        u = q[head++];
        alive[u] = false;
        size_t j = 0;
        if (!adj[u].empty()) do {
            int v = adj[u][j];
            if (alive[v] && --degree[v] == 1) q.push_back(v);
        } while (++j < adj[u].size());
    } while (head < q.size());
    return alive;
}

// Overi, zda oznacene vrcholy skutecne tvori pricny cyklus.
// Soucasne vrati jeho poradi od nejmensiho vrcholu.
bool valid_cycle(const Graph& adj, const vector<char>& mark, int k,
                 vector<int>& cycle) {
    int n = (int)adj.size(), start = -1, u = 0, count = 0;
    if (n > 0) do {
        if (!mark[u]) continue;
        if (start == -1) start = u;
        ++count;
        int inside = 0;
        size_t j = 0;
        if (!adj[u].empty()) do {
            inside += mark[adj[u][j]];
        } while (++j < adj[u].size());
        // Dve hrany cyklu, nejmene dve hrany puvodniho stromu.
        if (inside != 2 || adj[u].size() < 4) return false;
    } while (++u < n);
    if (count != k || start == -1) return false;

    cycle.clear();
    int prev = -1;
    u = start;
    do {
        cycle.push_back(u);
        int next = -1;
        size_t j = 0;
        do {
            int v = adj[u][j];
            if (mark[v] && v != prev) { next = v; break; }
        } while (++j < adj[u].size());
        if (next == -1) return false;
        prev = u;
        u = next;
    } while (u != start && (int)cycle.size() <= k);
    if (u != start || (int)cycle.size() != k) return false;

    // Po odstraneni vrcholu K musi existovat jedna centralni komponenta
    // pripojena ke vsem k vrcholum K. Ostatni komponenty jsou vetve
    // pripojene jedinou hranou pod nekterym vrcholem K.
    // V centralni komponente muze byt nejvyse jeden puvodni list:
    // pokud existuje, lze ho zvolit za koren puvodniho stromu.
    vector<char> seen(n, false), touched(n, false);
    vector<int> q, boundary;
    int central = 0;
    int root = 0;
    do {
        if (mark[root] || seen[root]) continue;
        q.clear(); boundary.clear();
        q.push_back(root); seen[root] = true;
        int leaves = 0;
        size_t head = 0;
        do {
            u = q[head++];
            if (adj[u].size() == 1) ++leaves;
            size_t j = 0;
            if (!adj[u].empty()) do {
                int v = adj[u][j];
                if (mark[v]) boundary.push_back(v);
                else if (!seen[v]) { seen[v] = true; q.push_back(v); }
            } while (++j < adj[u].size());
        } while (head < q.size());
        if ((int)boundary.size() == k) {
            if (++central != 1 || leaves > 1) return false;
            size_t j = 0;
            do {
                int v = boundary[j];
                if (touched[v]) return false;
                touched[v] = true;
            } while (++j < boundary.size());
        } else if (boundary.size() != 1) return false;
    } while (++root < n);
    return central == 1;
}

vector<vector<int>> find_cycles(const Graph& adj, const vector<char>& core, int k) {
    int n = (int)adj.size();
    vector<char> mark(n, false);
    vector<int> candidates, cycle;
    vector<vector<int>> result;
    int u = 0;
    do {
        if (!core[u]) continue;
        size_t j = 0;
        if (!adj[u].empty()) do {
            if (!core[adj[u][j]]) {
                mark[u] = true;
                candidates.push_back(u);
                break;
            }
        } while (++j < adj[u].size());
    } while (++u < n);

    // Kazdy vrchol K ma vetev smerem dolu mimo 2-core.
    // Navic muze byt jeden vrchol, kde je pripojena cesta ke koreni.
    if ((int)candidates.size() == k) {
        if (valid_cycle(adj, mark, k, cycle)) result.push_back(cycle);
    } else if ((int)candidates.size() == k + 1) {
        // Pokud ma kandidat jiny vnitrni stupen nez 2, musi byt
        // odstranen on, nebo (pri stupni 3) nektery z jeho sousedu.
        // Tim omezime pocet pokusu nejvyse na ctyri.
        vector<int> possible;
        size_t i = 0;
        do {
            u = candidates[i];
            vector<int> neighbors;
            size_t j = 0;
            if (!adj[u].empty()) do {
                int v = adj[u][j];
                if (mark[v]) neighbors.push_back(v);
            } while (++j < adj[u].size());
            if (neighbors.size() != 2) {
                possible.push_back(u);
                if (neighbors.size() == 3)
                    possible.insert(possible.end(), neighbors.begin(), neighbors.end());
                break;
            }
        } while (++i < candidates.size());
        i = 0;
        if (!possible.empty()) do {
            u = possible[i];
            mark[u] = false;
            if (valid_cycle(adj, mark, k, cycle)) result.push_back(cycle);
            mark[u] = true;
        } while (++i < possible.size());
    }
    if (result.empty()) throw runtime_error("Pricny cyklus nenalezen");
    return result;
}

// BFS v minimalnim podstromu spojujicim vrcholy cyklu (2-core bez hran K).
// Posledni vrchol ve fronte je nejvzdalenejsi.
int farthest(const Graph& tree, const vector<char>& core, int start,
             vector<int>& parent) {
    parent.assign(tree.size(), -1);
    vector<int> q{start};
    parent[start] = start;
    size_t head = 0;
    do {
        int u = q[head++];
        size_t j = 0;
        if (!tree[u].empty()) do {
            int v = tree[u][j];
            if (core[v] && parent[v] == -1) {
                parent[v] = u;
                q.push_back(v);
            }
        } while (++j < tree[u].size());
    } while (head < q.size());
    return q.back();
}

// Stred stromu je invariantni pri izomorfismu. Dva stredy nahradime
// jednim virtualnim korenem mezi nimi, aby obe strany byly rovnocenne.
int center_root(Graph& tree, const vector<char>& core, int start) {
    vector<int> parent, path;
    int a = farthest(tree, core, start, parent);
    int b = farthest(tree, core, a, parent);
    int u = b;
    do {
        path.push_back(u);
        if (u == a) break;
        u = parent[u];
    } while (true);
    size_t len = path.size();
    if (len % 2 == 1) return path[len / 2];

    int x = path[len / 2 - 1], y = path[len / 2];
    int root = (int)tree.size();
    tree[x].erase(find(tree[x].begin(), tree[x].end(), y));
    tree[y].erase(find(tree[y].begin(), tree[y].end(), x));
    tree[x].push_back(root);
    tree[y].push_back(root);
    tree.push_back({x, y});
    return root;
}

// Internovani: stejny klic dostane vzdy stejne cislo.
// std::map porovnava skutecne hodnoty, nejde o pravdepodobnostni hash.
template<class Key>
int intern(map<Key, int>& ids, const Key& key) {
    auto it = ids.find(key);
    if (it != ids.end()) return it->second;
    int id = (int)ids.size() + 1;
    ids.emplace(key, id);
    return id;
}

struct Dictionaries {
    map<vector<int>, int> subtree;
    map<pair<int, int>, int> path;
    map<vector<int>, int> token;
};

struct Signature {
    vector<int> cycle;  // identifikatory vrcholu v poradi po cyklu
    vector<int> forward, backward;
};

// Udalost: i -> j jsou cyklicky po sobe jdouci listy daneho podstromu,
// ale lezi v ruznych detech jeho korene. Ukladame hloubku a kruhovou mezeru.
void add_event(vector<vector<Event>>& events, int i, int j, int depth, int k) {
    int gap = (j - i + k) % k;
    if (gap > 0) events[i].emplace_back(depth, gap);
}

vector<int> make_tokens(vector<vector<Event>>& events, const vector<int>& paths,
                        Dictionaries& dict) {
    int k = (int)paths.size();
    vector<int> result(k), key;
    int i = 0;
    do {
        auto& e = events[i];
        sort(e.begin(), e.end());
        key.clear();
        key.push_back(paths[i]);
        size_t j = 0;
        if (!e.empty()) do {
            key.push_back(e[j].first);
            key.push_back(e[j].second);
        } while (++j < e.size());
        result[i] = intern(dict.token, key);
    } while (++i < k);
    return result;
}

Signature make_signature(Graph tree, const vector<char>& core,
                         const vector<int>& cycle, Dictionaries& dict, bool need_reverse) {
    // 1. Odstranime hrany jiz nalezeneho pricneho cyklu.
    int k = (int)cycle.size();
    int n = (int)tree.size();
    vector<int> pos(n, -1);
    int i = 0;
    do { pos[cycle[i]] = i; } while (++i < k);
    i = 0;
    do {
        int u = cycle[i];
        auto& neighbors = tree[u];
        neighbors.erase(remove_if(neighbors.begin(), neighbors.end(),
            [&](int v) { return pos[v] != -1; }), neighbors.end());
    } while (++i < k);

    // 2. Zakorenime strom invariantnim zpusobem, nikoli podle ID vrcholu.
    int root = center_root(tree, core, cycle[0]);
    n = (int)tree.size();
    pos.resize(n, -1);
    vector<int> parent(n, -1), depth(n), order, stack{root};
    parent[root] = root;
    do {
        int u = stack.back(); stack.pop_back();
        order.push_back(u);
        size_t j = 0;
        if (!tree[u].empty()) do {
            int v = tree[u][j];
            if (parent[v] != -1) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
        } while (++j < tree[u].size());
    } while (!stack.empty());
    if ((int)order.size() != n) throw runtime_error("Graf po odstraneni K neni strom");

    // 3. Zpracovani zdola nahoru: kanonicke typy podstromu (AHU).
    // Dva vrcholy maji stejny typ, pokud maji stejny priznak K a stejny
    // multiset typu deti. Serazeni odstrani zavislost na poradi hran.
    vector<int> type(n), path_id(n), paths(k), key;
    vector<unique_ptr<set<int>>> bags(n);
    vector<int> owner(k, -1), moved;
    vector<vector<Event>> events(k);
    int oi = n;
    do {
        int u = order[--oi];
        key.clear();
        key.push_back(pos[u] == -1 ? 0 : 1);
        int heavy = -1;
        size_t j = 0;
        if (!tree[u].empty()) do {
            int v = tree[u][j];
            if (parent[u] == v) continue;
            key.push_back(type[v]);
            if (bags[v] && (heavy == -1 || bags[v]->size() > bags[heavy]->size()))
                heavy = v;
        } while (++j < tree[u].size());
        sort(key.begin() + 1, key.end());
        type[u] = intern(dict.subtree, key);

        // 4. Hierarchie oznacenych vrcholu K.
        // bags[u] obsahuje jejich pozice na cyklu v podstromu u.
        // K jsou listy minimalniho spojujiciho podstromu, takze
        // pod oznacenym vrcholem uz neni jiny oznaceny vrchol.
        if (pos[u] != -1) {
            bags[u] = make_unique<set<int>>();
            bags[u]->insert(pos[u]);
            continue;
        }
        if (heavy == -1) continue; // Zadny oznaceny vrchol v podstromu.
        bags[u] = move(bags[heavy]);
        auto& big = *bags[u];
        moved.clear();

        // Small-to-large: mensi mnoziny presouvame do nejvetsi.
        // owner docasne rika, z ktereho maleho ditete pozice pochazi.
        j = 0;
        if (!tree[u].empty()) do {
            int v = tree[u][j];
            if (v == parent[u] || !bags[v]) continue;
            auto it = bags[v]->begin();
            if (it != bags[v]->end()) do {
                int p = *it;
                owner[p] = v;
                moved.push_back(p);
            } while (++it != bags[v]->end());
            big.merge(*bags[v]);
            bags[v].reset();
        } while (++j < tree[u].size());

        // Vsechny prechody mezi ruznymi detmi maji alespon jeden
        // konec v male mnozine. Velkou mnozinu nemusime celou prochazet.
        size_t z = 0;
        if (!moved.empty()) do {
            int p = moved[z];
            auto it = big.find(p);
            auto after = next(it);
            if (after == big.end()) after = big.begin();
            auto before = (it == big.begin() ? prev(big.end()) : prev(it));
            if (owner[p] != owner[*after]) add_event(events, p, *after, depth[u], k);
            // Pokud predchudce patri do jine male mnoziny, jeho vlastni
            // iterace tuto udalost uz zaznamena. Pridame pouze z velke.
            if (owner[*before] == -1) add_event(events, *before, p, depth[u], k);
        } while (++z < moved.size());
        z = 0;
        if (!moved.empty()) do { owner[moved[z]] = -1; } while (++z < moved.size());
    } while (oi > 0);
    bags[root].reset();

    // 5. Cesta od korene ke kazdemu vrcholu K: kod typu vsech predku.
    // Zachycuje i uzly s jedinym oznacenym potomkem a bocni vetve.
    oi = 0;
    do {
        int u = order[oi];
        int prefix = (u == root ? 0 : path_id[parent[u]]);
        path_id[u] = intern(dict.path, make_pair(prefix, type[u]));
        if (pos[u] != -1) paths[pos[u]] = path_id[u];
    } while (++oi < n);

    Signature sig;
    sig.cycle = cycle;
    sig.forward = make_tokens(events, paths, dict);
    if (need_reverse) {
        // Obraceni poradi: pozice i -> (k-i)%k. Udalost i->j
        // se obrati na j'->i', kruhova mezera zustane stejna.
        vector<vector<Event>> reversed(k);
        vector<int> reversed_paths(k);
        i = 0;
        do {
            reversed_paths[(k - i) % k] = paths[i];
            size_t j = 0;
            if (!events[i].empty()) do {
                auto [d, gap] = events[i][j];
                int end = (i + gap) % k;
                reversed[(k - end) % k].emplace_back(d, gap);
            } while (++j < events[i].size());
        } while (++i < k);
        sig.backward = make_tokens(reversed, reversed_paths, dict);
    }
    return sig;
}

// 6. KMP: najde vsechny vyskytove pozice vzoru v kruhove posloupnosti.
// Misto skutecneho zdvojeni textu pouzijeme index i % k.
vector<int> cyclic_matches(const vector<int>& pattern, const vector<int>& text) {
    int k = (int)pattern.size();
    vector<int> pi(k), matches;
    int i = 1, j = 0;
    if (k > 1) do {
        j = pi[i - 1];
        if (j > 0 && pattern[i] != pattern[j]) do {
            j = pi[j - 1];
        } while (j > 0 && pattern[i] != pattern[j]);
        if (pattern[i] == pattern[j]) ++j;
        pi[i] = j;
    } while (++i < k);
    i = 0; j = 0;
    do {
        int x = text[i % k];
        if (j > 0 && x != pattern[j]) do {
            j = pi[j - 1];
        } while (j > 0 && x != pattern[j]);
        if (x == pattern[j]) ++j;
        if (j == k) {
            matches.push_back(i - k + 1);
            j = pi[j - 1];
        }
    } while (++i < 2 * k - 1);
    return matches;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    int tree_edges = n - 1;
    int k = m - tree_edges;

    // Sdilene slovniky jsou nezbytne: stejne struktury v G1 a G2
    // musi dostat stejne kanonicke identifikatory.
    Dictionaries dict;
    Graph adj1 = read_graph(n, m);
    auto core1 = get_core(adj1);
    auto cycles1 = find_cycles(adj1, core1, k);
    // Zadani garantuje jediny pricny cyklus. Pokud doslovna definice
    // pripusti vice cyklu, volime ten obsahujici nejmensi vrchol G1.
    auto chosen = min_element(cycles1.begin(), cycles1.end(),
        [](const auto& a, const auto& b) { return a.front() < b.front(); });
    Signature g1 = make_signature(move(adj1), core1, *chosen, dict, false);

    Graph adj2 = read_graph(n, m);
    auto core2 = get_core(adj2);
    auto cycles2 = find_cycles(adj2, core2, k);
    int smallest = g1.cycle[0];
    int answer = n;
    size_t ci = 0;
    do {
        // Pri jedinem cyklu neni nutne kopirovat cely graf.
        Graph tree = (ci + 1 == cycles2.size() ? move(adj2) : adj2);
        Signature g2 = make_signature(move(tree), core2, cycles2[ci], dict, true);
        auto matches = cyclic_matches(g1.forward, g2.forward);
        size_t i = 0;
        if (!matches.empty()) do {
            answer = min(answer, g2.cycle[matches[i]]);
        } while (++i < matches.size());
        matches = cyclic_matches(g1.forward, g2.backward);
        i = 0;
        if (!matches.empty()) do {
            answer = min(answer, g2.cycle[(k - matches[i]) % k]);
        } while (++i < matches.size());
    } while (++ci < cycles2.size());

    if (answer == n) throw runtime_error("Nenalezen izomorfismus se zachovanim K");
    cout << smallest << ' ' << answer << '\n';
    return 0;
}

/*
======================================================================
 PROC POROVNAVANI SIGNATUR FUNGUJE?
======================================================================

 Pri izomorfismu se zachova koren, hloubky a kanonicke typy podstromu.
 Na cyklu lze zmenit pouze pocatecni pozici a smer obchazeni.

 Pro kazdy vnitrni vrchol u minimalniho podstromu oznacenych vrcholu:
   - uvazuj jeho oznacene potomky v kruhovem poradi;
   - spoj dva sousedni prvky tohoto poradi, pokud jsou z ruznych deti;
   - takove spojeni ma hodnotu depth[u] (hloubka jejich LCA).

 Dohromady se spojeni z hloubky d a vetsich hloubek presne seskupi
 do podstromu na urovni d: uvnitr ditete jsou potomci spojeni rekurzivne,
 a prechody mezi detmi spoji vsechny deti. Zadna hrana s hodnotou >= d
 nemuze spojit dva ruzne podstromy na urovni d.

 Proto tyto udalosti rekonstruuji hierarchii oznacenych vrcholu.
 Kod cesty od korene navic zachycuje delku vetvi, unarni vrcholy
 a vsechny typy neoznacenych bocnich podstromu.
 Shodna signatura tedy znamena, ze dane prirazeni cyklu lze rozsirit
 na izomorfismus celeho stromu, a tim i puvodniho grafu.

 Small-to-large: kazda pozice se pri presunu dostane do mnoziny,
 ktera je alespon dvakrat vetsi. Presune se nejvyse O(log K)-krat.
 Kazdy presun a vyhledani sousedu v std::set stoji O(log K).

 Cas: O(N log N + M + K log^2 K).
 Pamet: O(N + M + K log K).
 K = M - N + 1, delka pricneho cyklu.
 KMP samotne pracuje v O(K).

 Poznamka k jednoznacnosti: zadani tvrdi, ze pricny cyklus je jediny.
 Pokud by doslovna definice pripustila vice cyklu, program zvoli
 nejmensi vrchol mezi nimi v G1 a nejmensi obraz pres vsechny platne
 cykly v G2. To je rozsireni mimo deklarovanou garanci zadani.
======================================================================
*/
