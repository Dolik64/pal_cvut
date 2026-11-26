# Jak upravit hotové řešení pro jiné zadání

Nejdřív si vyber kartu úlohy a přečti její předpoklady. Úprava programu je
bezpečná jen tehdy, když stále platí důvod, proč původní algoritmus funguje.

## Pět věcí před otevřením kódu

Napiš si na papír nebo do komentáře:

1. Co znamená jeden vrchol, hrana, znak nebo stav?
2. Co přesně se optimalizuje a co rozhoduje při shodě?
3. Mohou se prvky opakovat? Jsou cesty orientované? Jsou ceny kladné?
4. Jaké jsou největší počty prvků, hran a možných stavů?
5. Jak vypadá výsledek pro nejmenší povolený vstup?

Příklad: „Chci nejvíce různých bezpečných vrcholů, smím se vracet, hrany jsou
orientované.“ To odpovídá Minibus. Přidání zákazu opakovat vrcholy už mění
samotný problém, ne pouze jeden řádek výpisu.

## Načítání a indexy

Všechny přiložené grafové programy očekávají vrcholy od nuly. Pokud nové
zadání čísluje od jedné, odečti 1 ihned po načtení každého ID, včetně centra,
startů a cílů. **Neodečítej 1 od počtu vrcholů nebo od ceny hrany.**

```cpp
cin >> u >> v >> w;
--u;
--v;
```

U neorientovaného grafu ukládáme oba směry. U orientovaného grafu uložení
opačné hrany do pomocného obráceného grafu neznamená, že ji lze použít v
původní úloze. Automatové tabulky čti po řádcích: počet cílů jednotlivých znaků
je proměnlivý a může být nulový.

## Datové typy a paměť

Pro součty cen a počty dvojic používej `long long`. Rozšíření typu musí nastat
už před násobením: `1LL * a * b`. Hodnota uložená do `long long` nezachrání
násobení, které předtím přeteklo v typu `int`.

Pro milion vrcholů nepoužívej hlubokou rekurzi. Přiložený výpočet SCC je
iterativní. Čtvercové tabulky Matching Pairs jsou vhodné pro 2 000 znaků;
pro milion znaků vhodné nejsou. Vždy znovu přepočítej velikost po změně limitů.

## Jak provést jednu změnu

Udělej kopii fungujícího programu. Proveď jednu věcnou změnu, přelož ji a spusť
test, který ji odliší od původního chování. Například změna odchozí bezpečnosti
na bezpečnost obou konců potřebuje test s hranou mezi dvěma SCC.

Pokud měníš maximum na minimum, zkontroluj také počáteční hodnoty a nedosažitelné
stavy. V Minibus lze začít kdekoliv, proto `best = weight`. Pro pevný start
musí být ostatní komponenty nejprve nedosažitelné, nikoli rovnocenné starty.
Podrobnosti jsou na jednotlivých kartách.

## Kompilace a testování

Ve složce balíčku můžeš pro vlastní kopii použít:

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o main
./main < vstup.in > skutecny.out
diff -w ocekavany.out skutecny.out
```

Kompilace musí skončit úspěšně; po chybě nespouštěj starý binární soubor,
který zůstal z minulého překladu. Ladicí výpisy patří na `cerr`, výsledek
požadovaný hodnoticím systémem na `cout`.

Přiložený testovací skript zastaví běh při chybě překladu, pádu, timeoutu nebo
odlišnosti výstupu. Ignoruje pouze rozdíly v bílých znacích. Pro vlastní
upravené řešení potřebuješ odpovídající nové testy; úspěch původních příkladů
nevypovídá o změněných požadavcích.

## Malé testy s velkou hodnotou

| Situace | Co zkusit |
|---|---|
| SCC | Jednosměrný řetěz, jeden velký cyklus, dva cykly spojené jednou šipkou |
| Nejbližší centrum | Shoda dvou center a další vrchol, ke kterému se shoda musí přenést |
| Minimální kostra | Levná nepovolená hrana a dražší povolené hrany |
| NFA | Dva cíle stejného znaku, slepá větev, koncový počáteční stav |
| Prefix | Prefix už sám tvoří přijaté slovo; jiná větev dovoluje delší pokračování |
| Řetězce | Samé stejné znaky, K=0, odstranění začátku nebo konce, dotýkající se úseky |
| Velký graf | Dlouhý řetěz kvůli zásobníku a mnoho hran kvůli času a paměti |

Náhodné testy používají malé vstupy a nezávislý pomalý výpočet. Po úpravě
požadavků změň i tento výpočet. Jinak by porovnával dvě odpovědi na různé otázky.

## Co trénovat

U každého hotového řešení nejdřív spusť jeden příklad a ručně vysvětli výsledek.
Potom zkus změnit indexování vstupu. Dále vytvoř vlastní test a odhadni jeho
výstup před spuštěním. Nakonec udělej jednu úpravu uvedenou na kartě a ověř ji.
Smyslem je poznat konkrétní řádky, kterým rozumíš a které umíš bezpečně měnit.
