#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

struct Slovo {
    int delka;
    std::vector<std::uint64_t> bloky;

    explicit Slovo(const std::string& znaky)
        : delka(static_cast<int>(znaky.size())), bloky((delka + 7) / 8, 0) {
        std::memcpy(bloky.data(), znaky.data(), znaky.size());
    }
};

int stejnych_znaku(std::uint64_t rozdil) {
    // Po XOR má shodná dvojice bajtů hodnotu 0. U písmen a-z je
    // rozdíl vždy menší než 128. Přičtení 127 v každém bajtu tedy
    // nastaví horní bit právě tam, kde se znaky liší, bez přenosů
    // do vedlejšího bajtu. Obrátíme bity a spočítáme shody.
    constexpr std::uint64_t sedmBitu = 0x7f7f7f7f7f7f7f7fULL;
    constexpr std::uint64_t horniBity = 0x8080808080808080ULL;
    return __builtin_popcountll(~(rozdil + sedmBitu) & horniBity);
}

int hamming(const Slovo& slovo, const char* text) {
    int shody = 0;
    int plneBloky = slovo.delka / 8;
    for (int blok = 0; blok < plneBloky; ++blok) {
        std::uint64_t znaky;
        std::memcpy(&znaky, text + 8 * blok, sizeof(znaky));
        shody += stejnych_znaku(znaky ^ slovo.bloky[blok]);
    }
    int zbytek = slovo.delka % 8;
    if (zbytek != 0) {
        std::uint64_t znaky = 0;
        std::memcpy(&znaky, text + 8 * plneBloky, zbytek);
        // I doplněné nuly se shodují. Odečteme jejich počet.
        shody += stejnych_znaku(znaky ^ slovo.bloky.back()) - (8 - zbytek);
    }
    return slovo.delka - shody;
}

int nejmensi_cena(const std::string& text, const std::vector<Slovo>& slovnik, int hranice) {
    const int delkaTextu = static_cast<int>(text.size());
    const int nedosazitelne = delkaTextu + 1;
    std::vector<int> cenaSlovem(delkaTextu + 1, nedosazitelne);
    std::vector<int> cenaKratkymDilem(delkaTextu + 1, nedosazitelne);
    cenaSlovem[delkaTextu] = cenaKratkymDilem[delkaTextu] = 0;

    // Při výpočtu od konce dopředu už známe cenu všeho za aktuálním dílem.
    for (int zacatek = delkaTextu - 1; zacatek >= 0; --zacatek) {
        for (const Slovo& slovo : slovnik) {
            int dalsi = zacatek + slovo.delka;
            if (dalsi > delkaTextu) {
                continue;
            }
            int cenaZbytku = std::min(cenaSlovem[dalsi], cenaKratkymDilem[dalsi]);
            int zmeny = hamming(slovo, text.data() + zacatek);
            cenaSlovem[zacatek] = std::min(cenaSlovem[zacatek], zmeny + cenaZbytku);
        }
        int nejdelsi = std::min(hranice - 1, delkaTextu - zacatek);
        for (int delka = 1; delka <= nejdelsi; ++delka) {
            // Za krátkým dílem smí následovat jen slovo nebo konec textu.
            cenaKratkymDilem[zacatek] = std::min(
                cenaKratkymDilem[zacatek], 1 + cenaSlovem[zacatek + delka]);
        }
    }
    return std::min(cenaSlovem[0], cenaKratkymDilem[0]);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int pocetSlov, hranice;
    if (!(std::cin >> pocetSlov >> hranice)) {
        return 0;
    }
    std::vector<std::string> vstupniSlova(pocetSlov);
    for (auto& slovo : vstupniSlova) {
        std::cin >> slovo;
    }
    std::sort(vstupniSlova.begin(), vstupniSlova.end());
    vstupniSlova.erase(
        std::unique(vstupniSlova.begin(), vstupniSlova.end()), vstupniSlova.end());

    std::string text;
    std::cin >> text;
    std::vector<Slovo> slovnik;
    slovnik.reserve(vstupniSlova.size());
    for (const auto& slovo : vstupniSlova) {
        slovnik.emplace_back(slovo);
    }
    std::cout << nejmensi_cena(text, slovnik, hranice) << '\n';
}
