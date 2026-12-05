#include <bits/stdc++.h>
using namespace std;
// Splay množina, nikoli red-black strom. Vložení a hledání; bez mazání.
class Splay {
    struct Uzel { int klic, rodic=-1; array<int,2> dite={-1,-1}; };
    vector<Uzel> uzly;
    int koren=-1;
    void otoc(int x) {
        int p=uzly[x].rodic, g=uzly[p].rodic;
        int smer=(uzly[p].dite[1] == x), prostredni=uzly[x].dite[1-smer];
        if (g == -1) koren=x;
        else uzly[g].dite[uzly[g].dite[1] == p]=x;
        uzly[x].rodic=g;
        uzly[p].dite[smer]=prostredni;
        if (prostredni != -1) uzly[prostredni].rodic=p;
        uzly[x].dite[1-smer]=p; uzly[p].rodic=x;
    }
    void nahoru(int x) {
        while (uzly[x].rodic != -1) {
            int p=uzly[x].rodic, g=uzly[p].rodic;
            if (g != -1) {
                bool stejny=(uzly[p].dite[1] == x) == (uzly[g].dite[1] == p);
                otoc(stejny ? p : x); // Zig-zig, nebo zig-zag.
            }
            otoc(x);
        }
    }
public:
    bool obsahuje(int x) {
        int u=koren, posledni=-1;
        while (u != -1) {
            posledni=u;
            if (uzly[u].klic == x) { nahoru(u); return true; }
            u=uzly[u].dite[x > uzly[u].klic];
        }
        if (posledni != -1) nahoru(posledni);
        return false;
    }
    void vloz(int x) {
        if (koren == -1) { uzly.push_back({x}); koren=0; return; }
        int u=koren;
        while (true) {
            if (x == uzly[u].klic) { nahoru(u); return; }
            int smer=x > uzly[u].klic;
            if (uzly[u].dite[smer] == -1) {
                int novy=uzly.size(); uzly.push_back({x,u}); uzly[u].dite[smer]=novy;
                nahoru(novy); return;
            }
            u=uzly[u].dite[smer];
        }
    }
    optional<int> klicKorene() const {
        if (koren == -1) return nullopt;
        return uzly[koren].klic;
    }
};
int main() {
    Splay strom; for (int x : {3,1,7}) strom.vloz(x);
    cout << strom.obsahuje(1) << ' ' << *strom.klicKorene() << '\n'; // 1 1
    return 0;
}
