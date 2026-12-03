#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

using Int = long long;

int mezPrvocisel(Int maxModul, int ruznychPrvocisel) {
    Int odmocnina = static_cast<Int>(sqrt(static_cast<double>(maxModul)));
    if (ruznychPrvocisel == 1) {
        return static_cast<int>(odmocnina);
    }
    constexpr array<int, 7> nejmensiPrvocisla{2, 3, 5, 7, 11, 13, 17};
    Int nejmensiZaklad = 1;
    for (int i = 0; i < ruznychPrvocisel - 1; ++i) {
        nejmensiZaklad *= nejmensiPrvocisla[i];
    }
    // Faktory do odmocniny mohou mít ve výsledku vyšší exponent. Větší
    // prvočíslo p může mít jen exponent 1. Pak musí být v M/p rezerva
    // pro násobitel A: alespoň jedno liché q^2 nebo 2^3.
    Int nejmensiZbytek = max(8LL, 3 * nejmensiZaklad);
    return static_cast<int>(max(odmocnina, maxModul / nejmensiZbytek));
}

vector<int> pripravPrvocisla(int mez, Int rozdil) {
    // Číslo 2 řešíme zvlášť. Pro liché číslo p je index v sítu p/2.
    vector<bool> slozene(mez / 2 + 1, false);
    for (int p = 3; p <= mez / p; p += 2) {
        if (!slozene[p / 2]) {
            for (int nasobek = p * p; nasobek <= mez; nasobek += 2 * p) {
                slozene[nasobek / 2] = true;
            }
        }
    }
    vector<int> vysledek;
    if (mez >= 2 && rozdil % 2 != 0) {
        vysledek.push_back(2);
    }
    for (int p = 3; p <= mez; p += 2) {
        // Pro faktor p modulu musí platit C = x1 - x0 modulo p.
        if (!slozene[p / 2] && rozdil % p != 0) {
            vysledek.push_back(p);
        }
    }
    return vysledek;
}

bool dovolujeA(int prvocislo, int exponent) {
    // M musí být větší než nejmenší možné A. U dvojky se jeden exponent
    // navíc spotřebuje na podmínku, že A - 1 musí být dělitelné čtyřmi.
    return exponent >= (prvocislo == 2 ? 3 : 2);
}

struct PocitadloGeneratoru {
    const vector<int>& prvocisla;
    Int minModul, maxModul;

    Int posledniPrvocislo(int zacatek, Int castModulu, bool maRezervu) const {
        Int pocet = 0;
        Int maxMocnina = maxModul / castModulu;
        if (maRezervu) {
            // Exponent 1 už vyhovuje. Velká prvočísla spočítáme naráz
            // dvěma binárními hledáními v seřazeném seznamu.
            Int minMocnina = (minModul + castModulu - 1) / castModulu;
            auto od = lower_bound(prvocisla.begin() + zacatek, prvocisla.end(), minMocnina);
            auto doMeze = upper_bound(od, prvocisla.end(), maxMocnina);
            pocet += doMeze - od;
        }
        for (int i = zacatek; i < static_cast<int>(prvocisla.size()); ++i) {
            int p = prvocisla[i];
            if (p > maxMocnina / p) {
                break;
            }
            Int mocnina = Int(p) * p;
            for (int exponent = 2; mocnina <= maxMocnina; ++exponent) {
                if ((maRezervu || dovolujeA(p, exponent)) && castModulu * mocnina >= minModul) {
                    ++pocet;
                }
                if (mocnina > maxMocnina / p) {
                    break;
                }
                mocnina *= p;
            }
        }
        return pocet;
    }

    Int spocitej(int zacatek, int zbyva, Int castModulu, bool maRezervu) const {
        if (zbyva == 1) {
            return posledniPrvocislo(zacatek, castModulu, maRezervu);
        }

        Int pocet = 0;
        int posledniIndex = static_cast<int>(prvocisla.size()) - zbyva;
        for (int i = zacatek; i <= posledniIndex; ++i) {
            int p = prvocisla[i];
            // Za vybraným prvočíslem ještě potřebujeme zbyva - 1 různých.
            // Jejich nejmenší možné hodnoty stačí k ořezání příliš velkých větví.
            Int maxMocnina = maxModul / castModulu;
            for (int j = 1; j < zbyva; ++j) {
                maxMocnina /= prvocisla[i + j];
            }
            if (p > maxMocnina) {
                break;
            }
            Int mocnina = p;
            for (int exponent = 1; mocnina <= maxMocnina; ++exponent) {
                pocet += spocitej(i + 1, zbyva - 1, castModulu * mocnina,
                                  maRezervu || dovolujeA(p, exponent));
                if (mocnina > maxMocnina / p) {
                    break;
                }
                mocnina *= p;
            }
        }
        return pocet;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int ruznychPrvocisel;
    Int maxModul, x0, x1;
    if (!(cin >> ruznychPrvocisel >> maxModul >> x0 >> x1)) {
        return 0;
    }
    if (x0 == x1) {
        // Plná perioda s M >= 2 by měla v prvním kroku změnit stav.
        cout << 0 << '\n';
        return 0;
    }
    int mez = mezPrvocisel(maxModul, ruznychPrvocisel);
    vector<int> prvocisla = pripravPrvocisla(mez, x1 - x0);
    PocitadloGeneratoru pocitadlo{prvocisla, max(x0, x1) + 1, maxModul};
    cout << pocitadlo.spocitej(0, ruznychPrvocisel, 1, false) << '\n';
}
