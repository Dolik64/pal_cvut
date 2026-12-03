# Laserové dálnice

[Samostatný program C++17](../cpp/02_laserove_dalnice.cpp) · [Zadání a řešení ve skriptech, strany 11–17](../../zdroje/pal_skripta.pdf#page=11) · [BFS](../../algoritmy/bfs.md) · [Kruskal a DSU](../../algoritmy/mst.md)

## Co má program zjistit

Zmodernizuj co nejlevnější sadu dálnic, po které se z každého města dá dojet do hlavního města a nikdy se přitom nezvýší jeho **index**. Index je nejmenší počet dálnic na cestě v původní síti. Stejné indexy tvoří **vrstvu**. Při cestě k hlavnímu městu můžeš zůstat ve stejné vrstvě nebo přejít o jednu níž.

**BFS** prochází nejdřív města vzdálená jednu dálnici, potom dvě a tak dál. **Kruskal** prochází hrany podle daného pořadí a vybere každou, která propojí dva oddělené kusy. Pro kontrolu spojení používá `Komponenty` neboli DSU.

## Vstup a výstup

- Na prvním řádku je `N M C`. N je počet měst, M počet dálnic a C číslo hlavního města. Města jsou číslovaná od 0 do N − 1.
- Následuje M řádků `A B P`, tedy obousměrná dálnice mezi A a B s cenou modernizace P.
- Vypiš jednu hodnotu, nejnižší celkovou cenu modernizace.

## Projdi si malý příklad

Hlavní město je 0. Dálnice `0 1 10`, `0 2 20`, `1 2 1` dávají vrstvy 0, 1, 1. U všech tří dálnic je vyšší vrstva 1. Podle ceny vybereš nejprve `1 2 1` a potom `0 1 10`. Z města 2 lze jet přes 1, tedy s indexy 1, 1, 0. Výsledek je 11.

## Jak sledovat kód

1. `zjistiVrstvy` startuje v hlavním městě s indexem 0. Každého nově nalezeného souseda uloží na konec fronty s indexem o jedna vyšším.
2. `cenaLaseroveSite` přiřadí hraně větší z indexů jejích konců. Při řazení má první slovo tato vrstva, až potom skutečná cena.
3. `Komponenty.spoj` vrací `true` u hrany, která opravdu propojí skupiny. K součtu se přičte jen skutečná cena.
4. Proč to funguje? Před zpracováním vrstvy k jsou nižší vrstvy propojené s hlavním městem. Vezmi je jako jeden uzel. Každé město vrstvy k se k němu musí dostat pomocí hran vlastní vrstvy a hran do nižší vrstvy. Právě v tomto malém problému Kruskal vybírá nejlevnější propojení. Další vrstva již připojená města nemusí propojovat znovu.

## Jak řešení upravit

- Za jiného středu změň pouze hodnotu `hlavni` načtenou na vstupu.
- Pokud zadání vyžaduje přísný pokles indexu, každé město se smí připojit jen hranou do předchozí vrstvy. Vyber pro každé z nich nejlevnější takovou hranu.
- Pokud změříš vzdálenost součtem různých vah a stále chceš nerostoucí index, vyměň BFS za výpočet vážených vzdáleností. Znovu si ověř, které hrany smějí vést mezi vrstvami a zda celé zadání stále dovoluje stejný postup. Cena modernizace a vzdálenost popisují dvě různé věci.
- Při výpisu konkrétních dálnic si ulož každou hranu, pro kterou `spoj` vrátí `true`.

## Ověření a rozdíly proti skriptům

- Pro jediné město je cena 0. Ověř také levnou dálnici uvnitř jedné vrstvy a levnou hranu do vyšší vrstvy, která nesmí předběhnout nutné spojení nižší vrstvy.
- Na straně 11 je v závorce uvedeno „neklesající“ směrem k hlavnímu městu. Podle podmínky výše na téže straně hodnoty při cestě k hlavnímu městu **nerostou**. Při průchodu opačným směrem neklesají.
- Na straně 13 text popisuje balení priority násobkem maximální ceny. Java používá násobek o jedna větší, který dovolí cenu bezpečně rozbalit. Zde se řadí přímo dvojice vrstva a cena. Kruskal nahrazuje Primovu frontu a odpadá i chybný odkaz `this.E` v konstruktoru Java grafu na straně 16.
- BFS běží v O(N + M). Řazení zabere O(M log M) a spolu s DSU dominuje času. Paměť je O(N + M).
