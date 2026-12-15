# Základní zápis v C++17

[← Přehled syntaxe C++](index.md)

| Potřebuješ | Zápis a význam |
| --- | --- |
| Celé číslo, větší součet | `int n = 0;`, `long long soucet = 0;` |
| Pravdivostní hodnotu, znak, text | `bool nalezeno = false;`, `char znak = 'a';`, `std::string text = "abc";` |
| Výpočet | `+`, `-`, `*`, `/`, `%`. Pro kladná celá čísla `7 / 2 == 3` a `7 % 2 == 1`. |
| Podmínku | `if (x == 0) { ... } else { ... }`. `=` přiřazuje, `==` porovnává. |
| Složenou podmínku | `&&` znamená „a zároveň“, `||` „nebo“, `!` negaci. |
| Cyklus s indexem | `for (int i = 0; i < n; ++i) { ... }` |
| Cyklus přes prvky | `for (int x : hodnoty) { ... }`. `x` je kopie prvku. |
| Cyklus s podmínkou | `while (podminka) { ... }`. `break;` ukončí cyklus, `continue;` přeskočí zbytek iterace. |
| Vlastní datový typ | `struct Hrana { int cil; long long vaha; };`, potom `Hrana h{2, 5};` a `h.vaha`. |

`auto` odvodí typ z výrazu za `=`. V deklaraci `auto& x` je `x` druhé jméno pro původní hodnotu, takže zápis přes `x` změní originál. `const auto& x` ho zpřístupní pro čtení bez kopírování.

## Vstup, funkce a výstup

Program načte `n` a pak `n` čísel. Funkce přijímá vektor přes `const&`, protože ho potřebuje jen číst.

```cpp
#include <iostream>
#include <vector>

long long soucet_kladnych(const std::vector<int>& hodnoty) {
    long long soucet = 0;
    for (int x : hodnoty) {
        if (x > 0) {
            soucet += x;
        }
    }
    return soucet;
}

int main() {
    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    std::vector<int> hodnoty(n);
    for (int& x : hodnoty) {
        if (!(std::cin >> x)) {
            return 0;
        }
    }
    std::cout << soucet_kladnych(hodnoty) << '\n';
}
```

Pro vstup `4 10 -3 2 0` dostaneš `12`. `std::cin >> x` přeskočí mezery a nové řádky. Pro načtení celého řádku včetně mezer použij `std::getline(std::cin, text)` z `<string>`. Pokud předtím proběhlo čtení pomocí `>>`, může na vstupu ještě zbývat konec řádku.

Typ výrazu rozhoduje o přetečení ještě před uložením výsledku. Pro součin dvou `int` použij `1LL * a * b`, když se výsledek má počítat jako `long long`.
