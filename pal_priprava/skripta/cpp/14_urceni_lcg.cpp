#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

using namespace std;

using Int = long long;
using VelkeCislo = __int128_t;

Int zbytek(VelkeCislo cislo, Int modul) {
    // C++ má u záporné hodnoty záporný zbytek. Chceme interval [0, modul).
    Int vysledek = static_cast<Int>(cislo % modul);
    return vysledek < 0 ? vysledek + modul : vysledek;
}

VelkeCislo nejvetsiSpolecnyDelitel(VelkeCislo prvni, VelkeCislo druhe) {
    if (druhe < 0) {
        druhe = -druhe;
    }
    while (druhe != 0) {
        VelkeCislo zbytekPoDeleni = prvni % druhe;
        prvni = druhe;
        druhe = zbytekPoDeleni;
    }
    return prvni;
}

Int inverze(Int cislo, Int modul) {
    Int predchoziZbytek = cislo;
    Int aktualniZbytek = modul;
    VelkeCislo predchoziKoeficient = 1;
    VelkeCislo aktualniKoeficient = 0;
    while (aktualniZbytek != 0) {
        // Koeficient sleduje, kolikrát se v příslušném zbytku použilo cislo.
        Int podil = predchoziZbytek / aktualniZbytek;
        Int dalsiZbytek = predchoziZbytek % aktualniZbytek;
        VelkeCislo dalsiKoeficient = predchoziKoeficient - podil * aktualniKoeficient;
        predchoziZbytek = aktualniZbytek;
        aktualniZbytek = dalsiZbytek;
        predchoziKoeficient = aktualniKoeficient;
        aktualniKoeficient = dalsiKoeficient;
    }
    return zbytek(predchoziKoeficient, modul);
}

vector<int> vyberPrvocisla(int mezPrvocisel, const vector<Int>& rozdily) {
    // Pokud d[i+1] = A*d[i] modulo M, pak M dělí d[i-1]*d[i+1] - d[i]^2.
    VelkeCislo delitelnyModulem = 0;
    for (size_t i = 1; i + 1 < rozdily.size(); ++i) {
        VelkeCislo determinant = VelkeCislo(rozdily[i - 1]) * rozdily[i + 1]
                               - VelkeCislo(rozdily[i]) * rozdily[i];
        delitelnyModulem = nejvetsiSpolecnyDelitel(delitelnyModulem, determinant);
    }

    vector<bool> slozene(mezPrvocisel + 1, false);
    vector<int> kandidati;
    for (int p = 2; p <= mezPrvocisel; ++p) {
        if (slozene[p]) {
            continue;
        }
        for (int nasobek = p * p; nasobek <= mezPrvocisel; nasobek += p) {
            slozene[nasobek] = true;
        }
        // Pro každý pravý faktor p platí d[0] = C modulo p a A = 1 modulo p.
        if (p >= 5 && delitelnyModulem % (p * p) == 0 && rozdily[0] % p != 0
            && (rozdily[1] - rozdily[0]) % p == 0) {
            kandidati.push_back(p);
        }
    }
    return kandidati;
}

struct HledaniGeneratoru {
    const vector<Int>& posloupnost;
    const vector<Int>& rozdily;
    const vector<int>& prvocisla;
    Int maximumModulu;
    Int maximumPosloupnosti;

    bool vyzkousejModul(Int soucin, Int modul) const {
        // Filtr prvočísel zaručuje, že rozdily[0] a modul jsou nesoudělné.
        Int a = zbytek(VelkeCislo(rozdily[1]) * inverze(zbytek(rozdily[0], modul), modul), modul);
        if ((a - 1) % soucin != 0) {
            return false;
        }
        Int c = zbytek(posloupnost[1] - VelkeCislo(a) * posloupnost[0], modul);
        // Z a = 1 modulo soucin plyne c = rozdily[0] modulo soucin.
        // Vybraná prvočísla rozdil nedělí, takže c a modul jsou nesoudělné.
        for (size_t i = 1; i < posloupnost.size(); ++i) {
            if (zbytek(VelkeCislo(a) * posloupnost[i - 1] + c, modul) != posloupnost[i]) {
                return false;
            }
        }
        cout << a << ' ' << c << ' ' << modul << '\n';
        return true;
    }

    bool hledej(int pocetZbyvajicich, Int soucin) const {
        // Zkoušíme různá prvočísla v sestupném pořadí a každé nanejvýš jednou.
        for (int i = pocetZbyvajicich - 1; i >= 0; --i) {
            Int nove = soucin * prvocisla[i];
            if (nove > maximumModulu / nove) {
                continue;
            }
            Int modul = nove * nove;
            if (modul > maximumPosloupnosti && vyzkousejModul(nove, modul)) {
                return true;
            }
            if (hledej(i, nove)) {
                return true;
            }
        }
        return false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int mezPrvocisel, delka;
    Int maximumModulu;
    if (!(cin >> mezPrvocisel >> maximumModulu >> delka)) {
        return 0;
    }
    vector<Int> posloupnost(delka);
    for (Int& cislo : posloupnost) {
        cin >> cislo;
    }
    vector<Int> rozdily;
    for (size_t i = 1; i < posloupnost.size(); ++i) {
        rozdily.push_back(posloupnost[i] - posloupnost[i - 1]);
    }
    vector<int> prvocisla = vyberPrvocisla(mezPrvocisel, rozdily);
    Int maximumPosloupnosti = *max_element(posloupnost.begin(), posloupnost.end());
    HledaniGeneratoru hledani{posloupnost, rozdily, prvocisla, maximumModulu, maximumPosloupnosti};
    hledani.hledej(static_cast<int>(prvocisla.size()), 1);
}
