# Kontejnery a STL

[← Přehled syntaxe C++](index.md)

| Kontejner a hlavička | Běžné operace |
| --- | --- |
| `std::vector<int> v` · `<vector>` | `v.push_back(x)`, `v[i]` od indexu 0, `v.size()`, `v.back()`, `v.pop_back()` |
| `std::string s` · `<string>` | `s[i]`, `s.size()`, `s += "abc"`, `s.substr(zacatek, delka)` |
| `std::set<int> s` · `<set>` | `s.insert(x)`, `s.erase(x)`, `s.count(x)` vrací 0 nebo 1. Prvky jsou seřazené a jedinečné. |
| `std::map<int, int> cetnost` · `<map>` | `++cetnost[x]` počítá výskyty. `cetnost[x]` u nového klíče vloží hodnotu 0. Pro hledání bez vložení použij `cetnost.find(x)`. |
| `std::queue<int> q` · `<queue>` | `q.push(x)` přidá prvek dozadu, `q.front()` přečte první, `q.pop()` ho odebere. Hodí se pro BFS. |
| `std::priority_queue<int> h` · `<queue>` | `h.push(x)`, `h.top()` a `h.pop()`. Nahoře je ve výchozím nastavení největší prvek. |

Před čtením přes `front()`, `back()` nebo `top()` zkontroluj `empty()`. `pop()` prvek pouze odebere, proto jeho hodnotu přečti předem.

## Řazení a hledání v seřazeném vektoru

`begin()` označuje začátek rozsahu a `end()` pozici za posledním prvkem. `std::lower_bound` ze `<algorithm>` vrátí v seřazeném rozsahu první pozici s hodnotou větší nebo rovnou hledané hodnotě, případně `end()`.

```cpp
#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::vector<int> v{8, 2, 5, 5};
    std::sort(v.begin(), v.end());

    auto it = std::lower_bound(v.begin(), v.end(), 5);
    if (it != v.end() && *it == 5) {
        std::cout << "Prvni index hodnoty 5: " << it - v.begin() << '\n';
    }

    // Min-halda podle {vzdálenost, vrchol}, např. pro Dijkstrův algoritmus.
    using Polozka = std::pair<long long, int>;
    std::priority_queue<Polozka, std::vector<Polozka>, std::greater<Polozka>> halda;
    halda.emplace(9, 2);
    halda.emplace(3, 1);

    auto [vzdalenost, vrchol] = halda.top();
    halda.pop();
    std::cout << vzdalenost << ' ' << vrchol << '\n';  // 3 1
}
```

`it - v.begin()` je index ve vektoru. Ve `std::set` nebo `std::map` používej jejich vlastní `lower_bound`.
