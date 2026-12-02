#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <iomanip>
#include <limits>

using namespace std;

int main() {
    ios::sync_with_stdio(false); // vypne synchronizaci s C stdio
    cin.tie(nullptr); // cin nemusí před čtením vyprazdňovat cout
    
    
    int n, m;
    cin >> n >> m;

    //n vertice 
    // m edges

    vector<pair<int, int>> pairs(m);

    for (int i = 0; i < m; ++i) {
        cin >> pairs[i].first >> pairs[i].second;
    }

    //je potreba zjistit kolik ma graf tech cyklickych hran
    int validni_hrany = n - 1;
    int redundant = m - (n - 1);
    // graf ma 5 vrcholu a 4 hrany
    // 1. Načtení vstupu
    // 2. Zpracování dat
    // 3. Výpočet výsledku
    // 4. Výpis výsledku

    return 0;
}