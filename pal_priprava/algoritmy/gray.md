# 21 · Grayův kód a přírůstkové vyhodnocení

## A · Vyber variantu

Použij převod do Grayova kódu, pokud zadání chce Grayovo pořadí nebo při průchodu podmnožin stačí aktualizovat právě jeden prvek. Inverzní převod použij pro pořadí známé masky.

## B · Připrav vstup

`gray(rank)` i `gray_rank(mask)` přijímají `std::uint64_t`. Pro průchod všech masek potřebuješ `0 <= n < 64` a prakticky mnohem menší `n`, protože výčet má `2^n` kroků. Váha prvku s indexem 0 odpovídá nejnižšímu bitu.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/gray.cpp -->

## D · Zavolej funkci a uprav výstup

`auto mask = gray(rank);` vytvoří masku a `gray_rank(mask)` jí vrátí pořadí od nuly. `old ^ mask` mezi sousedy určí změněný bit. Podle toho, zda je v nové masce jednička, prvek přidej nebo odeber. Ukázka tiskne masku, průběžný součet a obnovené pořadí. Při větších vahách použij typ součtu, který pojme celý rozsah.

Ukázkový program vytiskne

```text
000 0 0
001 5 1
011 15 2
010 10 3
110 30 4
111 35 5
101 25 6
100 20 7
```

## Podrobnosti a reference

**Kombinatorika · C++ modul**

## Kdy tuto kartu otevřít

Procházíš všechny podmnožiny a výsledek umíš rychle upravit při přidání/odebrání jediného prvku. Grayovo pořadí mění právě jeden bit.

## Postup krok za krokem

1. Pro pořadí r spočítej g=r XOR (r>>1).
2. Drž předchozí masku old. Změněný bit je v old XOR g, pro sousední pořadí má jedinou jedničku.
3. Podle nového bitu prvek přidej nebo odeber a uprav agregát.
4. Pro zpětný rank postupně XORuj g, g>>1, g>>2,… až do nuly.
5. Výstupní pořadí musí být skutečně Grayovo, pokud ho zadání vyžaduje; běžné masky podmínku nesplní.

## Malý příklad

Pro tři bity: 000,001,011,010,110,111,101,100. Součet prvků podmnožiny můžeš aktualizovat jedním přičtením/odečtením.

## Co přesně upravit pro nové zadání

`gray(r)` a `gray_rank(g)` pracují s uint64_t. Index změněného bitu můžeš získat `__builtin_ctzll(diff)` pouze pro nenulové diff. První masku inicializuj zvlášť. Pro n=64 nelze počet všech masek uložit do uint64_t.

## Čas a paměť

Generování jednoho kódu O(1), aktualizace podle problému. Projít celou množinu pořád stojí Θ(2^N); Grayův kód tuto exponencialitu neodstraňuje.

## Kdy se tento postup pokazí

Nemění se libovolný požadovaný počet prvků: sousední masky nemusí mít stejnou mohutnost. Nepoužívej běžný Grayův kód jako generátor pouze k-podmnožin.

## Podklady a návaznosti

[pal06, s. 6–14](../zdroje/prednasky/pal06.pdf#page=6); [combi_notes, s. 41](../zdroje/prednasky/combi_notes.pdf#page=41).

[Otevřít C++ modul](../sablony/kombinatorika.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
