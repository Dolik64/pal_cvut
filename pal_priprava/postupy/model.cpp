#include <bits/stdc++.h>
using namespace std;
struct Hrana { int kam; bool zavrena; };
using Graf = vector<vector<Hrana>>;
void pridejHranu(Graf& g, int odkud, int kam, bool zavrena, bool obousmerna) {
    g[odkud].push_back({kam, zavrena});
    if (obousmerna) g[kam].push_back({odkud, zavrena});
}
// Nejmenší počet hran, když smíme nejvýše jednou projít zavřenou hranu.
// Vrací -1, pokud cíl není dosažitelný. Všechny hrany stojí jeden krok.
int cestaSJedinouVyjimkou(const Graf& g, int start, int cil) {
    vector<array<int, 2>> vzd(g.size(), array<int, 2>{-1, -1});
    queue<pair<int,int>> fronta;
    vzd[start][0] = 0;
    fronta.push({start, 0});
    while (!fronta.empty()) {
        auto [v, pouzito] = fronta.front(); fronta.pop();
        if (v == cil) return vzd[v][pouzito];
        for (auto hrana : g[v]) {
            int novePouzito = pouzito + hrana.zavrena;
            if (novePouzito > 1 || vzd[hrana.kam][novePouzito] != -1) continue;
            vzd[hrana.kam][novePouzito] = vzd[v][pouzito] + 1;
            fronta.push({hrana.kam, novePouzito});
        }
    }
    return -1;
}
int main() {
    Graf g(3);
    // ZMĚŇ: načtení hran a start/cíl. Je-li vstup od 1, odečti 1.
    pridejHranu(g, 0, 1, true, false);
    pridejHranu(g, 1, 2, false, false);
    cout << cestaSJedinouVyjimkou(g, 0, 2) << '\n'; // 2
}
