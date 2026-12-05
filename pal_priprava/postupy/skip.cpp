#include <bits/stdc++.h>
using namespace std;
// Skip list množina, vložení a hledání. Bez mazání a pořadových statistik.
class SkipList {
    static constexpr int UROVNI=32;
    struct Uzel { int klic; array<int,UROVNI> dalsi; explicit Uzel(int k):klic(k) { dalsi.fill(-1); } };
    vector<Uzel> uzly;
    mt19937 nahoda{123456}; // Pevné semínko pro opakovatelné příklady.
public:
    SkipList() { uzly.emplace_back(0); } // Hlavička nemá skutečný klíč.
    bool obsahuje(int x) const {
        int u=0;
        for (int h=UROVNI-1; h>=0; --h)
            while (uzly[u].dalsi[h] != -1 && uzly[uzly[u].dalsi[h]].klic < x) u=uzly[u].dalsi[h];
        u=uzly[u].dalsi[0]; return u != -1 && uzly[u].klic == x;
    }
    void vloz(int x) {
        array<int,UROVNI> predchozi;
        int u=0;
        for (int h=UROVNI-1; h>=0; --h) {
            while (uzly[u].dalsi[h] != -1 && uzly[uzly[u].dalsi[h]].klic < x) u=uzly[u].dalsi[h];
            predchozi[h]=u;
        }
        int dalsi=uzly[u].dalsi[0];
        if (dalsi != -1 && uzly[dalsi].klic == x) return;
        int vyska=1; while (vyska < UROVNI && (nahoda() & 1)) ++vyska;
        int novy=uzly.size(); uzly.emplace_back(x);
        for (int h=0; h<vyska; ++h) {
            uzly[novy].dalsi[h]=uzly[predchozi[h]].dalsi[h];
            uzly[predchozi[h]].dalsi[h]=novy;
        }
    }
};
int main() {
    SkipList seznam; for (int x : {5,2,8,2}) seznam.vloz(x);
    cout << seznam.obsahuje(2) << ' ' << seznam.obsahuje(3) << '\n'; // 1 0
    return 0;
}
