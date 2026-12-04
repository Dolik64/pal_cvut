# 13 · Nejkratší slovo, konečnost a nejdelší slovo

**Automaty · C++ modul**

## Kdy tuto kartu otevřít

Z grafu automatu chceš konkrétní slovo, zjistit nekonečný jazyk nebo maximální délku. Nejdřív rozliš pořadí „nejkratší a pak lexikografické“ od samotného lexikografického minima.

## Postup krok za krokem

1. Nejkratší slovo v **DFA**: BFS ze startu, ukládej rodiče a znak. Přechody procházej v pořadí abecedy, první objevená nejkratší cesta je lexikograficky nejmenší mezi nejkratšími. **U NFA toto řazení uvnitř jednotlivých stavů nestačí**: jeden prefix může mít více větví. Hotové řešení pomocí zpětných vrstev najdeš u [obousměrných slov](../skripta/navody/12_obousmerna_slova.md).
2. Pro konečnost označ stavy dosažitelné ze startu a stavy, z nichž lze dojít do F (průchod obrácených hran).
3. Ponech průnik těchto množin. Cyklus v něm znamená nekonečně mnoho slov, pokud každá hrana spotřebuje znak.
4. Není-li cyklus, na tomto DAG spočítej nejdelší vzdálenost k F a rekonstruuj slovo.
5. Pro přesnou délku L použij DP podle zbývající délky; nemusíš řešit konečnost celého jazyka.

## Malý příklad

Automat přijímá a*b. Jazyk je nekonečný, ale BFS vrátí b. Čistě lexikografické minimum při a<b neexistuje: ab<b, aab<ab, … .

## Co přesně upravit pro nové zadání

`shortest_word(a)` vrací nullopt pro prázdný jazyk a prázdný vector pro epsilon. Pro požadavek neprázdnosti přidej bit „už jsem spotřeboval znak“, pouhé vynechání kontroly startu nestačí. V NFA lze shortest použít po determinizaci; pro libovolnou nejkratší akceptující cestu lze BFS i na stavech bez epsilon, ale lexikografické slučování vyžaduje opatrnost.

## Čas a paměť

DFA: BFS/konečnost/nejdelší délka O(N+E). Výpis slova navíc O(délka výstupu). DP pro délku L je O(L·E), lze držet dvě vrstvy.

## Kdy se tento postup pokazí

Cyklus mimo cestu start→F jazyk nečiní nekonečným. Čistý epsilon-cyklus sám také ne. Počet akceptujících běhů NFA nemusí být počet různých slov; pro počty slov použij DFA nebo jednoznačnost prokaž.

## Podklady a návaznosti

[ata1, úloha 1](../zdroje/cviceni/ata1.pdf#page=1); [ata2, úloha 2](../zdroje/cviceni/ata2.pdf#page=1); [Words with prefix](../karty/words_prefix.md).

[Otevřít C++ modul](../sablony/automaty.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
