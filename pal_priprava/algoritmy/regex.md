# 14 · Regulární výraz → NFA a operace s jazyky

**Automaty · Postup / pseudokód**

## Kdy tuto kartu otevřít

Pravidla jsou dána regulárním výrazem nebo se mají skládat pomocí sjednocení, zřetězení a hvězdy. Je potřeba celý jazyk, nikoli jen nalézt jeden pevný vzor.

## Postup krok za krokem

1. Pro každý znak vytvoř fragment se startem, koncem a jednou označenou hranou.
2. Zřetězení XY: epsilon hrana z konce X na start Y.
3. Sjednocení X+Y: nový start s epsilon hranami do obou startů, oba konce epsilon do nového konce.
4. Hvězda X*: nový start a konec; dovol přeskočit X, vstoupit do X a z jeho konce buď opakovat X, nebo odejít.
5. Vzniklý NFA simuluj s epsilon-uzávěrem. Pro doplněk a přesné počítání slov případně determinuj.

## Malý příklad

Výraz (ab+c)* přijímá epsilon, c, ab, abc, cab. Operátor + zde znamená alternativu, nikoli „jednou a vícekrát“ z některých programovacích regexů.

## Co přesně upravit pro nové zadání

Při vlastním parseru stanov prioritu: hvězda > zřetězení > sjednocení. Thompsonovy fragmenty lze uložit do struktury NFA z modulu; hotový parser regulárních výrazů zde není. Pro vyhledávání ve všech pozicích udržuj nový start v každém kroku.

## Čas a paměť

Thompsonův NFA má O(délka výrazu) stavů/hran, přímá simulace O(délka textu·délka výrazu). Determinizace může být exponenciální.

## Kdy se tento postup pokazí

Podposloupnost a souvislý podřetězec jsou jiné podmínky. Knihovní std::regex používá konkrétní syntaxi a negarantuje tvou požadovanou automatovou složitost.

## Podklady a návaznosti

[paska08b, s. 30–38](../zdroje/prednasky/paska08b.pdf#page=30); [paska09, s. 5–10](../zdroje/prednasky/paska09.pdf#page=5); [ata1, úlohy 3, 6, 11](../zdroje/cviceni/ata1.pdf#page=1).
