#include <bits/stdc++.h>
using namespace std;

// A: Jednou připrav pole. Duplicity ponecháváme, protože je počítáme.
void priprav(vector<int>& hodnoty) {
    sort(hodnoty.begin(), hodnoty.end());
}
// B: Pole musí být seřazené funkcí priprav.
int pocetVIntervalu(const vector<int>& hodnoty, int od, int do_) {
    if (od > do_) return 0;
    return upper_bound(hodnoty.begin(), hodnoty.end(), do_)
         - lower_bound(hodnoty.begin(), hodnoty.end(), od);
}
bool obsahuje(const vector<int>& hodnoty, int hledane) {
    return binary_search(hodnoty.begin(), hodnoty.end(), hledane);
}
int main() {
    // ZMĚŇ: místo těchto hodnot načti čísla ze zadání.
    vector<int> hodnoty = {9, 2, 5, 2};
    priprav(hodnoty);
    cout << pocetVIntervalu(hodnoty, 2, 5) << '\n'; // 3
    cout << obsahuje(hodnoty, 4) << '\n';           // 0 = není tam
}
