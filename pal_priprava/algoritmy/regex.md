# 14 · Regulární výraz → NFA

## A — Rozhodni variantu

Pokud dostaneš výraz a potřebuješ rozhodnout, zda přijímá celé slovo, použij program níže. Podporuje literály z vlastní abecedy, epsilon jako `@`, závorky, sjednocení `+`, zřetězení sousedstvím a Kleeneho hvězdu `*`. Priorita je hvězda, pak zřetězení, pak sjednocení. Výraz `(ab+c)*` tedy znamená libovolný počet bloků `ab` nebo `c`.

Pokud úloha žádá nejkratší slovo nebo doplněk jazyka, použij výsledný NFA jako vstup dalších funkcí v kroku D. Pro jinou syntaxi porovnej operátory zadání s těmi výše. Zástupné znaky, třídy znaků, escapování a prázdné alternativy tenhle parser nepodporuje.

## B — Připrav vstup

Ukázka čte dva řádky. Na prvním je výraz bez oddělovacích mezer a na druhém celé testované slovo. Prázdný druhý řádek značí epsilon. Pro výraz přijímající jen epsilon zapiš na první řádek `@`. Změň `alphabet = "abc"` podle zadání. Každý literál je jeden jednobajtový znak. Znaky `@()+*` vyhraď pro konstrukci výrazu.

## C — Zkopíruj tento program

<!-- CPP: postupy/regex.cpp -->

## D — Zavolej, uprav a vypiš

- Zavolej `NFA a = Thompson(pattern, alphabet).build();`. `a.start` je start, `a.go[u][c]` obsahuje cíle po znaku `alphabet[c]`, `a.eps[u]` cíle epsilon hran a `a.final[u]` příznaky konců. Při nepodporovaném nebo neúplném výrazu vyhodí parser `invalid_argument`.
- Pro test slova použij `accepts(a, word)`. `word` je vektor indexů znaků v `alphabet`. Ukázkové načítání převede text na indexy a neznámý znak odmítne. Pro `(ab+c)*` a `abc` program vypíše `ANO`.
- Pro nejkratší slovo zkopíruj funkci `shortest_word` pro NFA z [karty slov](slova.md), přidej hlavičky `<climits>`, `<deque>`, `<optional>` a `<utility>` a zavolej `shortest_word(a)`. Pro lexikografické pořadí seřaď `alphabet` podle zadání. Pro doplněk zkopíruj `struct DFA`, `determinize` a `accepts` pro DFA z [karty automatů](automaty.md), přidej hlavičku `<map>`, zavolej `DFA d = determinize(a);` a převrať příznaky v `d.final`.
- Jestli se v zadání alternativa zapisuje jako `|`, změň znak v testu uvnitř `concatenation` i ve volání `take` uvnitř `expression`. Má-li znak představovat epsilon, uprav v `atom` větev `token == '@'`.

Thompsonova konstrukce ukládá ke každému fragmentu start a konec. Zřetězení je spojí epsilon hranou, alternativa přidá společný start a konec, hvězda přidá možnost část přeskočit nebo opakovat. Pro pevnou abecedu a výraz délky `M` vzniká `O(M)` stavů a hran a simulace slova délky `L` trvá `O((L+1)·M)`. Parser volá rekurzi podle hloubky závorek.

[Thompsonova konstrukce v přednášce](../zdroje/prednasky/paska08b.pdf#page=30)
