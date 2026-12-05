#include <bits/stdc++.h>
using namespace std;
// AVL množina: vložení a hledání, duplicity ignoruje. Mazání zde není.
class AVL {
    struct Uzel { int klic, levy=-1, pravy=-1, vyska=1; };
    vector<Uzel> uzly;
    int koren=-1;
    int vyska(int u) const { return u == -1 ? 0 : uzly[u].vyska; }
    void obnov(int u) { uzly[u].vyska=1+max(vyska(uzly[u].levy),vyska(uzly[u].pravy)); }
    int otocVpravo(int u) {
        int v=uzly[u].levy; uzly[u].levy=uzly[v].pravy; uzly[v].pravy=u;
        obnov(u); obnov(v); return v;
    }
    int otocVlevo(int u) {
        int v=uzly[u].pravy; uzly[u].pravy=uzly[v].levy; uzly[v].levy=u;
        obnov(u); obnov(v); return v;
    }
    int vlozDo(int u, int x) {
        if (u == -1) { uzly.push_back({x}); return int(uzly.size())-1; }
        if (x < uzly[u].klic) uzly[u].levy=vlozDo(uzly[u].levy,x);
        else if (x > uzly[u].klic) uzly[u].pravy=vlozDo(uzly[u].pravy,x);
        else return u;
        obnov(u);
        int rozdil=vyska(uzly[u].levy)-vyska(uzly[u].pravy);
        if (rozdil > 1) {
            if (x > uzly[uzly[u].levy].klic) uzly[u].levy=otocVlevo(uzly[u].levy);
            return otocVpravo(u);
        }
        if (rozdil < -1) {
            if (x < uzly[uzly[u].pravy].klic) uzly[u].pravy=otocVpravo(uzly[u].pravy);
            return otocVlevo(u);
        }
        return u;
    }
public:
    void vloz(int x) { koren=vlozDo(koren,x); }
    bool obsahuje(int x) const {
        int u=koren;
        while (u != -1) {
            if (x == uzly[u].klic) return true;
            u=x < uzly[u].klic ? uzly[u].levy : uzly[u].pravy;
        }
        return false;
    }
    int vyskaStromu() const { return vyska(koren); }
};
int main() {
    AVL strom;
    for (int x : {3,2,1}) strom.vloz(x); // Rotace napraví řetěz 3–2–1.
    cout << strom.obsahuje(2) << ' ' << strom.obsahuje(4) << ' ' << strom.vyskaStromu() << '\n'; // 1 0 2
    return 0;
}
