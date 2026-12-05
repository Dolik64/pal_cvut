# 28 · Červenočerný strom a splay

## A — Vyber správnou variantu

Připravená varianta je **splay**, ne red-black strom: po přístupu přesune nalezený nebo poslední navštívený uzel do kořene. Pokud zadání vyžaduje barvy a přesné RB rotace, tuto variantu nepoužij.

## B — Připrav data

Vytvoř `Splay strom`. Klíče jsou `int`, duplicita zůstává jediným prvkem. Pořadí operací ovlivňuje tvar; nesmíš je přeházet.

## C — Zkopíruj celý program

<!-- CPP: postupy/rb_splay.cpp -->

## D — Zavolej funkci a uprav výstup

`strom.vloz(x)` vloží a přenese klíč do kořene. `strom.obsahuje(x)` vrací bool a také mění tvar stromu. `strom.klicKorene()` je optional, prázdný strom vrátí nullopt. Ukázka vypíše `1 1`. Mazání není implementováno. Jedna operace může být lineární, logaritmická cena je amortizovaná přes posloupnost.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Úloha výslovně předepisuje barvy RB stromu, jeho tvar po operacích nebo přesouvání hledaného uzlu do kořene. STL set nezaručuje stejný vnitřní tvar.

## Postup krok za krokem

1. RB invarianty: kořen a NIL jsou černé, červený nemá červené dítě, všechny cesty do NIL mají stejný počet černých uzlů.
2. RB insert přidá červený list. Červený rodič + červený strýc → přebarvi oba černě, děda červeně a pokračuj od dědy. Černý strýc → nejprve naprav zalomení rotací, pak otoč dědu a přebarvi.
3. RB delete: odstranění černé vytváří deficit černé na nahrazujícím uzlu. Červeného sourozence nejprve rotací/přebarvením změň na černého. Černý sourozenec se dvěma černými dětmi → přebarvi červeně a posuň deficit k rodiči. Jinak případně otoč sourozence, aby vzdálené dítě bylo červené, pak otoč rodiče a přenes jeho barvu na sourozence; deficit končí. Vše symetricky.
4. Splay: pokud má x jen rodiče, jedna rotace zig. Stejná orientace x,p vůči p,g: zig-zig (nejdřív rodič nad dědu, pak x nad rodiče). Opačná: zig-zag (x nad rodiče, x nad dědu).
5. Splay delete: vysplayuj mazaný kořen, odpoj jej; v levém stromě vysplayuj maximum a připoj pravý strom jako jeho pravého potomka. Prázdná levá větev je zvláštní případ.

## Malý příklad

V řetězu 3←2←1 splay(1) dělá pravou rotaci u 3 a pak u 2. Není to obecně stejné jako opakovat jen rotaci uzlu x s rodičem v každé situaci.

## Co přesně upravit pro nové zadání

U RB delete používej černý NIL sentinel nebo konzistentní bezpečné funkce color(null). U splay určuj i chování po neúspěšném hledání (typicky splay posledního navštíveného). Pro test tvaru dodrž přesně variantu z přednášky. Karta poskytuje recept a odkazy, nikoli odladěný vlastní RB/splay kód.

## Čas a paměť

RB operace O(log N) v nejhorším případě. Splay O(log N) amortizovaně, jedna operace může být O(N).

## Kdy se tento postup pokazí

Černá výška má v různých podkladech různé konvence, zejména započtení kořene/NIL. Při psaní počtů ověř definici přímo v zadání. Černý NIL není běžný datový klíč.

## Podklady a návaznosti

[2011pal03c, s. 3–31](../zdroje/prednasky/2011pal03c.pdf#page=3); [paska12b, s. 2–17](../zdroje/prednasky/paska12b.pdf#page=2); [cv13nyni](../zdroje/cviceni/cv13nyni.pdf#page=1).
