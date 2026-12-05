# 32 · k-d strom a nejbližší soused

## A — Vyber správnou variantu

Máš statické body v rovině a opakované dotazy na nejbližší bod podle euklidovské vzdálenosti. Připravený kód je 2D k-d strom. Pro jediný dotaz zpravidla stačí prohlédnout všechny body.

## B — Připrav data

Připrav `vector<Bod>`; každý bod je `{x,y,id}` s jedinečným ID. Souřadnice bodů i dotazů musí být v rozsahu −10⁹ až 10⁹. Vytvoř `KDStrom strom(body)`. Strom si body zkopíruje a uspořádá.

## C — Zkopíruj celý program

<!-- CPP: postupy/kd.cpp -->

## D — Zavolej funkci a uprav výstup

Zavolej `auto r=strom.nejblizsi(x,y)`. `!r` znamená prázdný strom; jinak `r->first` je čtverec vzdálenosti a `r->second` ID. Při shodě vybere nejmenší ID. Ukázka vypíše `1 1`. Pokud skutečně chceš vzdálenost, použij `sqrt((long double)r->first)` a požadovanou přesnost. Vkládání, mazání a jiný počet rozměrů tato verze neřeší.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Body mají několik souřadnic; dotazy na nejbližší bod nebo body v obdélníku. Pro jeden dotaz je lineární průchod často jednodušší než stavba stromu.

## Postup krok za krokem

1. Na hloubce h děl podle osy h mod k. Pro statický strom zvol medián této souřadnice a rekurzivně rozděl body.
2. Hledání bodu se řídí danou souřadnicí a konzistentním pravidlem pro rovnost.
3. Nejbližší soused: aktualizuj nejlepší vzdálenost aktuálním bodem, nejdřív navštiv bližší podstrom.
4. Druhý podstrom lze vynechat, jen pokud jeho dolní mez vzdálenosti je větší než nejlepší výsledek; pro samotnou dělící rovinu použij (q[axis]−p[axis])².
5. Rozsahový dotaz zahazuje oblast, která se s dotazem neprotíná; celou obsaženou oblast lze agregovat, máš-li v uzlu souhrn.

## Malý příklad

Nejlepší bod je zatím ve vzdálenosti 5, dělící rovina ve vzdálenosti 2. Vzdálenější větev musíš prohledat, protože za rovinou může ležet bod ve vzdálenosti 3.

## Co přesně upravit pro nové zadání

Používej čtverce vzdáleností, urči typ tak, aby součet čtverců nepřetekl. Při mazání nahraď bod minimem podle jeho osy v pravém podstromu. Minimum osy d: pokud aktuální osa=d, stačí levá větev; jinak porovnej uzel i obě větve. Nemáš-li pravou větev, lze použít minimum z levé a zbývající levý podstrom přesunout doprava při odpovídající konvenci.

## Čas a paměť

Vyvážená stavba s median selection O(N log N) pro pevné k. Hledání nejbližšího má nejhůře O(N); vysoká dimenze a nepříznivá data prořezávání omezí. Naivní vkládání seřazených bodů může dát řetěz.

## Kdy se tento postup pokazí

K-d strom není BST podle celé lexikografické n-tice. Pravidlo průchodu se mění s hloubkou. Shody vzdáleností: pro požadavek nejmenšího ID musíš zkoumat i větve s rovnou dolní mezí. Přímá varianta výše je statická a dvourozměrná.

## Podklady a návaznosti

[paska13, s. 4–58](../zdroje/prednasky/paska13.pdf#page=4); [cv13mb, úlohy 10–12](../zdroje/cviceni/cv13mb.pdf#page=1).
