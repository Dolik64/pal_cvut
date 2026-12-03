#include <algorithm>
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>

using namespace std;

struct Dalnice {
    int a, b, cena;
    int vrstva = 0;
};

class Komponenty {
    vector<int> rodic, velikost;

public:
    explicit Komponenty(int n) : rodic(n), velikost(n, 1) {
        iota(rodic.begin(), rodic.end(), 0);
    }

    int najdi(int vrchol) {
        while (rodic[vrchol] != vrchol) {
            rodic[vrchol] = rodic[rodic[vrchol]];
            vrchol = rodic[vrchol];
        }
        return vrchol;
    }

    bool spoj(int a, int b) {
        a = najdi(a);
        b = najdi(b);
        if (a == b) return false;
        // Menší skupinu připoj pod větší. Kořen pak nehledáme po dlouhém řetězu.
        if (velikost[a] < velikost[b]) swap(a, b);
        rodic[b] = a;
        velikost[a] += velikost[b];
        return true;
    }
};

vector<int> zjistiVrstvy(const vector<vector<int>>& sousede, int hlavni) {
    const int n = static_cast<int>(sousede.size());
    vector<int> vrstva(n, -1), fronta;
    fronta.reserve(n);
    vrstva[hlavni] = 0;
    fronta.push_back(hlavni);

    // Ve frontě jsou nejprve města s menší vzdáleností. První návštěva
    // města proto dává minimální počet dálnic, bez ohledu na cenu.
    for (size_t pozice = 0; pozice < fronta.size(); ++pozice) {
        const int mesto = fronta[pozice];
        for (int dalsi : sousede[mesto]) {
            if (vrstva[dalsi] != -1) continue;
            vrstva[dalsi] = vrstva[mesto] + 1;
            fronta.push_back(dalsi);
        }
    }
    return vrstva;
}

long long cenaLaseroveSite(vector<Dalnice>& dalnice, const vector<int>& vrstva) {
    // Vrstva dálnice je vzdálenost jejího vzdálenějšího konce od hlavního města.
    for (Dalnice& hrana : dalnice) {
        hrana.vrstva = max(vrstva[hrana.a], vrstva[hrana.b]);
    }
    sort(dalnice.begin(), dalnice.end(), [](const Dalnice& leva, const Dalnice& prava) {
        return tie(leva.vrstva, leva.cena) < tie(prava.vrstva, prava.cena);
    });

    // Kruskal dokončí každou vrstvu před zahájením další. Uvnitř vrstvy
    // smí použít levné propojení mezi dvěma městy se stejnou vzdáleností.
    const int n = static_cast<int>(vrstva.size());
    Komponenty komponenty(n);
    long long celkem = 0;
    int vybrano = 0;
    for (const Dalnice& hrana : dalnice) {
        if (!komponenty.spoj(hrana.a, hrana.b)) continue;
        celkem += hrana.cena; // Vrstvu používáme jen k řazení, k ceně ji nepřičítáme.
        if (++vybrano == n - 1) break;
    }
    return celkem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, hlavni;
    if (!(cin >> n >> m >> hlavni)) return 0;

    vector<Dalnice> dalnice(m);
    vector<int> vrstva;
    {
        vector<vector<int>> sousede(n);
        for (Dalnice& hrana : dalnice) {
            cin >> hrana.a >> hrana.b >> hrana.cena;
            sousede[hrana.a].push_back(hrana.b);
            sousede[hrana.b].push_back(hrana.a);
        }
        vrstva = zjistiVrstvy(sousede, hlavni);
    } // Po BFS už seznamy sousedů nepotřebujeme.
    cout << cenaLaseroveSite(dalnice, vrstva) << '\n';
}
