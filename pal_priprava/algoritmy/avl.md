# 27 · BST, AVL a váhové vyvažování

## A — Vyber správnou variantu

Zadání výslovně chce AVL strom a operace vložit/hledat. Připravená verze ignoruje duplicity a neimplementuje mazání. Potřebuješ-li pouze množinu bez předepsaného tvaru, použij jednodušší STL `set`.

## B — Připrav data

Vytvoř `AVL strom`. Klíče jsou `int`; načti je v pořadí operací zadání. Výška prázdného stromu je 0, samotného listu 1.

## C — Zkopíruj celý program

<!-- CPP: postupy/avl.cpp -->

## D — Zavolej funkci a uprav výstup

Pro každý klíč volej `strom.vloz(x)`, dotaz je `strom.obsahuje(x)`, výška `strom.vyskaStromu()`. Ukázka vypíše `1 0 2`. Rotace jsou uvnitř, nemusíš je volat ručně. Pokud zadání předepisuje jiné chování duplicit nebo mazání, tento program není hotové řešení těch operací.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Je předepsán konkrétní vyhledávací strom, rotace, výšky či pořadí klíčů. Pokud se požaduje jen rychlý slovník, obvykle stačí set/map.

## Postup krok za krokem

1. BST: vlevo menší klíče, vpravo větší; pravidlo pro duplicity stanov předem.
2. Mazání listu: odpoj. Jeden potomek: nahraď jím uzel. Dva potomci: přenes následníka z minima pravého podstromu a smaž jej na původním místě.
3. AVL udržuje h=1+max(hL,hR) a balance=hL−hR v {−1,0,1}.
4. balance>1: pokud balance levého dítěte<0, nejprve otoč levé dítě doleva; pak uzel doprava. balance<−1 symetricky.
5. Po změně pokračuj k předkům. Při rotaci aktualizuj nejdřív starý kořen, potom nový. Při mazání může být potřeba opravit více úrovní.

## Malý příklad

Vlož 3,2,1: kořen 3 má balance=2, levé dítě 2 má balance=1. Jedna pravá rotace vytvoří kořen 2 s dětmi 1 a 3. Vlož 3,1,2: je nutná levá rotace u 1 a pak pravá u 3.

## Co přesně upravit pro nové zadání

Pseudokód pravé rotace: `x=y.left; B=x.right; x.right=y; y.left=B; update(y); update(x); return x`. Oprav i parent odkazy, pokud je držíš. Pořadové statistiky potřebují size a jeho obnovu. Váhové vyvažování sleduje velikosti podstromů místo výšek; konkrétní poměrovou podmínku převezmi z definice, ne z AVL.

## Čas a paměť

BST O(výška), nejhůře O(N). AVL O(log N) na hledání/vložení/mazání; O(N) paměť. Rotace O(1), ale oprava metadat pokračuje cestou k předkům.

## Kdy se tento postup pokazí

Při AVL mazání se vyskytne i balance dítěte=0; pravidlo s podmínkou <0/>0 jej správně pokryje. Inorder po rotaci musí zůstat stejný. Kompletní vlastní AVL zde není hotová šablona, jde o implementační recept.

## Podklady a návaznosti

[2011pal03a, s. 55–120](../zdroje/prednasky/2011pal03a.pdf#page=55); [paska11_0](../zdroje/prednasky/paska11_0.pdf#page=1); [stromy0](../zdroje/cviceni/stromy0.pdf#page=1); [cvbvsetsplay](../zdroje/cviceni/cvbvsetsplay.pdf#page=1).
