#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using namespace std;

struct Hrana {
    int a, b, delka;
};

struct Skupina {
    int zacatek, konec; // Konec je první index za skupinou.
    int pouzitelnost;
};

class Komponenty {
    // Záporná hodnota označuje kořen a současně uchovává minus velikost skupiny.
    vector<int> rodic;

public:
    explicit Komponenty(int n) : rodic(n, -1) {}

    int najdi(int vrchol) {
        while (rodic[vrchol] >= 0) {
            if (rodic[rodic[vrchol]] >= 0) {
                rodic[vrchol] = rodic[rodic[vrchol]];
            }
            vrchol = rodic[vrchol];
        }
        return vrchol;
    }

    bool spoj(int a, int b) {
        a = najdi(a);
        b = najdi(b);
        if (a == b) return false;
        if (rodic[a] > rodic[b]) swap(a, b);
        rodic[a] += rodic[b];
        rodic[b] = a;
        return true;
    }

    // Mezi skupinami délek voláme pro VŠECHNY konce hran právě zpracované skupiny.
    // Pouze těmto vrcholům se v průběhu zpracování mohl změnit rodič.
    void obnovVrchol(int vrchol) {
        rodic[vrchol] = -1;
    }
};

vector<Skupina> najdiSkupiny(const vector<Hrana>& hrany, int n) {
    vector<Skupina> skupiny;
    Komponenty komponenty(n);
    const int m = static_cast<int>(hrany.size());
    for (int zacatek = 0; zacatek < m;) {
        int konec = zacatek;
        int pouzitelnost = 0;
        while (konec < m && hrany[konec].delka == hrany[zacatek].delka) {
            const Hrana& hrana = hrany[konec++];
            if (komponenty.spoj(hrana.a, hrana.b)) ++pouzitelnost;
        }
        skupiny.push_back({zacatek, konec, pouzitelnost});
        for (int i = zacatek; i < konec; ++i) {
            komponenty.obnovVrchol(hrany[i].a);
            komponenty.obnovVrchol(hrany[i].b);
        }
        zacatek = konec;
    }
    return skupiny;
}

using Strom = vector<vector<pair<int, int>>>; // (soused, délka hrany)

// Dotazy ve stromu. "skok" vede o 1, 2, 4, ... hran nahoru.
// "maximum" uchovává nejdelší hranu na stejném úseku.
class DotazyVKostre {
    vector<int> vstup, vystup, hloubka;
    vector<vector<int>> skok, maximum;

public:
    explicit DotazyVKostre(const Strom& kostra) {
        const int n = static_cast<int>(kostra.size());
        vstup.resize(n);
        vystup.resize(n);
        hloubka.resize(n);
        int urovne = 1;
        while ((1 << urovne) < n) ++urovne;
        skok.assign(urovne, vector<int>(n));
        maximum.assign(urovne, vector<int>(n));

        struct Ramec {
            int vrchol;
            size_t dalsiHrana;
        };
        vector<Ramec> zasobnik{{0, 0}};
        int cas = 0;
        vstup[0] = cas++;
        while (!zasobnik.empty()) {
            Ramec& aktualni = zasobnik.back();
            const int v = aktualni.vrchol;
            if (aktualni.dalsiHrana == kostra[v].size()) {
                // Všichni potomci mají vstup v intervalu [vstup[v], vystup[v]).
                vystup[v] = cas;
                zasobnik.pop_back();
                continue;
            }

            const auto [soused, delka] = kostra[v][aktualni.dalsiHrana++];
            if (soused == skok[0][v]) continue;
            skok[0][soused] = v;
            maximum[0][soused] = delka;
            hloubka[soused] = hloubka[v] + 1;
            vstup[soused] = cas++;
            zasobnik.push_back({soused, 0});
        }

        for (int uroven = 1; uroven < urovne; ++uroven) {
            for (int v = 0; v < n; ++v) {
                const int prostredni = skok[uroven - 1][v];
                skok[uroven][v] = skok[uroven - 1][prostredni];
                maximum[uroven][v] =
                    max(maximum[uroven - 1][v], maximum[uroven - 1][prostredni]);
            }
        }
    }

    bool jePredkem(int predchudce, int vrchol) const {
        return vstup[predchudce] <= vstup[vrchol] && vstup[vrchol] < vystup[predchudce];
    }

    void seradPodleVstupu(vector<int>& vrcholy) const {
        sort(vrcholy.begin(), vrcholy.end(), [this](int a, int b) {
            return vstup[a] < vstup[b];
        });
        vrcholy.erase(unique(vrcholy.begin(), vrcholy.end()), vrcholy.end());
    }

    int spolecnyPredek(int a, int b) const {
        if (jePredkem(a, b)) return a;
        // Jdi co nejvýš z a, ale nepřeskoč do společné části cesty ke kořeni.
        for (int uroven = static_cast<int>(skok.size()) - 1; uroven >= 0; --uroven) {
            const int kandidat = skok[uroven][a];
            if (!jePredkem(kandidat, b)) a = kandidat;
        }
        return skok[0][a];
    }

    int maximumNaCesteNahoru(int vrchol, int predchudce) const {
        int zbyva = hloubka[vrchol] - hloubka[predchudce];
        int nejdelsi = 0;
        // Hloubkový rozdíl rozložíme na mocniny dvou a použijeme připravené skoky.
        for (int uroven = 0; zbyva > 0; ++uroven, zbyva >>= 1) {
            if ((zbyva & 1) == 0) continue;
            nejdelsi = max(nejdelsi, maximum[uroven][vrchol]);
            vrchol = skok[uroven][vrchol];
        }
        return nejdelsi;
    }
};

long long cenaSeSkupinou(const vector<Hrana>& hrany, const Skupina& skupina,
                         const DotazyVKostre& dotazy, vector<int>& mistniIndex,
                         long long cenaKostry) {
    vector<int> dulezite;
    dulezite.reserve(4 * (skupina.konec - skupina.zacatek));
    for (int i = skupina.zacatek; i < skupina.konec; ++i) {
        dulezite.push_back(hrany[i].a);
        dulezite.push_back(hrany[i].b);
    }
    dotazy.seradPodleVstupu(dulezite);

    // Přidej větvení kostry mezi těmito konci. Stačí společný předek
    // každé dvojice sousedních konců v pořadí DFS.
    const int pocetKoncu = static_cast<int>(dulezite.size());
    for (int i = 1; i < pocetKoncu; ++i) {
        dulezite.push_back(dotazy.spolecnyPredek(dulezite[i - 1], dulezite[i]));
    }
    dotazy.seradPodleVstupu(dulezite);

    const int pocet = static_cast<int>(dulezite.size());
    for (int i = 0; i < pocet; ++i) mistniIndex[dulezite[i]] = i;

    vector<Hrana> useky;
    vector<int> predci;
    long long cena = cenaKostry;
    for (int i = 0; i < pocet; ++i) {
        const int vrchol = dulezite[i];
        // Předci na zásobníku tvoří jednu větev původní kostry.
        while (!predci.empty() && !dotazy.jePredkem(dulezite[predci.back()], vrchol)) {
            predci.pop_back();
        }
        if (!predci.empty()) {
            const int predchudce = predci.back();
            const int delka = dotazy.maximumNaCesteNahoru(vrchol, dulezite[predchudce]);
            useky.push_back({predchudce, i, delka});
            // Z jednoho úseku lze odebrat nejvýše jednu hranu. Pokud jej
            // přerušíme, nejlevnější výsledek vznikne odebráním nejdelší hrany.
            cena -= delka;
        }
        predci.push_back(i);
    }

    Komponenty komponenty(pocet);
    // Nejprve vlož les ze zvolené skupiny a poté Kruskalem doplň úseky.
    for (int i = skupina.zacatek; i < skupina.konec; ++i) {
        const Hrana& hrana = hrany[i];
        if (komponenty.spoj(mistniIndex[hrana.a], mistniIndex[hrana.b])) {
            cena += hrana.delka;
        }
    }
    sort(useky.begin(), useky.end(), [](const Hrana& a, const Hrana& b) {
        return a.delka < b.delka;
    });
    for (const Hrana& hrana : useky) {
        if (komponenty.spoj(hrana.a, hrana.b)) cena += hrana.delka;
    }
    return cena;
}

long long nejkratsiSit(vector<Hrana>& hrany, int n) {
    if (n <= 1) return 0;
    sort(hrany.begin(), hrany.end(), [](const Hrana& a, const Hrana& b) {
        return a.delka < b.delka;
    });
    const vector<Skupina> skupiny = najdiSkupiny(hrany, n);
    int maximumStejneDelky = 0;
    for (const Skupina& skupina : skupiny) {
        maximumStejneDelky = max(maximumStejneDelky, skupina.pouzitelnost);
    }

    Strom kostra(n);
    Komponenty komponenty(n);
    long long cenaKostry = 0;
    bool staciBeznaKostra = false;
    for (const Skupina& skupina : skupiny) {
        int vybrano = 0;
        for (int i = skupina.zacatek; i < skupina.konec; ++i) {
            const Hrana& hrana = hrany[i];
            if (!komponenty.spoj(hrana.a, hrana.b)) continue;
            cenaKostry += hrana.delka;
            kostra[hrana.a].push_back({hrana.b, hrana.delka});
            kostra[hrana.b].push_back({hrana.a, hrana.delka});
            ++vybrano;
        }
        if (vybrano == maximumStejneDelky) staciBeznaKostra = true;
    }
    // Když nejlevnější kostra už splňuje podmínku počtu, levnější řešení není.
    if (staciBeznaKostra) return cenaKostry;

    const DotazyVKostre dotazy(kostra);
    vector<int> mistniIndex(n);
    long long nejlepsi = numeric_limits<long long>::max();
    for (const Skupina& skupina : skupiny) {
        if (skupina.pouzitelnost != maximumStejneDelky) continue;
        nejlepsi = min(nejlepsi, cenaSeSkupinou(hrany, skupina, dotazy, mistniIndex, cenaKostry));
        if (nejlepsi == cenaKostry) break;
    }
    return nejlepsi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<Hrana> hrany(m);
    for (Hrana& hrana : hrany) {
        cin >> hrana.a >> hrana.b >> hrana.delka;
        // Ve vstupu jsou detektory 1 až N, v polích používáme 0 až N - 1.
        --hrana.a;
        --hrana.b;
    }
    cout << nejkratsiSit(hrany, n) << '\n';
}
