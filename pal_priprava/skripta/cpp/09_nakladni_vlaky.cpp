#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void nabidni_vlaky(
    const std::string& stanice, const std::string& formace, int limit, int zacatek,
    std::vector<int>& minimum, std::vector<int>& maximum,
    std::vector<int>& predchozi, std::vector<int>& aktualni) {
    int delkaFormace = static_cast<int>(formace.size());
    int nejdelsiVlak = std::min(delkaFormace + limit, static_cast<int>(stanice.size()) - zacatek);
    const int nedosazitelne = limit + 1;
    if (nejdelsiVlak < delkaFormace - limit) {
        return;
    }

    // D[i][j] je počet změn pro prvních i znaků formace a j vagonů
    // začínajících na "zacatek". Přechody používají jen poslední dva řádky.
    for (int delkaVlaku = 0; delkaVlaku <= std::min(limit, nejdelsiVlak); ++delkaVlaku) {
        predchozi[delkaVlaku] = delkaVlaku;
    }
    if (limit < nejdelsiVlak) {
        predchozi[limit + 1] = nedosazitelne;
    }

    for (int i = 1; i <= delkaFormace; ++i) {
        int prvniSloupec = std::max(1, i - limit);
        int posledniSloupec = std::min(nejdelsiVlak, i + limit);
        // Mimo pás |i - j| <= limit bychom už překročili počet změn
        // pouhým dorovnáním délek. Stačí ohraničit právě počítaný řádek.
        aktualni[prvniSloupec - 1] = prvniSloupec == 1
            ? std::min(i, nedosazitelne) : nedosazitelne;
        if (posledniSloupec < nejdelsiVlak) {
            aktualni[posledniSloupec + 1] = nedosazitelne;
        }
        for (int j = prvniSloupec; j <= posledniSloupec; ++j) {
            int cenaPrepisu = formace[i - 1] == stanice[zacatek + j - 1] ? 0 : 1;
            aktualni[j] = std::min({
                predchozi[j] + 1,
                aktualni[j - 1] + 1,
                predchozi[j - 1] + cenaPrepisu
            });
        }
        predchozi.swap(aktualni);
    }

    for (int delkaVlaku = delkaFormace - limit; delkaVlaku <= nejdelsiVlak; ++delkaVlaku) {
        if (predchozi[delkaVlaku] <= limit) {
            int konec = zacatek + delkaVlaku;
            minimum[konec] = std::min(minimum[konec], minimum[zacatek] + 1);
            maximum[konec] = std::max(maximum[konec], maximum[zacatek] + 1);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string stanice, formace;
    int limit;
    if (!std::getline(std::cin, stanice) ||
        !std::getline(std::cin, formace) || !(std::cin >> limit)) {
        return 0;
    }
    // Přijmeme také konce řádků používané ve Windows.
    if (!stanice.empty() && stanice.back() == '\r') {
        stanice.pop_back();
    }
    if (!formace.empty() && formace.back() == '\r') {
        formace.pop_back();
    }

    int pocetVagonu = static_cast<int>(stanice.size());
    std::vector<int> minimum(pocetVagonu + 1, pocetVagonu + 1);
    std::vector<int> maximum(pocetVagonu + 1, -1);
    minimum[0] = maximum[0] = 0;

    const std::size_t sirka = formace.size() + limit + 1;
    std::vector<int> predchozi(sirka), aktualni(sirka);
    for (int zacatek = 0; zacatek < pocetVagonu; ++zacatek) {
        // Začátek je délka už přepravené části. Přeskočíme rozdělení,
        // k nimž se žádnou posloupností povolených vlaků nedostaneme.
        if (maximum[zacatek] != -1) {
            nabidni_vlaky(stanice, formace, limit, zacatek,
                          minimum, maximum, predchozi, aktualni);
        }
    }
    std::cout << minimum[pocetVagonu] << ' ' << maximum[pocetVagonu] << '\n';
}
