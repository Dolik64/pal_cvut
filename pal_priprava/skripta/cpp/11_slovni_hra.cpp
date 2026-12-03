#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using MaskaSlova = std::uint32_t;
using MaskaGrafu = std::uint64_t;

struct Slovo {
    std::string znaky;
    std::array<MaskaSlova, 26> pozice{};
    MaskaSlova posledni = 0;

    explicit Slovo(const std::string& vstup) : znaky(vstup) {
        for (std::size_t i = 0; i < znaky.size(); ++i) {
            posledni = MaskaSlova{1} << i;
            pozice[znaky[i] - 'a'] |= posledni;
        }
    }
};

bool jedna_transformace(const Slovo& a, const Slovo& b, int limit) {
    int vzdalenost = static_cast<int>(a.znaky.size());
    int delkaDruheho = static_cast<int>(b.znaky.size());
    if (std::abs(vzdalenost - delkaDruheho) > limit) {
        return false;
    }
    if (a.znaky.empty()) {
        return delkaDruheho <= limit;
    }

    // Myersův bitový výpočet Levenshteinovy vzdálenosti.
    // Jeden bit zastupuje jeden řádek klasické tabulky pro slovo a.
    // Tyto masky ukládají rozdíl +1 a -1 proti buňce nad námi.
    MaskaSlova plusSvisle = std::numeric_limits<MaskaSlova>::max();
    MaskaSlova minusSvisle = 0;
    for (char znak : b.znaky) {
        MaskaSlova shoda = a.pozice[znak - 'a'];
        MaskaSlova svislyVliv = shoda | minusSvisle;
        // Přenos při sčítání šíří vliv shody podél skupiny sousedních řádků.
        MaskaSlova vodorovnyVliv = (((shoda & plusSvisle) + plusSvisle) ^ plusSvisle) | shoda;
        MaskaSlova plusVodorovne = minusSvisle | ~(vodorovnyVliv | plusSvisle);
        MaskaSlova minusVodorovne = plusSvisle & vodorovnyVliv;
        // V posledním řádku nás zajímá změna ceny po přidání znaku b.
        vzdalenost += (plusVodorovne & a.posledni) != 0;
        vzdalenost -= (minusVodorovne & a.posledni) != 0;
        plusVodorovne = (plusVodorovne << 1) | 1u;
        minusVodorovne <<= 1;
        plusSvisle = minusVodorovne | ~(svislyVliv | plusVodorovne);
        minusSvisle = plusVodorovne & svislyVliv;
    }
    return vzdalenost <= limit;
}

struct Sousede {
    std::vector<int> seznam;
    std::vector<MaskaGrafu> bloky;
};

MaskaGrafu bit_uzlu(int vrchol) {
    return MaskaGrafu{1} << (vrchol % 64);
}

std::vector<Sousede> sestroj_graf(const std::vector<Slovo>& slova, int limit) {
    const int pocet = static_cast<int>(slova.size());
    const int pocetBloku = (pocet + 63) / 64;
    std::vector<Sousede> graf(pocet);
    std::vector<int> stupen(pocet, 0);
    for (auto& radek : graf) {
        radek.bloky.resize(pocetBloku);
    }
    for (int a = 0; a < pocet; ++a) {
        for (int b = a + 1; b < pocet; ++b) {
            if (jedna_transformace(slova[a], slova[b], limit)) {
                graf[a].bloky[b / 64] |= bit_uzlu(b);
                graf[b].bloky[a / 64] |= bit_uzlu(a);
                ++stupen[a];
                ++stupen[b];
            }
        }
    }

    for (int uzel = 0; uzel < pocet; ++uzel) {
        auto& [seznam, bloky] = graf[uzel];
        if (stupen[uzel] <= pocetBloku) {
            // U malého počtu sousedů je rychlejší projít přímo jejich čísla.
            for (int blok = 0; blok < pocetBloku; ++blok) {
                for (MaskaGrafu bity = bloky[blok]; bity != 0; bity &= bity - 1) {
                    seznam.push_back(64 * blok + __builtin_ctzll(bity));
                }
            }
            std::vector<MaskaGrafu>().swap(bloky);
        }
    }
    return graf;
}

struct DosazenyUzel {
    int uzel;
    int kroku;
};

int bfs(const std::vector<Sousede>& graf, int start, int velikostKomponenty,
        std::vector<DosazenyUzel>& fronta, std::vector<MaskaGrafu>& nenavstivene) {
    fronta.clear();
    fronta.push_back({start, 0});
    std::fill(nenavstivene.begin(), nenavstivene.end(), ~MaskaGrafu{0});
    nenavstivene[start / 64] ^= bit_uzlu(start);

    for (std::size_t i = 0; i < fronta.size(); ++i) {
        if (fronta.size() == static_cast<std::size_t>(velikostKomponenty)) {
            break;
        }
        auto [uzel, kroku] = fronta[i];
        const auto& [seznam, bloky] = graf[uzel];
        if (bloky.empty()) {
            for (int soused : seznam) {
                MaskaGrafu& blok = nenavstivene[soused / 64];
                if ((blok & bit_uzlu(soused)) != 0) {
                    blok ^= bit_uzlu(soused);
                    fronta.push_back({soused, kroku + 1});
                }
            }
        } else {
            // Průnik masek vybere dosud nenavštívené sousedy po 64 najednou.
            for (std::size_t blok = 0; blok < bloky.size(); ++blok) {
                MaskaGrafu nove = bloky[blok] & nenavstivene[blok];
                nenavstivene[blok] ^= nove;
                for (; nove != 0; nove &= nove - 1) {
                    int soused = static_cast<int>(64 * blok) + __builtin_ctzll(nove);
                    fronta.push_back({soused, kroku + 1});
                }
            }
        }
    }
    return fronta.back().kroku;
}

int nejdelsi_nejkratsi_cesta(const std::vector<Sousede>& graf) {
    int maximum = 0;
    const int pocet = static_cast<int>(graf.size());
    std::vector<int> velikostiKomponent(pocet, 0);
    std::vector<DosazenyUzel> fronta;
    fronta.reserve(pocet);
    std::vector<MaskaGrafu> nenavstivene((pocet + 63) / 64);

    for (int start = 0; start < pocet; ++start) {
        maximum = std::max(maximum, bfs(
            graf, start, velikostiKomponent[start], fronta, nenavstivene));
        if (velikostiKomponent[start] == 0) {
            // První prohledání našlo celou komponentu. Další BFS v ní může
            // skončit, jakmile už je všech známých členů ve frontě.
            for (const auto& dosazeny : fronta) {
                velikostiKomponent[dosazeny.uzel] = static_cast<int>(fronta.size());
            }
        }
    }
    return maximum;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int limit, pocetSlov;
    if (!(std::cin >> limit >> pocetSlov)) {
        return 0;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::vector<Slovo> slova;
    slova.reserve(pocetSlov);
    for (int i = 0; i < pocetSlov; ++i) {
        std::string slovo;
        std::getline(std::cin, slovo);
        if (!slovo.empty() && slovo.back() == '\r') {
            slovo.pop_back();
        }
        slova.emplace_back(slovo);
    }

    std::cout << nejdelsi_nejkratsi_cesta(sestroj_graf(slova, limit)) << '\n';
}
