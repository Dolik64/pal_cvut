# 29 · B-strom, B+ a 2–3–4 strom

## A — Vyber správnou variantu

Zadání chce B-strom s vložením a hledáním. Připravené je rozdělování plných uzlů před sestupem. Není to B+ strom ani mazání z B-stromu. Pokud zadání předepisuje dělení až po přeplnění, může vzniknout jiný tvar.

## B — Připrav data

Vytvoř `BStrom strom(t)`, kde t≥2 je **minimální stupeň**: kromě kořene má uzel t−1 až 2t−1 klíčů. Pro 2–3–4 strom použij t=2. Nezaměň t za maximální počet dětí.

## C — Zkopíruj celý program

<!-- CPP: postupy/bstrom.cpp -->

## D — Zavolej funkci a uprav výstup

`strom.vloz(x)` ignoruje duplicity, `strom.obsahuje(x)` vrací bool. Ukázka vypíše `1 0`. Pro pevné t jsou operace O(log n), pro proměnné t započti posuny až O(t) klíčů v každém uzlu. Jinou konvenci řádu stromu nejprve převeď na t; není-li možné splnit požadovaný počet klíčů, toto dělení nepoužívej.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Stránkové ukládání, více klíčů v uzlu, split/merge, přesně předepsaný stromový tvar nebo výpis po operacích.

## Postup krok za krokem

1. Nejdřív přepiš definici „řádu“ na min/max počet KLÍČŮ a dětí. Zdroje používají odlišné konvence.
2. Hledání: v seřazených klíčích uzlu najdi rovnost nebo interval dítěte; sestupuj do listu.
3. Bottom-up insert při max 2k klíčích: vlož do listu, při přetečení 2k+1 vyzvedni medián k rodiči a rozděl na dva uzly po k klíčích; případně opakuj nahoru. Rozštěpení kořene vytvoří nový kořen.
4. Delete: vnitřní klíč nahraď předchůdcem/následníkem a maž v listu. Při podtečení si půjč od souseda přes oddělovací klíč rodiče; pokud soused nemá rezervu, sluč přes rodičovský klíč a oprav rodiče. Prázdný kořen nahraď jediným dítětem.
5. B+: záznamy jsou v listech, vnitřní klíče jsou oddělovače. Při splitu listu se oddělovač kopíruje nahoru a zůstává v listu. Udržuj propojení listů a správné hranice separatorů.

## Malý příklad

B-strom řádu k=1 podle cvičení má 1..2 klíče mimo kořen. Vlož 10,20,30: přeteče [10,20,30], medián 20 vytvoří kořen, listy [10] a [30]. To není stejná parametrizace jako minimální stupeň t=2 z CLRS (1..3 klíče).

## Co přesně upravit pro nové zadání

Pro 2–3–4 strom jsou uzly s 1..3 klíči; při top-down vkládání se plný uzel rozdělí před sestupem. Nekombinuj tento krok s max 2k klíči bez odvození. Vlastní B/B+ kód zde není, stránkové detaily a pravidla duplicit závisejí na zadání.

## Čas a paměť

Výška O(log_b N), kde b je větvení. Vnitřní vyhledání O(log b) binárně, posuny klíčů při změně O(b). Rozsahový dotaz v B+ navíc prochází sousední listy.

## Kdy se tento postup pokazí

Vnitřní oddělovače B+ nejsou další datové záznamy. Při mazání minima listu se mohou měnit separátory i bez změny počtu uzlů. Pozor na top-down versus bottom-up variantu.

## Podklady a návaznosti

[2011pal03c, s. 33–65](../zdroje/prednasky/2011pal03c.pdf#page=33); [paska11b](../zdroje/prednasky/paska11b.pdf#page=1); [paska12b, s. 18–26](../zdroje/prednasky/paska12b.pdf#page=18); [cv13mb 4–9](../zdroje/cviceni/cv13mb.pdf#page=1); [cv11_2015](../zdroje/cviceni/cv11_2015.pdf#page=1).
