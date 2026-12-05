#include <bits/stdc++.h>
using namespace std;
// Nezkomprimovaná bitová trie pro uint32_t. Není to Patricia.
class BitovaTrie {
    struct Uzel { array<int,2> dite={-1,-1}; bool konec=false; };
    vector<Uzel> uzly{Uzel{}};
public:
    void vloz(uint32_t x) {
        int u=0;
        for (int bit=31; bit>=0; --bit) {
            int smer=(x >> bit) & 1U;
            if (uzly[u].dite[smer] == -1) {
                int novy=uzly.size(); uzly.push_back({}); uzly[u].dite[smer]=novy;
            }
            u=uzly[u].dite[smer];
        }
        uzly[u].konec=true;
    }
    bool obsahuje(uint32_t x) const {
        int u=0;
        for (int bit=31; bit>=0; --bit) {
            u=uzly[u].dite[(x >> bit) & 1U];
            if (u == -1) return false;
        }
        return uzly[u].konec;
    }
};
int main() {
    BitovaTrie trie; trie.vloz(5); trie.vloz(9);
    cout << trie.obsahuje(5) << ' ' << trie.obsahuje(7) << '\n'; // 1 0
    return 0;
}
