#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using Graf = std::vector<std::vector<int>>;

struct Strom {
    Graf sousede;
    std::vector<int> delkaCyklu;
};

Strom zkrat_cykly(const Graf& graf) {
    const int pocetAtomu = static_cast<int>(graf.size());
    std::vector<int> noveCislo(pocetAtomu, -1);

    Strom strom;
    for (int atom = 0; atom < pocetAtomu; ++atom) {
        if (graf[atom].size() != 2) {
            noveCislo[atom] = static_cast<int>(strom.sousede.size());
            strom.sousede.emplace_back();
            strom.delkaCyklu.push_back(0);
        }
    }

    for (int atom = 0; atom < pocetAtomu; ++atom) {
        int vrchol = noveCislo[atom];
        if (vrchol == -1) {
            continue;
        }
        for (int soused : graf[atom]) {
            if (noveCislo[soused] != -1) {
                strom.sousede[vrchol].push_back(noveCislo[soused]);
            } else if (strom.delkaCyklu[vrchol] == 0) {
                // Z atomu stupně 3 vejdeme do kruhu. Atomy stupně 2 nás
                // vedou stále dopředu, až se vrátíme ke vstupu do kruhu.
                int predchozi = atom;
                int prave = soused;
                int delka = 1;
                while (prave != atom) {
                    const auto& vazby = graf[prave];
                    int dalsi = vazby[0] == predchozi ? vazby[1] : vazby[0];
                    predchozi = prave;
                    prave = dalsi;
                    ++delka;
                }
                strom.delkaCyklu[vrchol] = delka;
            }
        }
    }
    return strom;
}

std::vector<int> najdi_stredy(const Graf& sousede) {
    int zbyva = static_cast<int>(sousede.size());
    std::vector<int> stupen(zbyva);
    std::vector<int> listy;
    for (int vrchol = 0; vrchol < zbyva; ++vrchol) {
        stupen[vrchol] = static_cast<int>(sousede[vrchol].size());
        if (stupen[vrchol] <= 1) {
            listy.push_back(vrchol);
        }
    }

    // Ořezáváme současně celou vrstvu listů. Poslední vrstva jsou středy.
    while (zbyva > 2) {
        std::vector<int> dalsiListy;
        for (int list : listy) {
            stupen[list] = 0;
            for (int soused : sousede[list]) {
                if (stupen[soused] > 0 && --stupen[soused] == 1) {
                    dalsiListy.push_back(soused);
                }
            }
        }
        zbyva -= static_cast<int>(listy.size());
        listy = std::move(dalsiListy);
    }
    return listy;
}

std::string sestav_certifikat(Strom strom) {
    std::vector<int> stredy = najdi_stredy(strom.sousede);
    const int koren = static_cast<int>(strom.sousede.size());
    // Pomocný kořen má za děti jeden nebo oba středy stromu.
    strom.delkaCyklu.push_back(0);
    Graf deti(koren + 1);
    deti[koren] = stredy;
    std::vector<int> rodic(koren + 1, -1);
    std::vector<int> poradi = {koren};
    for (int stred : stredy) {
        rodic[stred] = koren;
        poradi.push_back(stred);
    }
    for (std::size_t index = 1; index < poradi.size(); ++index) {
        int vrchol = poradi[index];
        for (int soused : strom.sousede[vrchol]) {
            if (rodic[soused] == -1) {
                deti[vrchol].push_back(soused);
                rodic[soused] = vrchol;
                poradi.push_back(soused);
            }
        }
    }

    std::vector<int> vyska(koren + 1, 0);
    for (auto it = poradi.rbegin(); it != poradi.rend(); ++it) {
        for (int dite : deti[*it]) {
            vyska[*it] = std::max(vyska[*it], vyska[dite] + 1);
        }
    }

    using Podpis = std::array<int, 4>;
    std::vector<std::vector<int>> podleVysky(vyska[koren] + 1);
    for (int vrchol : poradi) {
        podleVysky[vyska[vrchol]].push_back(vrchol);
    }
    std::vector<int> cisloTvaru(koren + 1);
    std::vector<Podpis> podpis(koren + 1);
    int dalsiCislo = 0;
    for (auto& vrstva : podleVysky) {
        for (int vrchol : vrstva) {
            // Menší podstromy už mají číslo. Seřazení dětí ruší vliv
            // pořadí hran na vstupu.
            auto& potomci = deti[vrchol];
            std::sort(potomci.begin(), potomci.end(), [&](int a, int b) {
                return cisloTvaru[a] < cisloTvaru[b];
            });
            podpis[vrchol][0] = strom.delkaCyklu[vrchol];
            for (std::size_t index = 0; index < potomci.size(); ++index) {
                podpis[vrchol][index + 1] = cisloTvaru[potomci[index]];
            }
        }
        std::sort(vrstva.begin(), vrstva.end(), [&](int a, int b) {
            return podpis[a] < podpis[b];
        });
        int predchozi = -1;
        for (int vrchol : vrstva) {
            if (predchozi == -1 || podpis[vrchol] != podpis[predchozi]) {
                ++dalsiCislo;
            }
            cisloTvaru[vrchol] = dalsiCislo;
            predchozi = vrchol;
        }
    }

    // Čísla tvarů vznikají pro každou molekulu zvlášť. Pro porovnávání
    // molekul proto zapíšeme celý uspořádaný strom jako řetězec závorek.
    std::string certifikat;
    std::vector<int> zasobnik = {koren};
    while (!zasobnik.empty()) {
        int vrchol = zasobnik.back();
        zasobnik.pop_back();
        if (vrchol == -1) {
            certifikat += ')';
            continue;
        }
        certifikat += '(';
        if (strom.delkaCyklu[vrchol] > 0) {
            certifikat += std::to_string(strom.delkaCyklu[vrchol]);
        }
        zasobnik.push_back(-1);
        for (auto it = deti[vrchol].rbegin(); it != deti[vrchol].rend(); ++it) {
            zasobnik.push_back(*it);
        }
    }
    return certifikat;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int pocetMolekul, pocetAtomu, pocetVazeb;
    if (!(std::cin >> pocetMolekul >> pocetAtomu >> pocetVazeb)) {
        return 0;
    }

    std::unordered_map<std::string, int> cetnosti;
    for (int molekula = 0; molekula < pocetMolekul; ++molekula) {
        Graf sousede(pocetAtomu);
        for (int vazba = 0; vazba < pocetVazeb; ++vazba) {
            int atom, soused;
            std::cin >> atom >> soused;
            --atom;
            --soused;
            sousede[atom].push_back(soused);
            sousede[soused].push_back(atom);
        }
        ++cetnosti[sestav_certifikat(zkrat_cykly(sousede))];
    }

    std::vector<int> velikostiTrid;
    for (const auto& zaznam : cetnosti) {
        velikostiTrid.push_back(zaznam.second);
    }
    std::sort(velikostiTrid.begin(), velikostiTrid.end());
    for (std::size_t i = 0; i < velikostiTrid.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << velikostiTrid[i];
    }
    std::cout << '\n';
}
