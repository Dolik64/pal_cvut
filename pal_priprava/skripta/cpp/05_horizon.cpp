#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

// Úsporný seznam sousedů (CSR). Hrany z v zabírají v poli 'cil'
// souvislý úsek od zacatek[v] včetně do zacatek[v+1] bez tohoto konce.
class Graf {
    vector<int> zacatek, cil;

public:
    Graf(int n, const vector<pair<int, int>>& hrany, bool obracene = false)
        : zacatek(n + 1, 0), cil(hrany.size()) {
        for (const auto& [a, b] : hrany) {
            const int odkud = obracene ? b : a;
            ++zacatek[odkud + 1];
        }
        for (int v = 1; v <= n; ++v) zacatek[v] += zacatek[v - 1];
        vector<int> dalsiPozice = zacatek;
        for (const auto& [a, b] : hrany) {
            const int odkud = obracene ? b : a;
            const int kam = obracene ? a : b;
            cil[dalsiPozice[odkud]++] = kam;
        }
    }

    int pocetVrcholu() const { return static_cast<int>(zacatek.size()) - 1; }
    int prvniHrana(int v) const { return zacatek[v]; }
    int zaPosledniHranou(int v) const { return zacatek[v + 1]; }
    int soused(int i) const { return cil[i]; }
};

struct Rozklad {
    vector<int> komponenta, velikost;
};

Rozklad najdiKomponenty(const Graf& graf, const Graf& obraceny) {
    const int n = graf.pocetVrcholu();
    vector<char> navstiveno(n, false);
    vector<int> dokonceni;
    dokonceni.reserve(n);
    struct Ramec {
        int vrchol, dalsiHrana;
    };
    vector<Ramec> zasobnik;

    // Pořadí dokončení prvního DFS. U každého otevřeného vrcholu
    // držíme na zásobníku také číslo příští hrany, jako by běžela rekurze.
    for (int start = 0; start < n; ++start) {
        if (navstiveno[start]) continue;
        navstiveno[start] = true;
        zasobnik.push_back({start, graf.prvniHrana(start)});
        while (!zasobnik.empty()) {
            Ramec& aktualni = zasobnik.back();
            if (aktualni.dalsiHrana == graf.zaPosledniHranou(aktualni.vrchol)) {
                dokonceni.push_back(aktualni.vrchol);
                zasobnik.pop_back();
                continue;
            }

            const int soused = graf.soused(aktualni.dalsiHrana++);
            if (navstiveno[soused]) continue;
            navstiveno[soused] = true;
            zasobnik.push_back({soused, graf.prvniHrana(soused)});
        }
    }

    Rozklad rozklad{vector<int>(n, -1), {}};
    vector<int> prace;
    // Na obráceném grafu procházej vrcholy od posledního dokončeného.
    // Z každého neoznačeného startu najdeš právě jednu celou komponentu.
    for (auto pozice = dokonceni.rbegin(); pozice != dokonceni.rend(); ++pozice) {
        const int start = *pozice;
        if (rozklad.komponenta[start] != -1) continue;
        const int id = static_cast<int>(rozklad.velikost.size());
        rozklad.velikost.push_back(0);
        rozklad.komponenta[start] = id;
        prace.push_back(start);

        while (!prace.empty()) {
            const int v = prace.back();
            prace.pop_back();
            ++rozklad.velikost[id];
            for (int i = obraceny.prvniHrana(v); i < obraceny.zaPosledniHranou(v); ++i) {
                const int soused = obraceny.soused(i);
                if (rozklad.komponenta[soused] != -1) continue;
                rozklad.komponenta[soused] = id;
                prace.push_back(soused);
            }
        }
    }
    return rozklad;
}

vector<int> nejdelsiDoCile(const Graf& dag, const vector<int>& velikost, int cil) {
    const int pocet = dag.pocetVrcholu();
    vector<int> hodnota(pocet, 0);
    hodnota[cil] = velikost[cil];
    // Kosaraju očísloval komponenty tak, že hrana vede z menšího ID
    // do většího. Proto při sestupném průchodu známe výsledky sousedů.
    for (int id = cil - 1; id >= 0; --id) {
        for (int i = dag.prvniHrana(id); i < dag.zaPosledniHranou(id); ++i) {
            const int dalsi = dag.soused(i);
            if (hodnota[dalsi] != 0) {
                hodnota[id] = max(hodnota[id], velikost[id] + hodnota[dalsi]);
            }
        }
    }
    return hodnota;
}

vector<char> spolecneDostupne(const Graf& dag, int cil, vector<int> starty,
                              const vector<int>& nejdelsi) {
    sort(starty.begin(), starty.end());
    starty.erase(unique(starty.begin(), starty.end()), starty.end());
    const int pocetStartu = static_cast<int>(starty.size());
    vector<char> vsichni(dag.pocetVrcholu(), true);
    vector<uint64_t> dosah(dag.pocetVrcholu());

    // V jedné dávce představuje každý z 64 bitů jeden start.
    // Po OR dvou masek máme seznam archeologů přicházejících oběma cestami.
    for (int prvni = 0; prvni < pocetStartu; prvni += 64) {
        fill(dosah.begin(), dosah.end(), 0);
        const int kolik = min(64, pocetStartu - prvni);
        const uint64_t plnaMaska = ~uint64_t{0} >> (64 - kolik);
        for (int bit = 0; bit < kolik; ++bit) {
            dosah[starty[prvni + bit]] |= uint64_t{1} << bit;
        }

        for (int id = starty[prvni]; id <= cil; ++id) {
            if (dosah[id] != plnaMaska) vsichni[id] = false;
            if (nejdelsi[id] == 0 || dosah[id] == 0) continue;
            for (int i = dag.prvniHrana(id); i < dag.zaPosledniHranou(id); ++i) {
                dosah[dag.soused(i)] |= dosah[id];
            }
        }
        // Komponenty před nejmenším startem dávky tato dávka nedosáhne.
        fill(vsichni.begin(), vsichni.begin() + starty[prvni], false);
    }
    return vsichni;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, a, naleziste;
    if (!(cin >> n >> m >> a >> naleziste)) return 0;
    --naleziste;
    vector<int> archeologove(a);
    for (int& start : archeologove) {
        cin >> start;
        --start;
    }

    vector<pair<int, int>> hrany(m);
    for (auto& [odkud, kam] : hrany) {
        cin >> odkud >> kam;
        --odkud;
        --kam;
    }

    Rozklad rozklad;
    {
        const Graf graf(n, hrany);
        const Graf obraceny(n, hrany, true);
        rozklad = najdiKomponenty(graf, obraceny);
    }

    // Přepiš vstupní hrany hranami mezi komponentami. Duplicitní hrany
    // nevadí: opakované OR i opakované maximum vracejí stejnou hodnotu.
    size_t ulozeno = 0;
    for (const auto& [odkud, kam] : hrany) {
        const int zKomponenty = rozklad.komponenta[odkud];
        const int doKomponenty = rozklad.komponenta[kam];
        if (zKomponenty != doKomponenty) hrany[ulozeno++] = {zKomponenty, doKomponenty};
    }
    hrany.resize(ulozeno);
    const Graf dag(static_cast<int>(rozklad.velikost.size()), hrany);
    const int cil = rozklad.komponenta[naleziste];
    for (int& start : archeologove) start = rozklad.komponenta[start];

    const vector<int> nejdelsi = nejdelsiDoCile(dag, rozklad.velikost, cil);
    const vector<char> dostupne = spolecneDostupne(dag, cil, archeologove, nejdelsi);
    int vysledek = 0;
    for (int id = 0; id <= cil; ++id) {
        if (dostupne[id]) vysledek = max(vysledek, nejdelsi[id]);
    }
    cout << vysledek << '\n';
}
