#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

using Int = uint64_t;
using VelkeCislo = __uint128_t;
constexpr array<Int, 9> zakladyTestu{2, 3, 5, 7, 11, 13, 17, 19, 23};

Int vynasobModulo(Int a, Int b, Int modul) {
    // Mezivýsledek může mít až 98 bitů. Rozšíření GCC má 128 bitů.
    return static_cast<Int>(VelkeCislo(a) * b % modul);
}

Int umocniModulo(Int zaklad, Int exponent, Int modul) {
    Int vysledek = 1;
    while (exponent != 0) {
        if (exponent % 2 != 0) {
            vysledek = vynasobModulo(vysledek, zaklad, modul);
        }
        exponent /= 2;
        if (exponent != 0) {
            zaklad = vynasobModulo(zaklad, zaklad, modul);
        }
    }
    return vysledek;
}

bool jePrvocislo(Int cislo) {
    // Nejmenší složené číslo, které projde pro všech devět základů,
    // je 3825123056546413051, nad mezí této úlohy. Viz https://arxiv.org/abs/1207.0063.
    if (cislo < 2) {
        return false;
    }
    for (Int p : zakladyTestu) {
        if (cislo % p == 0) {
            return cislo == p;
        }
    }

    // Millerův–Rabinův test: rozepíšeme cislo - 1 na lichou část krát mocninu 2.
    Int lichaCast = cislo - 1;
    int mocninaDvojky = 0;
    while (lichaCast % 2 == 0) {
        lichaCast /= 2;
        ++mocninaDvojky;
    }
    for (Int zaklad : zakladyTestu) {
        Int hodnota = umocniModulo(zaklad, lichaCast, cislo);
        if (hodnota == 1 || hodnota == cislo - 1) {
            continue;
        }
        for (int i = 1; i < mocninaDvojky && hodnota != cislo - 1; ++i) {
            hodnota = vynasobModulo(hodnota, hodnota, cislo);
        }
        if (hodnota != cislo - 1) {
            return false;
        }
    }
    return true;
}

Int nejmensiKoren(Int modul, Int soucinRuznych, const vector<Int>& prvocisla) {
    for (Int p : zakladyTestu) {
        if (modul != p && modul % p == 0) {
            return 0;
        }
    }
    for (Int koren = 2; koren < modul; ++koren) {
        // U většiny modulů rychle najdeme kořen nebo důkaz složenosti.
        // Pokud se to nepodaří po 2 až 23, ověříme prvočíselnost přímo.
        if (koren == 24 && !jePrvocislo(modul)) {
            return 0;
        }
        // Část exponentu je společná všem testům. Zbytek dopočítáme
        // pro každé různé prvočíslo p, které dělí M - 1.
        Int zaklad = umocniModulo(koren, (modul - 1) / soucinRuznych, modul);
        Int polovicniMocnina = umocniModulo(zaklad, soucinRuznych / 2, modul);
        if (polovicniMocnina == 1) {
            continue; // Neprošel test pro p = 2.
        }
        if (polovicniMocnina != modul - 1) {
            return 0; // Pro prvočíslo musí být tato mocnina 1 nebo -1.
        }
        bool primitivni = true;
        for (size_t i = 1; i < prvocisla.size(); ++i) {
            Int p = prvocisla[i];
            if (soucinRuznych % p == 0
                && umocniModulo(zaklad, soucinRuznych / p, modul) == 1) {
                primitivni = false;
                break;
            }
        }
        if (primitivni) {
            // Poloviční mocnina je -1, takže r^(M - 1) = 1 modulo M.
            // Testy vyloučily kratší cyklus. Cyklus délky M - 1 obsahuje
            // všechny nenulové zbytky, které tudíž musí být nesoudělné s M.
            return koren;
        }
    }
    return 0; // Pro každý zde testovaný prvočíselný modul kořen existuje.
}

struct PocitadloGeneratoru {
    const vector<Int>& prvocisla;
    Int horniMezSoucin;
    Int pocet = 0;
    Int nejvetsiKoren = 0;

    void projdiSoucin(size_t zacatek, Int soucin, Int soucinRuznych) {
        Int modul = soucin + 1;
        Int koren = nejmensiKoren(modul, soucinRuznych, prvocisla);
        if (koren != 0) {
            ++pocet;
            nejvetsiKoren = max(nejvetsiKoren, koren);
        }

        // Volíme prvočísla v neklesajícím pořadí. Stejné lze použít opakovaně.
        for (size_t i = zacatek; i < prvocisla.size(); ++i) {
            Int p = prvocisla[i];
            if (soucin > horniMezSoucin / p) {
                break;
            }
            Int ruzne = soucinRuznych % p == 0 ? soucinRuznych : soucinRuznych * p;
            projdiSoucin(i, soucin * p, ruzne);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Int maxModul, mezPrvocisel;
    if (!(cin >> maxModul >> mezPrvocisel)) {
        return 0;
    }
    constexpr array<Int, 12> vsechnaDo40{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    vector<Int> prvocisla(vsechnaDo40.begin(),
                          upper_bound(vsechnaDo40.begin(), vsechnaDo40.end(), mezPrvocisel));
    PocitadloGeneratoru pocitadlo{prvocisla, maxModul - 1};
    // M = 2 zadání vylučuje. Všechna ostatní prvočísla jsou lichá,
    // a proto v jejich součinu M - 1 musí být alespoň jedna dvojka.
    pocitadlo.projdiSoucin(0, 2, 2);
    cout << pocitadlo.pocet << ' ' << pocitadlo.nejvetsiKoren << '\n';
}
