# 12 · Produkt automatů a více podmínek najednou

**Automaty · C++ modul**

## Kdy tuto kartu otevřít

Slovo musí zároveň splnit dvě pravidla, ležet v průniku jazyků nebo v jednom jazyce a ne ve druhém. Stejná konstrukce funguje pro graf × automat.

## Postup krok za krokem

1. Převeď obě pravidla na DFA se stejnou abecedou; u neúplných DFA doplň past.
2. Stav je dvojice (u,v), start (sA,sB).
3. Přechod po c je (deltaA[u][c],deltaB[v][c]).
4. Průnik: oba stavy přijímají; sjednocení: aspoň jeden; A\B: A přijímá a B ne.
5. Pro nejkratší svědectví spusť BFS na produktu. Pro neexistenci stačí nedosažitelnost koncového stavu.

## Malý příklad

„Sudý počet a“ × „obsahuje b“: 2×2=4 stavy. Start (sudý,neobsahuje), přijímající (sudý,obsahuje). Nejkratší slovo je b.

## Co přesně upravit pro nové zadání

`product(a,b,'&')`, režimy `|` a `-`; následuje `shortest_word`. Pro nejkratší cestu v síti se značkami použij dvojici (vrchol sítě, stav pravidla), hrany generuj podle značky. Cena hrany sítě určuje BFS/Dijkstru.

## Čas a paměť

Dodaná implementace vytvoří celý produkt: O(NA·NB·|Σ|) času i tabulky. Při velkém součinu generuj dosažitelné dvojice za běhu; algoritmus sám nezachrání příliš velký počet stavů.

## Kdy se tento postup pokazí

Doplněk NFA nevzniká prohozením koncových stavů. Nejdřív deterministický ÚPLNÝ automat. Liší-li se abecedy, sjednoť jejich významy, ne jen počty sloupců.

## Podklady a návaznosti

[paska09, s. 4–13](../zdroje/prednasky/paska09.pdf#page=4); [ata2, úlohy 1–2](../zdroje/cviceni/ata2.pdf#page=1); [Lexicographic Word](../karty/lexicographic_word.md).

[Otevřít C++ modul](../sablony/automaty.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
