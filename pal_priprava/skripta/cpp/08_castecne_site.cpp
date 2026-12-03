#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

using Maska = std::uint64_t;
using Matice = std::vector<std::vector<int>>;

constexpr int bezTunelu = 0;
constexpr int ekonomicky = 1;
constexpr int silny = 2;
constexpr int libovolnyKabel = 3;

Maska bit(int uzel) {
    return Maska{1} << uzel;
}

std::vector<int> stupne(const Matice& sit) {
    std::vector<int> stupen(sit.size(), 0);
    for (std::size_t uzel = 0; uzel < sit.size(); ++uzel) {
        stupen[uzel] = static_cast<int>(std::count_if(
            sit[uzel].begin(), sit[uzel].end(),
            [](int typ) { return typ != bezTunelu; }));
    }
    return stupen;
}

std::vector<std::vector<int>> stupne_sousedu(
    const Matice& sit, const std::vector<int>& stupen) {
    const int velikost = static_cast<int>(sit.size());
    std::vector<std::vector<int>> podpis(velikost);
    for (int uzel = 0; uzel < velikost; ++uzel) {
        for (int soused = 0; soused < velikost; ++soused) {
            if (sit[uzel][soused] != bezTunelu) {
                podpis[uzel].push_back(stupen[soused]);
            }
        }
        std::sort(podpis[uzel].begin(), podpis[uzel].end());
    }
    return podpis;
}

class PorovnaniSiti {
    const Matice& schema;
    const std::vector<int>& stupen;
    std::vector<std::array<Maska, 4>> dovoleneCile;

    bool najdi_volny_cil(int uzel, const std::vector<Maska>& moznosti,
                        std::vector<int>& obsazeno, Maska& zkousene) const {
        Maska kandidati = moznosti[uzel];
        while ((kandidati &= ~zkousene) != 0) {
            int cil = __builtin_ctzll(kandidati);
            zkousene |= bit(cil);
            if (obsazeno[cil] == -1 ||
                najdi_volny_cil(obsazeno[cil], moznosti, obsazeno, zkousene)) {
                obsazeno[cil] = uzel;
                return true;
            }
        }
        return false;
    }

    bool maji_ruzne_cile(Maska neprirazene, const std::vector<Maska>& moznosti) const {
        std::vector<int> obsazeno(schema.size(), -1);
        for (Maska zbyva = neprirazene; zbyva != 0; zbyva &= zbyva - 1) {
            int uzel = __builtin_ctzll(zbyva);
            Maska zkousene = 0;
            // Je-li cíl obsazený, zkusíme jeho držitele přesunout jinam.
            // Když se to nikde nepodaří, volných různých cílů je příliš málo.
            if (!najdi_volny_cil(uzel, moznosti, obsazeno, zkousene)) {
                return false;
            }
        }
        return true;
    }

    bool hledej_zobrazeni(Maska neprirazene, const std::vector<Maska>& moznosti) const {
        if (neprirazene == 0) {
            return true;
        }

        // Zkusíme nejdřív uzel, který má nejméně možných protějšků.
        // Při shodě vybereme uzel s více vazbami na jiné servery.
        int vybrany = -1;
        int nejmeneMoznosti = static_cast<int>(schema.size()) + 1;
        for (Maska zbyva = neprirazene; zbyva != 0; zbyva &= zbyva - 1) {
            int uzel = __builtin_ctzll(zbyva);
            int pocet = __builtin_popcountll(moznosti[uzel]);
            if (pocet == 0) {
                return false;
            }
            if (pocet < nejmeneMoznosti ||
                (pocet == nejmeneMoznosti && stupen[uzel] > stupen[vybrany])) {
                vybrany = uzel;
                nejmeneMoznosti = pocet;
            }
        }
        if (!maji_ruzne_cile(neprirazene, moznosti)) {
            return false;
        }

        Maska ostatni = neprirazene ^ bit(vybrany);
        for (Maska kandidati = moznosti[vybrany]; kandidati != 0; kandidati &= kandidati - 1) {
            int cil = __builtin_ctzll(kandidati);
            std::vector<Maska> zmensene = moznosti;
            bool vsechnyMajiCil = true;
            for (Maska zbyva = ostatni; zbyva != 0; zbyva &= zbyva - 1) {
                int uzel = __builtin_ctzll(zbyva);
                int typ = schema[vybrany][uzel];
                // Průnik zachová jen cíle se správným spojením k "cil".
                // Ani jedna maska dovoleneCile[cil] neobsahuje samotný cil.
                zmensene[uzel] &= dovoleneCile[cil][typ];
                if (zmensene[uzel] == 0) {
                    vsechnyMajiCil = false;
                    break;
                }
            }
            if (vsechnyMajiCil && hledej_zobrazeni(ostatni, zmensene)) {
                return true;
            }
        }
        return false;
    }

public:
    PorovnaniSiti(const Matice& plan, const Matice& schema, const std::vector<int>& stupen)
        : schema(schema), stupen(stupen), dovoleneCile(plan.size()) {
        const int velikost = static_cast<int>(plan.size());
        for (int uzel = 0; uzel < velikost; ++uzel) {
            for (int cil = 0; cil < velikost; ++cil) {
                if (uzel != cil) {
                    int typ = plan[uzel][cil];
                    dovoleneCile[uzel][typ] |= bit(cil);
                    if (typ != bezTunelu) {
                        dovoleneCile[uzel][libovolnyKabel] |= bit(cil);
                    }
                }
            }
        }
    }

    bool splnuje_plan(
        const Matice& plan, const std::vector<std::vector<int>>& podpis) const {
        const int velikost = static_cast<int>(plan.size());
        std::vector<Maska> moznosti(velikost);
        for (int uzel = 0; uzel < velikost; ++uzel) {
            int pocetEkonomickych = static_cast<int>(
                std::count(schema[uzel].begin(), schema[uzel].end(), ekonomicky));
            int pocetSilnych = static_cast<int>(
                std::count(schema[uzel].begin(), schema[uzel].end(), silny));
            for (int cil = 0; cil < velikost; ++cil) {
                if (podpis[uzel] == podpis[cil] &&
                    pocetEkonomickych <= __builtin_popcountll(dovoleneCile[cil][ekonomicky]) &&
                    pocetSilnych <= __builtin_popcountll(dovoleneCile[cil][silny])) {
                    moznosti[uzel] |= bit(cil);
                }
            }
        }
        return hledej_zobrazeni(bit(velikost) - 1, moznosti);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int pocetServeru, pocetTunelu;
    if (!(std::cin >> pocetServeru >> pocetTunelu)) {
        return 0;
    }
    Matice plan(pocetServeru, std::vector<int>(pocetServeru));
    Matice prazdneSchema = plan;
    for (int spojeni = 0; spojeni < pocetTunelu; ++spojeni) {
        int a, b, typ;
        std::cin >> a >> b >> typ;
        plan[a][b] = plan[b][a] = typ;
        prazdneSchema[a][b] = prazdneSchema[b][a] = libovolnyKabel;
    }

    // Rozložení tunelů je u všech schémat stejné jako u plánu.
    const std::vector<int> stupen = stupne(plan);
    const auto podpis = stupne_sousedu(plan, stupen);

    int pocetSchemat;
    std::cin >> pocetSchemat;
    bool prvniVysledek = true;
    for (int index = 1; index <= pocetSchemat; ++index) {
        Matice schema = prazdneSchema;
        int pocetPevnych;
        std::cin >> pocetPevnych;
        for (int spojeni = 0; spojeni < pocetPevnych; ++spojeni) {
            int a, b, typ;
            std::cin >> a >> b >> typ;
            schema[a][b] = schema[b][a] = typ;
        }
        if (PorovnaniSiti(plan, schema, stupen).splnuje_plan(plan, podpis)) {
            if (!prvniVysledek) {
                std::cout << ' ';
            }
            std::cout << index;
            prvniVysledek = false;
        }
    }
    std::cout << '\n';
}
