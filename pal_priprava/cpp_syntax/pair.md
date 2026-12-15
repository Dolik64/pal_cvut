# std::pair — dvojice hodnot

[← Přehled syntaxe C++](index.md)

`std::pair<A, B>` z hlavičky `<utility>` drží dvě hodnoty. Typy `A` a `B` se mohou lišit. Dvojice se hodí třeba na souřadnice `(x, y)`, hranu `(cíl, váha)` nebo položku haldy `(vzdálenost, vrchol)`.

| Co chceš udělat | Zápis |
| --- | --- |
| Vytvořit dvojici s danými typy | `std::pair<int, long long> hrana{3, 10};` |
| Nechat typy odvodit | `auto p = std::make_pair(3, 10LL);` |
| Přečíst a změnit složku | `int cil = hrana.first;` a `hrana.second += 5;` |
| Nahradit obě hodnoty | `hrana = {4, 20};` |
| Rozbalit do dvou kopií (C++17) | `auto [cil, vaha] = hrana;` |
| Rozbalit s přístupem k původním hodnotám | `auto& [cil, vaha] = hrana;` |
| Porovnat dvojice | `a == b`, `a != b`, `a < b` |
| Vyměnit obsah dvou dvojic stejného typu | `a.swap(b);` |

U `==` se musí shodovat obě složky. Operátor `<` porovnává nejdřív `.first`. Při shodě rozhodne `.second`. Tímto pořadím se řídí i `std::sort` bez vlastního komparátoru.

## Vektor dvojic a řazení

```cpp
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    // Každá položka je {cíl, váha}.
    std::vector<std::pair<int, long long>> hrany{{2, 8}, {1, 10}, {2, 3}};
    hrany.emplace_back(3, 1);  // Vytvoří dvojici přímo ve vektoru.
    hrany[0].second += 1;      // První hrana má teď váhu 9.

    std::sort(hrany.begin(), hrany.end());
    for (const auto& [cil, vaha] : hrany) {
        std::cout << cil << ' ' << vaha << '\n';
    }
}
```

Program vypíše dvojice `1 10`, `2 3`, `2 9` a `3 1`, každou na vlastní řádek. Pro řazení podle váhy můžeš použít komparátor `[](const auto& a, const auto& b) { return a.second < b.second; }` jako třetí argument `std::sort`.

V [grafovém modulu](../sablony/grafy.hpp) drží `pal::WGraph` pro každý vrchol seznam dvojic `{cíl, váha}`. Zápis `graf[u].push_back({v, 7});` přidá orientovanou hranu z `u` do `v` s váhou 7.
