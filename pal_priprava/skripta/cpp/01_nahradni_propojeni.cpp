#include <algorithm>
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>

using namespace std;

struct Hrana {
    int a, b;
    long long cena;
};

// DSU si pamatuje, které budovy už jsou propojené.
class Komponenty {
    vector<int> rodic, velikost;

public:
    explicit Komponenty(int n) : rodic(n), velikost(n, 1) {
        iota(rodic.begin(), rodic.end(), 0);
    }

    int najdi(int vrchol) {
        while (rodic[vrchol] != vrchol) {
            // Zkrať cestu ke zástupci, aby příští hledání bylo rychlejší.
            rodic[vrchol] = rodic[rodic[vrchol]];
            vrchol = rodic[vrchol];
        }
        return vrchol;
    }

    bool spoj(int a, int b) {
        a = najdi(a);
        b = najdi(b);
        if (a == b) return false; // Tato hrana by vytvořila cyklus.
        if (velikost[a] < velikost[b]) swap(a, b);
        rodic[b] = a;
        velikost[a] += velikost[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long dolni, horni;
    if (!(cin >> n >> m >> dolni >> horni)) return 0;

    vector<Hrana> hrany(m);
    for (Hrana& hrana : hrany) {
        cin >> hrana.a >> hrana.b >> hrana.cena;
        // U neorientované hrany píšeme menší číslo budovy první.
        if (hrana.a > hrana.b) swap(hrana.a, hrana.b);
    }

    sort(hrany.begin(), hrany.end(), [](const Hrana& leva, const Hrana& prava) {
        return leva.cena < prava.cena;
    });

    Komponenty puvodni(n), bezPoruchove(n);
    long long cenaKostry = 0;
    int poruchova = -1;
    int pridano = 0;
    for (int i = 0; i < m && pridano < n - 1; ++i) {
        const Hrana& hrana = hrany[i];
        if (!puvodni.spoj(hrana.a, hrana.b)) continue;
        cenaKostry += hrana.cena;
        ++pridano;

        // První vybraná hrana je nejlevnější. V druhém DSU ji vynecháme,
        // ostatní hrany původní kostry do něj přidáme.
        if (poruchova == -1) poruchova = i;
        else bezPoruchove.spoj(hrana.a, hrana.b);
    }

    vector<Hrana> nahrady;
    for (int i = 0; i < m; ++i) {
        if (i == poruchova) continue;
        const Hrana& hrana = hrany[i];
        if (hrana.cena < dolni || hrana.cena > horni) continue;
        if (bezPoruchove.najdi(hrana.a) != bezPoruchove.najdi(hrana.b)) {
            nahrady.push_back(hrana);
        }
    }

    sort(nahrady.begin(), nahrady.end(), [](const Hrana& leva, const Hrana& prava) {
        return tie(leva.a, leva.b, leva.cena) < tie(prava.a, prava.b, prava.cena);
    });

    cout << cenaKostry << '\n';
    for (const Hrana& hrana : nahrady) {
        cout << hrana.a << ' ' << hrana.b << ' ' << hrana.cena << '\n';
    }
}
