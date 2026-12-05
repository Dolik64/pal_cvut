# 11 · DFA, NFA, epsilon a determinizace

## A — Rozhodni variantu

- **DFA** má pro každý stav a znak nejvýše jeden možný cíl. Pro pouhé rozhodnutí o přijetí použij `accepts(d, word)`.
- **NFA** má pro jeden znak libovolný počet cílů. Může mít také epsilon hrany, které nespotřebují znak. Pro přijetí jednoho slova použij přímo `accepts(a, word)`. Funkce po každém znaku udržuje všechny aktivní stavy a přidá i stavy dosažitelné epsilon hranami.
- **Podmnožinová konstrukce** se hodí, když potřebuješ úplný DFA, například pro doplněk. Použij `DFA d = determinize(a);` a počítej s až `2^n` dosažitelnými množinami.

## B — Připrav vstup

Slovo předávej jako `vector<int>`, kde každé číslo označuje sloupec abecedy. Pro abecedu `ab` má slovo `ab` kód `{0, 1}`. Slovo se znakem mimo tuto abecedu odmítni před voláním funkce. Pro epsilon použij prázdný vektor.

- DFA inicializuj jako `DFA d{s, vector<vector<int>>(n, vector<int>(sigma, -1)), vector<char>(n)};`. Pro hranu z `u` po znaku `c` do `v` vyplň `d.go[u][c] = v;`. Hodnota `-1` značí chybějící přechod.
- Jak ukazuje blok `main`, u NFA vytvoř `a.go` s `n` řádky a `sigma` prázdnými vektory cílů na řádek, `a.eps` s `n` prázdnými vektory a `a.final` s `n` nulami. Zapiš `a.start = s;`, pro označenou hranu `a.go[u][c].push_back(v);`, pro epsilon hranu `a.eps[u].push_back(v);`.
- U obou nastav položku `final[u]` na 1 pro každý přijímající stav. Kódy znaků jsou od 0 do `sigma-1`, stavy od 0 do `n-1`.

## C — Zkopíruj tento program

<!-- CPP: postupy/automaty.cpp -->

## D — Zavolej, uprav a vypiš

Nahraď vstupní data v `main` vlastním načítáním. Zavolej `bool ok = accepts(a, word);` a vypiš odpověď přesně podle zadání. Ukázkový NFA přijímá `ab`, ale odmítá epsilon. Obě volání pro `ab` vrátí 1, kontrola epsilon vrátí 0.

Je-li potřeba doplněk NFA, zavolej `DFA d = determinize(a);` a poté `for (char &f : d.final) f = !f;`. Determinizace vytvoří při dosažení prázdné množiny stav pasti s vlastními smyčkami. U neúplného DFA doplň past před převrácením příznaků, například funkcí `complete` na [kartě produktu](produkt.md).

[Základy automatů](../zdroje/prednasky/automata101.pdf#page=5) · [Nejkratší slovo a konečnost](slova.md)
