# 15 · Přesné hledání: KMP a Boyer–Moore

## A · Vyber variantu

Pokud hledáš jeden pevný vzor bez chyb a potřebuješ všechny jeho pozice, použij KMP z této karty. Pro slovník vzorů přejdi na [Aho–Corasick](aho.md). Boyer–Moore je popsán v referenci níže.

## B · Připrav vstup

Připrav `std::string text, pattern`. Pro vstup bez mezer načti řetězce operátorem `>>`, pro vstup po řádcích použij `getline`. Indexy se počítají po bajtech.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/presne.cpp -->

## D · Zavolej funkci a uprav výstup

`auto starts = kmp(text, pattern);` vrátí vzestupně začátky od nuly, včetně překryvů. Pro počet vytiskni `starts.size()`, pro indexy od jedné tiskni `start + 1`. Prázdný vzor vrací všech `text.size() + 1` hranic, pokud zadání prázdný vzor vylučuje, při načítání ho nepovol.

Ukázkový program vytiskne

```text
0
1
2
```

## Podrobnosti a reference

**Řetězce · C++ modul**

## Kdy tuto kartu otevřít

Jeden pevný vzor v textu, včetně překrývajících se výskytů. KMP je doplňková praktická šablona; dodané přednášky probírají zejména automaty a Boyer–Moore.

## Postup krok za krokem

1. KMP: pro vzor spočítej pi[i], délku nejdelšího vlastního prefixu, který je suffixem p[0..i].
2. Při neshodě se vrať j=pi[j−1], ne na začátek textu.
3. Po úplném nalezení zapiš start a nastav j=pi[j−1], aby se našly překryvy.
4. Boyer–Moore porovnává vzor zprava; při neshodě posouvá podle špatného znaku a dobrého suffixu.
5. Jednoduchá varianta se špatným znakem: posun max(1,j−last[text[i+j]]). Kompletní dobrý suffix potřebuje další předzpracování.

## Malý příklad

Text aaaaa, vzor aaa → počátky 0,1,2. Posun o celou délku vzoru po shodě by dvě řešení ztratil.

## Co přesně upravit pro nové zadání

`kmp(text,pattern)` vrací počáteční indexy od nuly. Pro pouhou existenci můžeš skončit po prvním nálezu. Modul pracuje s byty; český UTF-8 znak má více bytů. Máš-li více vzorů, přejdi na Aho–Corasick.

## Čas a paměť

KMP O(N+M), O(M) pomocná paměť plus výstup. Zjednodušený Boyer–Moore pouze se špatným znakem může mít O(NM); neoznačuj jej automaticky za lineární.

## Kdy se tento postup pokazí

Nevkládej do spojení vzor#text oddělovač, který se může vyskytnout ve vstupu. KMP modul žádný oddělovač nepotřebuje. Prázdný vzor má v modulu N+1 výskytů na hranicích.

## Podklady a návaznosti

[pal09_2025, s. 27–32](../zdroje/prednasky/pal09_2025.pdf#page=27); [automata101, s. 27–29](../zdroje/prednasky/automata101.pdf#page=27).

[Otevřít C++ modul](../sablony/retezce.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
