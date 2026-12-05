# 12 · Produkt automatů a více podmínek najednou

## A — Rozhodni variantu

- Chci slovo v obou jazycích → použij `product(a, b, '&')`.
- Chci slovo alespoň v jednom jazyce → použij `product(a, b, '|')`.
- Chci slovo v A, které B odmítá → použij `product(a, b, '-')`. Pro rozdíl opačným směrem prohoď argumenty.
- Chci zjistit, zda jsou dva jazyky různé → hledej slovo v A bez B a potom v B bez A. Nalezené slovo je svědek rozdílu. Pro skutečně nejkratší svědectví porovnej výsledky podle délky a při shodě podle indexů znaků.

## B — Připrav vstup

Pro oba DFA zvol stejnou seřazenou abecedu, například `"ab"`. Připrav `a.go` a `b.go` jako tabulky `n × sigma` a `m × sigma` s výchozí hodnotou `-1`. Pro přechod z `u` do `v` po znaku `c` vyplň `go[u][c] = v;`. Zadej start a vytvoř pro každý stav příznak `final[u]`, kde 1 označuje přijímající stav.

Máš-li NFA, nejprve jej [determinizuj](automaty.md). Chybějící přechody obou DFA doplní program do nepřijímajících pastí. Díky tomu může například v režimu sjednocení první automat už odmítat, zatímco druhý sleduje zbytek slova.

## C — Zkopíruj tento program

<!-- CPP: postupy/produkt.cpp -->

## D — Zavolej, uprav a vypiš

V `main` dosaď skutečné tabulky, abecedu a režim. `DFA combined = product(a, b, '&');` vytvoří automat s přechody a příznaky. `auto slovo = shortest_word(combined);` vrátí minimum podle délky a při shodě podle abecedy. Pokud `!slovo`, žádné takové slovo neexistuje. Když `slovo->empty()`, je svědkem epsilon. Hodnoty ve výsledku převeď přes `abeceda[c]`. Ukázka „sudý počet a a zároveň obsahuje b“ vypíše `b`.

V produktu je stav dvojice `(u,v)`: po stejném znaku posuň oba automaty a z jejich příznaků spočítej nový příznak. Program sestavuje všechny dvojice, takže potřebuje `O(n·m·(1+sigma))` času a paměti. Při velkém součinu generuj dvojice až při jejich objevení. U grafu s označenými hranami má dvojice tvar `(vrchol, stav DFA)`; pro jednotkovou cenu použij BFS, pro nezáporné různé ceny Dijkstrův algoritmus.

[Lexicographic Word](../karty/lexicographic_word.md) · [Materiály k produktu](../zdroje/prednasky/paska09.pdf#page=4)
