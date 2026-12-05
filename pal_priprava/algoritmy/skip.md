# 30 · Skip list a pořadové statistiky

## A — Vyber správnou variantu

Zadání žádá skip list pro vložení a členství. Připravené jsou náhodné výšky s pravděpodobností 1/2 a maximálně 32 úrovněmi. Pořadové statistiky, mazání a předepsané konkrétní výšky nejsou implementované.

## B — Připrav data

Vytvoř `SkipList seznam`. Klíče jsou `int`, duplicity ignorujeme. Pevné semínko v kódu slouží k opakovatelnosti; pokud zadání zadává výšky, nahraď jejich losování přesně těmito hodnotami.

## C — Zkopíruj celý program

<!-- CPP: postupy/skip.cpp -->

## D — Zavolej funkci a uprav výstup

Používej `seznam.vloz(x)` a `seznam.obsahuje(x)`. Ukázka vypíše `1 0`. Pro běžné velikosti výrazně pod 2³² má hledání očekávanou logaritmickou cenu, nejhůře může projít všechny prvky. Tato jednoduchá varianta rezervuje 32 odkazů na každý uzel; paměť si předem spočítej.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Je požadován skip list, pravděpodobnostní vyhledávání, pevně určené výšky uzlů nebo přístup podle pořadí.

## Postup krok za krokem

1. Každý uzel obsahuje klíč a pole next pro své úrovně, hlavička má maximální úroveň.
2. Hledej shora: na aktuální úrovni postupuj doprava, dokud další klíč < x; pak sestup o úroveň níž.
3. Při hledání ukládej update[level], posledního předchůdce před x na každé úrovni.
4. Insert zvolí výšku geometricky (typicky p=1/2), na každé své úrovni se vloží mezi update a jeho následníka.
5. Delete pomocí update přesměruje všechny odkazy ukazující na odstraňovaný uzel. Pro rank/select přidej span, počet přeskočených prvků na každém odkazu, a uprav jej při všech změnách.

## Malý příklad

Úroveň 0 obsahuje [2,4,7,9], úroveň 1 [2,7]. Hledání 8 skočí na 7 nahoře, sestoupí a zjistí, že další je 9. Předchůdce je 7.

## Co přesně upravit pro nové zadání

Pokud cvičení předepisuje úrovně, negeneruj náhodné. U duplicit rozhodni multiset versus jedinečné klíče. Span není počet odkazů na úrovni, ale počet prvků základního seznamu přeskočených odkazem. Bez požadavku na skip list zvaž set/map.

## Čas a paměť

Očekávaně O(log N) hledání/vložení/mazání, očekávaně O(N) paměti. Nejhorší případ O(N); max výšku volte podle očekávané velikosti, nikoli pevně 2.

## Kdy se tento postup pokazí

Deterministicky rostoucí výšky z nevhodného zdroje mohou zničit očekávanou analýzu. Zapomenuté span dává správné členství, ale chybné pořadové dotazy. Hotový skip-list modul není přiložen.

## Podklady a návaznosti

[paska11a, s. 4–27](../zdroje/prednasky/paska11a.pdf#page=4); [cv11_2015](../zdroje/cviceni/cv11_2015.pdf#page=1).
