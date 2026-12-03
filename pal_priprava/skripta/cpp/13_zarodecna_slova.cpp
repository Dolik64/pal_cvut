#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Automat {
    vector<array<vector<int>, 26>> predchudci;
    vector<int> koncoveStavy;
};

Automat nactiAutomat() {
    int stavy, prechody;
    cin >> stavy >> prechody;
    Automat automat;
    automat.predchudci.resize(stavy);
    for (int i = 0; i < prechody; ++i) {
        int odkud, kam;
        char znak;
        cin >> odkud >> znak >> kam;
        // Jdeme od konce slova, proto si ukládáme hrany opačným směrem.
        automat.predchudci[kam][znak - 'a'].push_back(odkud);
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string radek;
    getline(cin, radek);
    istringstream vstup(radek);
    for (int stav; vstup >> stav;) {
        automat.koncoveStavy.push_back(stav);
    }
    return automat;
}

string najdiSlovo(const Automat& prvni, const Automat& druhy, const string& abeceda) {
    const int sirka = static_cast<int>(druhy.predchudci.size());
    const int dvojic = static_cast<int>(prvni.predchudci.size()) * sirka;
    // Dvojice stavů (levy, pravy) má číslo levy * sirka + pravy.
    vector<int> dalsi(dvojic, -1);
    vector<char> znakDoDalsiho(dvojic);
    vector<int> vrstva;
    for (int levy : prvni.koncoveStavy) {
        for (int pravy : druhy.koncoveStavy) {
            int dvojice = levy * sirka + pravy;
            dalsi[dvojice] = dvojice;
            vrstva.push_back(dvojice);
        }
    }

    vector<int> dalsiVrstva;
    while (!vrstva.empty() && dalsi[0] == -1) {
        // Všechny dvojice v jedné vrstvě mají stejně dlouhé nejlepší pokračování.
        // Zkoušíme stejný znak před všemi těmito pokračováními, teprve pak další znak.
        for (char znak : abeceda) {
            for (int cil : vrstva) {
                const auto& levePred = prvni.predchudci[cil / sirka][znak - 'a'];
                const auto& pravePred = druhy.predchudci[cil % sirka][znak - 'a'];
                if (pravePred.empty()) {
                    continue;
                }
                for (int levy : levePred) {
                    for (int pravy : pravePred) {
                        int pred = levy * sirka + pravy;
                        if (dalsi[pred] != -1) {
                            continue;
                        }
                        // Poprvé znamená nejkratším a při shodě délek
                        // lexikograficky nejmenším slovem.
                        dalsi[pred] = cil;
                        znakDoDalsiho[pred] = znak;
                        dalsiVrstva.push_back(pred);
                    }
                }
            }
            if (dalsi[0] != -1) {
                break;
            }
        }
        vrstva.swap(dalsiVrstva);
        dalsiVrstva.clear();
    }

    string slovo;
    if (dalsi[0] != -1) {
        for (int dvojice = 0; dalsi[dvojice] != dvojice; dvojice = dalsi[dvojice]) {
            slovo += znakDoDalsiho[dvojice];
        }
    }
    return slovo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string abeceda;
    if (!(cin >> abeceda)) {
        return 0;
    }
    sort(abeceda.begin(), abeceda.end());
    Automat prvni = nactiAutomat();
    Automat druhy = nactiAutomat();
    cout << najdiSlovo(prvni, druhy, abeceda) << '\n';
}
