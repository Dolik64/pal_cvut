#include <bits/stdc++.h>
using namespace std;
using Nabidka = pair<long long, int>; // (cena, identifikátor)
using MinFronta = priority_queue<Nabidka, vector<Nabidka>, greater<Nabidka>>;
int main() {
    MinFronta fronta;
    // Nejlepší známá cena každého prvku; identifikátory jsou od nuly.
    vector<long long> nejlepsi(3, LLONG_MAX);
    auto nabidni = [&](int id, long long cena) {
        if (cena < nejlepsi[id]) {
            nejlepsi[id] = cena;
            fronta.push({cena, id});
        }
    };
    // ZMĚŇ: sem patří nabídky z tvého algoritmu.
    nabidni(0, 9); nabidni(1, 4); nabidni(0, 2);
    while (!fronta.empty()) {
        auto [cena, id] = fronta.top();
        fronta.pop();
        if (cena != nejlepsi[id]) continue; // Stará nabídka 9 už neplatí.
        cout << id << ' ' << cena << '\n'; // 0 2, potom 1 4
        // ZMĚŇ: zde zpracuj vybraný prvek a případně přidej další nabídky.
    }
}
