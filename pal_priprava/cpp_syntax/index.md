# C++ syntaxe

Rychlý přehled zápisu v C++17 pro úlohy v PAL. Každý blok s `int main()` je samostatný program a můžeš ho zkopírovat do `pokus.cpp`.

| Kapitola | Co v ní najdeš |
| --- | --- |
| [Základní zápis](zaklady.md) | Typy, vstup a výstup, podmínky, cykly, funkce, reference a `struct` |
| [std::pair](pair.md) | Vytvoření dvojice, `.first` a `.second`, rozbalení, porovnání, řazení a vážená hrana |
| [Kontejnery a STL](kontejnery.md) | `vector`, `string`, `set`, `map`, fronta, halda, `sort` a `lower_bound` |

Příklad přelož a spusť ve složce se souborem.

```bash
g++ -std=c++17 -Wall -Wextra pokus.cpp -o pokus
./pokus
```

[Jak na syntaxi navazují moduly pal::](../SABLONY.md)
