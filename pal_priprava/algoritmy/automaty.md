# 11 · DFA, NFA, epsilon a determinizace

**Automaty · C++ modul**

## Kdy tuto kartu otevřít

Zpracováváš řetězec s konečnou pamětí: poslední znaky, zbytek po dělení, počet výskytů do omezení. NFA může mít několik aktivních stavů současně.

## Postup krok za krokem

1. Stanov význam stavu, abecedu, start a přijímající stavy. Kódování znaků musí být jednotné.
2. DFA: každý znak přejde právě do jednoho stavu. Chybějící přechod znamená odmítnutí nebo přechod do nepřijímající pasti.
3. NFA: udržuj množinu aktivních stavů. Začni epsilon-uzávěrem startu.
4. Po znaku sjednoť cíle odpovídajících přechodů ze všech aktivních stavů a znovu spočítej epsilon-uzávěr.
5. Determinizace dělá z každé takové množiny jeden DFA stav; generuj jen množiny dosažitelné ze startu.

## Malý příklad

Start má epsilon hranu do koncového stavu: přijímá i prázdné slovo. NFA se dvěma různými cestami označenými „ab“ přijímá jedno slovo „ab“, nikoli dvě.

## Co přesně upravit pro nové zadání

`NFA.go[u][c]`, `eps[u]`, `final[u]`; `accepts(a,word)`. Pro hledání podřetězců přidávej před každým znakem nový start (nebo použij startovní smyčku), pro rozpoznání celého vstupu to nedělej. U pevné malé množiny stavů lze množinu reprezentovat bitsetem.

## Čas a paměť

Simulace délky L: O(L·(N+E)), pokud v kroku procházíš všechny relevantní hrany. Determinizace až 2^N stavů; předem nemáš zaručený malý výsledek.

## Kdy se tento postup pokazí

Epsilon-uzávěr musí zahrnovat i původní stavy a nesmí se zacyklit. Při odstranění epsilon přechodů přenes i přijímající stavy: stav přijímá, pokud jeho uzávěr protíná F. Ne každý jazyk je regulární: neomezené shodné počty 0,1,2 do pevného DFA obecně nepatří.

## Podklady a návaznosti

[automata101, s. 5–29](../zdroje/prednasky/automata101.pdf#page=5); [paska08b, s. 4–21, 39–41](../zdroje/prednasky/paska08b.pdf#page=4); [ata1, úlohy 8–9](../zdroje/cviceni/ata1.pdf#page=1).

[Otevřít C++ modul](../sablony/automaty.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
