# Hammingova vzdálenost vůči slovníku

## Co počítáš

Rozděl celý text na souvislé díly s nejmenším součtem cen. Díl délky menší než `F` stojí vždy 1 a dva takové díly nesmějí být vedle sebe. Delší díl musí mít délku některého slova ze slovníku. Jeho cena je nejmenší počet neshodných znaků při porovnání se slovem stejné délky. Tomuto počtu se říká **Hammingova vzdálenost**.

## Vstup a výstup

Na prvním řádku jsou `M F`, potom `M` slov slovníku a nakonec text. Vše jsou malá písmena `a` až `z`. Slova se mohou opakovat. Vypiš jedno celé číslo, nejmenší celkovou cenu. Vstup zaručuje, že nějaké platné rozdělení existuje.

## Zkus si to ručně

Se slovníkem `{aaa}` a `F = 3` rozděl text `aaabaaa` jako `aaa|b|aaa`. Obě dlouhé části mají cenu 0. Krátká část `b` má cenu 1. Levnější rozdělení by potřebovalo cenu 0 a muselo by mít jen trojice, což u textu délky 7 nejde.

První příklad ve skriptech má délku 15 a platnou ukázku `abab|b|bbbaa|aaa|cc`. V ní jsou dvě krátké části a všechny ostatní stojí 0.

## Kde to najdeš v programu

1. `main` odstraní opakované kopie slov. Pro každé slovo uloží délku a bloky po nejvýše osmi znacích.
2. `hamming` dostane slovo a ukazatel na začátek stejně dlouhého úseku textu. Porovná příslušné znaky a vrátí počet rozdílů. Funkce `stejnych_znaku` urychluje tuto práci osm po osmi. Když dva odpovídající bajty mají stejnou hodnotu, jejich XOR je nula.
3. `nejmensi_cena` postupuje od konce dopředu. `cenaSlovem[i]` je cena zbytku od `i`, když začíná úsekem délky slova. Po něm pokračuj levnějším z obou stavů. `cenaKratkymDilem[i]` je cena zbytku od `i` se začátkem v krátkém dílu. Po něm smí pokračovat jen stav `cenaSlovem`.
4. Prázdný zbytek textu stojí 0 v obou stavech, takže je možné končit i krátkým dílem. Na začátku zase zkusíš obě možnosti a vezmeš minimum.

## Jak program přizpůsobit

- Povolené délky krátkého dílu a jeho cenu najdeš v druhém vnitřním cyklu `nejmensi_cena`. Pokud zadání dovolí krátké díly vedle sebe, připočítej cenu levnějšího z obou stavů, stejně jako po dlouhém dílu.
- Pro malé limity lze bitové počítání nahradit obyčejným porovnáním po znacích. Ulož původní řetězec do `Slovo` a v `hamming` spočítej pozice, kde se znaky liší. Podmínka `dalsi <= delkaTextu` před voláním musí zůstat.
- Při jiné abecedě zkontroluj předpoklad funkce `stejnych_znaku`, že XOR dvou porovnávaných bajtů má hodnotu pod 128. Při povolení vložení nebo smazání se mění způsob měření i výběr délek úseků, takže samotná výměna `hamming` nestačí.

## Čas, paměť a hraniční zkoušky

Pro text délky `N` je čas nejvýše `O(N·(F + Σ ceil(délka slova / 8)))` přes různá slova slovníku. Paměť je `O(N + celková délka slovníku)`. Odhad ve skriptech na str. 54 zahrnuje jen závěrečné dynamické programování. Původní kód navíc předpočítává a ukládá tabulku cen pro každou kombinaci pozice a slova. Převod počítá cenu až při jejím použití.

Zkus krátký díl na začátku a na konci, více slov stejné délky, opakované slovo i délky 7, 8 a 9 kolem hranice bloku. U textu kratšího než `F` je odpověď 1.

[Skripta, str. 53–56](../../zdroje/pal_skripta.pdf#page=53) · [Hammingova vzdálenost](../../algoritmy/editace.md) · [Dynamické programování](../../algoritmy/dp.md)
