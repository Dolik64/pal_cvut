#include <iostream>
#include <vector>

using namespace std;

using Graf = vector<vector<int>>;

struct Rozklad {
    vector<int> komponenta;
    vector<vector<int>> vrcholy;
};

Rozklad najdiKomponenty(const Graf& graf, const Graf& obraceny) {
    const int n = static_cast<int>(graf.size());
    vector<char> navstiveno(n, false);
    vector<int> dokonceni;
    dokonceni.reserve(n);
    struct Ramec {
        int vrchol;
        size_t dalsiHrana;
    };
    vector<Ramec> zasobnik;

    // První průchod Kosaraju: ukládej vrcholy ve chvíli, kdy už jejich
    // odchozí hrany byly prozkoumány. Zásobník nahrazuje hlubokou rekurzi.
    for (int start = 0; start < n; ++start) {
        if (navstiveno[start]) continue;
        navstiveno[start] = true;
        zasobnik.push_back({start, 0});
        while (!zasobnik.empty()) {
            Ramec& aktualni = zasobnik.back();
            if (aktualni.dalsiHrana == graf[aktualni.vrchol].size()) {
                dokonceni.push_back(aktualni.vrchol);
                zasobnik.pop_back();
                continue;
            }

            const int soused = graf[aktualni.vrchol][aktualni.dalsiHrana++];
            if (navstiveno[soused]) continue;
            navstiveno[soused] = true;
            zasobnik.push_back({soused, 0});
        }
    }

    Rozklad rozklad{vector<int>(n, -1), {}};
    vector<int> prace;
    // Podruhé jdeme po obrácených hranách od naposledy dokončených
    // vrcholů. Každý nový start označí celou jednu komponentu.
    for (auto pozice = dokonceni.rbegin(); pozice != dokonceni.rend(); ++pozice) {
        const int start = *pozice;
        if (rozklad.komponenta[start] != -1) continue;
        const int id = static_cast<int>(rozklad.vrcholy.size());
        rozklad.vrcholy.emplace_back();
        rozklad.komponenta[start] = id;
        prace.push_back(start);

        while (!prace.empty()) {
            const int vrchol = prace.back();
            prace.pop_back();
            rozklad.vrcholy[id].push_back(vrchol);
            for (int soused : obraceny[vrchol]) {
                if (rozklad.komponenta[soused] != -1) continue;
                rozklad.komponenta[soused] = id;
                prace.push_back(soused);
            }
        }
    }
    // Mezi komponentami vede každá hrana z menšího ID do většího.
    return rozklad;
}

vector<int> vzdalenostiOdModrych(const Graf& graf, const vector<int>& modre,
                               const vector<int>& komponenta) {
    vector<int> vzdalenost(graf.size(), -1), fronta;
    for (int start : modre) {
        fronta.clear();
        fronta.push_back(start);
        vzdalenost[start] = 0;
        for (size_t pozice = 0; pozice < fronta.size(); ++pozice) {
            const int vrchol = fronta[pozice];
            for (int soused : graf[vrchol]) {
                if (komponenta[soused] != komponenta[start] || vzdalenost[soused] != -1) {
                    continue;
                }
                vzdalenost[soused] = vzdalenost[vrchol] + 1;
                fronta.push_back(soused);
            }
        }
        // Komponenty se nepřekrývají, vzdálenosti před dalším BFS nemažeme.
    }
    return vzdalenost;
}

struct Promenada {
    int modrych;
    long long delka;
};

bool jeLepsi(Promenada kandidat, Promenada dosavadni) {
    if (kandidat.modrych != dosavadni.modrych) return kandidat.modrych > dosavadni.modrych;
    return kandidat.delka < dosavadni.delka;
}

Promenada nejlepsiPromenada(const Graf& graf, const Rozklad& rozklad,
                            const vector<int>& odModreho, const vector<int>& kModremu) {
    const int pocet = static_cast<int>(rozklad.vrcholy.size());
    // V každé komponentě můžeme začít na modrém vrcholu a rovnou skončit.
    vector<Promenada> nejlepsiDo(pocet, {1, 0});
    Promenada nejlepsi{1, 0};
    for (int id = 0; id < pocet; ++id) {
        const Promenada aktualni = nejlepsiDo[id];
        if (jeLepsi(aktualni, nejlepsi)) nejlepsi = aktualni;
        for (int a : rozklad.vrcholy[id]) {
            for (int b : graf[a]) {
                const int cil = rozklad.komponenta[b];
                if (cil == id) continue;

                // Z modrého vrcholu v id dojdi do a, přejdi hranu a -> b
                // a v nové komponentě dojdi z b na její modrý vrchol.
                const Promenada kandidat{
                    aktualni.modrych + 1,
                    aktualni.delka + odModreho[a] + 1 + kModremu[b]
                };
                if (jeLepsi(kandidat, nejlepsiDo[cil])) nejlepsiDo[cil] = kandidat;
            }
        }
    }
    return nejlepsi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, b, m;
    if (!(cin >> n >> b >> m)) return 0;
    vector<int> modre(b);
    for (int& vrchol : modre) cin >> vrchol;

    Graf graf(n), obraceny(n);
    for (int i = 0; i < m; ++i) {
        int odkud, kam;
        cin >> odkud >> kam;
        graf[odkud].push_back(kam);
        obraceny[kam].push_back(odkud);
    }

    const Rozklad rozklad = najdiKomponenty(graf, obraceny);
    const vector<int> odModreho = vzdalenostiOdModrych(graf, modre, rozklad.komponenta);
    // V obráceném grafu BFS od modrého vrcholu měří cesty K němu v původním.
    const vector<int> kModremu = vzdalenostiOdModrych(obraceny, modre, rozklad.komponenta);
    const Promenada vysledek = nejlepsiPromenada(graf, rozklad, odModreho, kModremu);
    cout << vysledek.modrych << ' ' << vysledek.delka << '\n';
}
