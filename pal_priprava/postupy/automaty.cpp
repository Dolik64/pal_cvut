#include <iostream>
#include <map>
#include <vector>

using namespace std;

// Znaky jsou indexy 0..sigma-1, razene podle pozadovane abecedy. -1 = chybejici prechod.
struct DFA {
    int start = 0;
    vector<vector<int>> go;
    vector<char> final;
};
struct NFA {
    int start = 0;
    vector<vector<vector<int>>> go;
    vector<vector<int>> eps;
    vector<char> final;
};
vector<char> closure(const NFA &a, vector<char> active) {
    vector<int> st;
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
bool accepts(const NFA &a, const vector<int> &word) {
    vector<char> active(a.go.size());
    active.at(a.start) = 1;
    active = closure(a, active);
    for (int c : word) {
        vector<char> next(a.go.size());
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
bool accepts(const DFA &a, const vector<int> &word) {
    int u = a.start;
    for (int c : word) {
        u = a.go[u][c];
        if (u == -1) return false;
    }
    return a.final[u];
}

// Každá dosažitelná množina aktivních stavů dostane číslo stavu DFA.
DFA determinize(const NFA &a) {
    int n = a.go.size();
    int sigma = a.go[a.start].size();
    vector<char> initial(n);
    initial[a.start] = 1;
    initial = closure(a, initial);

    DFA result;
    map<vector<char>, int> ids{{initial, 0}};
    vector<vector<char>> states{initial};
    for (size_t id = 0; id < states.size(); ++id) {
        // Kopie platí i po zvětšení vektoru states.
        auto active = states[id];
        bool accepting = false;
        for (int u = 0; u < n; ++u)
            if (active[u] && a.final[u]) accepting = true;
        result.final.push_back(accepting);
        result.go.emplace_back(sigma);
        for (int c = 0; c < sigma; ++c) {
            vector<char> next(n);
            for (int u = 0; u < n; ++u)
                if (active[u])
                    for (int v : a.go[u][c]) next[v] = 1;
            next = closure(a, next);
            auto [it, inserted] = ids.emplace(next, states.size());
            if (inserted) states.push_back(next);
            result.go[id][c] = it->second;
        }
    }
    return result;
}

int main() {
    // Vlastní načítání dosadíš podle zadání. Sloupce jsou a, b.
    NFA a;
    a.go.assign(3, vector<vector<int>>(2));
    a.eps.resize(3);
    a.final = {0, 0, 1};
    a.eps[0].push_back(1);
    a.go[1][0].push_back(1);
    a.go[1][1].push_back(2);
    vector<int> word{0, 1};  // ab
    cout << accepts(a, word) << '\n';
    DFA d = determinize(a);
    cout << accepts(d, word) << ' ' << accepts(d, {}) << '\n';
}
