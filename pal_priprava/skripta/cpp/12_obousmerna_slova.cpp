#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

using Prechody = vector<array<vector<int>, 26>>;

string najdiSlovo(const Prechody& dopredu, const Prechody& dozadu,
                  const vector<bool>& koncovy, int velikostAbecedy) {
    const int stavy = static_cast<int>(koncovy.size());
    const int dvojic = stavy * stavy;
    // Dvojice (levy, pravy) má číslo levy * stavy + pravy.
    // Vlevo čteme původní automat, vpravo automat s obrácenými hranami.
    vector<int> dalsi(dvojic, -1);
    vector<char> znakDoDalsiho(dvojic);
    vector<int> vrstva;

    // Obrácený automat má jediný koncový stav 0. Začínáme ve všech (F, 0).
    for (int stav = 0; stav < stavy; ++stav) {
        if (koncovy[stav]) {
            int dvojice = stav * stavy;
            dalsi[dvojice] = dvojice;
            vrstva.push_back(dvojice);
        }
    }

    // Sdílíme část zpětného kroku. Když už jsme pro (znak, pravy, levyPred)
    // prošli všechny možné pravé předchůdce, podruhé by nepřibyla žádná dvojice.
    vector<unsigned char> vyzkouseno(velikostAbecedy * dvojic, 0);
    vector<int> dalsiVrstva;
    while (!vrstva.empty()) {
        // Vrstvu tvoří dvojice se stejně dlouhými řešeními v pořadí podle slov.
        // Nejprve přidáváme nejmenší první písmeno PŘED celou vrstvu slov.
        for (int pismeno = 0; pismeno < velikostAbecedy; ++pismeno) {
            for (int cil : vrstva) {
                int levy = cil / stavy;
                int pravy = cil % stavy;
                const auto& pravePred = dopredu[pravy][pismeno];
                if (pravePred.empty()) {
                    continue;
                }
                int skupina = (pismeno * stavy + pravy) * stavy;
                for (int levyPred : dozadu[levy][pismeno]) {
                    if (vyzkouseno[skupina + levyPred]) {
                        continue;
                    }
                    vyzkouseno[skupina + levyPred] = 1;
                    for (int pravyPred : pravePred) {
                        int pred = levyPred * stavy + pravyPred;
                        if (dalsi[pred] != -1) {
                            continue;
                        }
                        dalsi[pred] = cil;
                        znakDoDalsiho[pred] = static_cast<char>('a' + pismeno);
                        // Počáteční dvojice mají tvar (0, F).
                        if (levyPred == 0 && koncovy[pravyPred]) {
                            string slovo;
                            for (int dvojice = pred; dalsi[dvojice] != dvojice;
                                 dvojice = dalsi[dvojice]) {
                                slovo += znakDoDalsiho[dvojice];
                            }
                            return slovo;
                        }
                        dalsiVrstva.push_back(pred);
                    }
                }
            }
        }
        vrstva.swap(dalsiVrstva);
        dalsiVrstva.clear();
    }
    return ""; // Zadání zaručuje existenci řešení.
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int stavy, velikostAbecedy;
    if (!(cin >> stavy >> velikostAbecedy)) {
        return 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Prechody dopredu(stavy), dozadu(stavy);
    vector<bool> koncovy(stavy, false);
    for (int radek = 0; radek < stavy; ++radek) {
        string popis;
        getline(cin, popis);
        istringstream vstup(popis);
        int stav;
        char oznaceni;
        vstup >> stav >> oznaceni;
        koncovy[stav] = (oznaceni == 'F');
        string token;
        int pismeno = 0;
        while (vstup >> token) {
            if (isdigit(static_cast<unsigned char>(token[0]))) {
                int cil = stoi(token);
                dopredu[stav][pismeno].push_back(cil);
                dozadu[cil][pismeno].push_back(stav);
            } else {
                pismeno = token[0] - 'a';
            }
        }
    }
    // Pokud je 0 koncový stav, přijímáme prázdné slovo v obou směrech.
    cout << (koncovy[0] ? "" : najdiSlovo(dopredu, dozadu, koncovy, velikostAbecedy))
         << '\n';
}
