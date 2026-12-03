#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using Graf = std::vector<std::vector<int>>;

struct HashTvaru {
    std::size_t operator()(const std::vector<int>& tvar) const {
        std::size_t vysledek = tvar.size();
        for (int cislo : tvar) {
            vysledek ^= std::hash<int>{}(cislo) + 0x9e3779b9u
                       + (vysledek << 6) + (vysledek >> 2);
        }
        return vysledek;
    }
};

class SlovnikTvaru {
    std::unordered_map<std::vector<int>, int, HashTvaru> cisla;

public:
    int cislo_tvaru(std::vector<int>& deti) {
        std::sort(deti.begin(), deti.end());
        int noveCislo = static_cast<int>(cisla.size());
        // Slovník při shodě hashe porovná celý vektor. Stejný hash
        // pro různá uspořádání dětí tedy nezmění výsledek.
        return cisla.try_emplace(std::move(deti), noveCislo).first->second;
    }
};

std::pair<int, int> spocitej_typy(const Graf& sousede) {
    const int pocetUzlu = static_cast<int>(sousede.size());
    std::vector<int> zbyvajiciStupen(pocetUzlu);
    std::vector<std::vector<int>> deti(pocetUzlu);
    std::vector<int> fronta;
    fronta.reserve(pocetUzlu);
    for (int uzel = 0; uzel < pocetUzlu; ++uzel) {
        zbyvajiciStupen[uzel] = static_cast<int>(sousede[uzel].size());
        if (zbyvajiciStupen[uzel] == 1) {
            fronta.push_back(uzel);
        }
    }

    SlovnikTvaru tvary;
    for (std::size_t index = 0; index < fronta.size(); ++index) {
        int uzel = fronta[index];
        // Stupeň 0 označuje již odstraněný uzel. Jako list máme
        // jednoho zbývajícího souseda, který se stane rodičem.
        zbyvajiciStupen[uzel] = 0;
        for (int rodic : sousede[uzel]) {
            if (zbyvajiciStupen[rodic] > 0) {
                deti[rodic].push_back(tvary.cislo_tvaru(deti[uzel]));
                if (--zbyvajiciStupen[rodic] == 1) {
                    fronta.push_back(rodic);
                }
                break;
            }
        }
    }

    // Hlavní servery mají v páteřní smyčce alespoň dva sousedy.
    int prvniTyp = -1;
    int pocetPrvnich = 0;
    int pocetDruhych = 0;
    for (int uzel = 0; uzel < pocetUzlu; ++uzel) {
        if (zbyvajiciStupen[uzel] == 0) {
            continue;
        }
        int typ = tvary.cislo_tvaru(deti[uzel]);
        if (prvniTyp == -1) {
            prvniTyp = typ;
        }
        if (typ == prvniTyp) {
            ++pocetPrvnich;
        } else {
            ++pocetDruhych;
        }
    }
    return std::minmax(pocetPrvnich, pocetDruhych);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int pocetUzlu, pocetSpojeni;
    if (!(std::cin >> pocetUzlu >> pocetSpojeni)) {
        return 0;
    }
    Graf sousede(pocetUzlu);
    for (int spojeni = 0; spojeni < pocetSpojeni; ++spojeni) {
        int a, b;
        std::cin >> a >> b;
        sousede[a].push_back(b);
        sousede[b].push_back(a);
    }

    auto [mensi, vetsi] = spocitej_typy(sousede);
    std::cout << mensi << ' ' << vetsi << '\n';
}
