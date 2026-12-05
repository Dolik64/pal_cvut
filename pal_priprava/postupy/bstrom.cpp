#include <bits/stdc++.h>
using namespace std;
// B-strom minimálního stupně t >= 2. Vložení a hledání; bez mazání.
class BStrom {
    struct Uzel { bool list; vector<int> klice, deti; };
    vector<Uzel> uzly;
    int t, koren=0;
    int novy(bool list) { uzly.push_back({list,{},{}}); return int(uzly.size())-1; }
    void rozdel(int rodic, int pozice) {
        int levy=uzly[rodic].deti[pozice];
        int median=uzly[levy].klice[t-1];
        int pravy=novy(uzly[levy].list);
        uzly[pravy].klice.assign(uzly[levy].klice.begin()+t,uzly[levy].klice.end());
        uzly[levy].klice.resize(t-1);
        if (!uzly[levy].list) {
            uzly[pravy].deti.assign(uzly[levy].deti.begin()+t,uzly[levy].deti.end());
            uzly[levy].deti.resize(t);
        }
        uzly[rodic].klice.insert(uzly[rodic].klice.begin()+pozice,median);
        uzly[rodic].deti.insert(uzly[rodic].deti.begin()+pozice+1,pravy);
    }
public:
    explicit BStrom(int stupen):t(stupen) { if(t<2) throw invalid_argument("t >= 2"); novy(true); }
    bool obsahuje(int x) const {
        int u=koren;
        while (true) {
            auto it=lower_bound(uzly[u].klice.begin(),uzly[u].klice.end(),x);
            int i=it-uzly[u].klice.begin();
            if (it != uzly[u].klice.end() && *it == x) return true;
            if (uzly[u].list) return false;
            u=uzly[u].deti[i];
        }
    }
    void vloz(int x) {
        if (obsahuje(x)) return;
        if (int(uzly[koren].klice.size()) == 2LL*t-1) {
            int stary=koren; koren=novy(false); uzly[koren].deti.push_back(stary); rozdel(koren,0);
        }
        int u=koren;
        while (!uzly[u].list) {
            int i=lower_bound(uzly[u].klice.begin(),uzly[u].klice.end(),x)-uzly[u].klice.begin();
            if (int(uzly[uzly[u].deti[i]].klice.size()) == 2LL*t-1) {
                rozdel(u,i);
                if (x > uzly[u].klice[i]) ++i;
            }
            u=uzly[u].deti[i];
        }
        uzly[u].klice.insert(lower_bound(uzly[u].klice.begin(),uzly[u].klice.end(),x),x);
    }
};
int main() {
    BStrom strom(2); // t=2 znamená nejvýše 3 klíče a 4 děti v uzlu.
    for (int x : {8,3,1,6,9,2,7,5,4}) strom.vloz(x);
    cout << strom.obsahuje(6) << ' ' << strom.obsahuje(10) << '\n'; // 1 0
    return 0;
}
