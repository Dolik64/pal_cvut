# 31 · Binární trie a Patricia

## A — Vyber správnou variantu

Připravená je **nezkomprimovaná bitová trie** pro 32bitová nezáporná čísla. Pro členství po bitech je přímo použitelná. Pokud zadání vyžaduje komprimované hrany a přesný tvar Patricie, tento kód daný požadavek nesplňuje.

## B — Připrav data

Vytvoř `BitovaTrie trie` a načítej `uint32_t` v rozsahu 0 až 2³²−1. Nejvyšší bit se zpracovává první. Každý klíč má přesně 32 bitů včetně počátečních nul.

## C — Zkopíruj celý program

<!-- CPP: postupy/patricia.cpp -->

## D — Zavolej funkci a uprav výstup

`trie.vloz(x)` přidá klíč, `trie.obsahuje(x)` vrací bool. Ukázka vypíše `1 0`. Duplicity nemění výsledek, mazání zde není. Operace mají 32 kroků, nejvýše vznikne 32 nových uzlů na jeden různý klíč. U velkého počtu klíčů může být vhodnější komprimovaná Patricia nebo hashovací množina.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Klíče jsou bitové řetězce, sdílejí prefixy, potřebuješ hledat podle bitů nebo komprimovat dlouhé jednoznačné cesty.

## Postup krok za krokem

1. Binární trie: na hloubce i rozhoduje bit i. Vložení vytvoří chybějící cestu a označí konec; duplicity zvyšují čítač nebo se ignorují podle zadání.
2. Hledání sleduje stejnou cestu; dosažený prefix není ještě celý klíč.
3. Mazání sníží terminální počet, pak odspodu odstraňuje jen uzly bez dětí a bez terminálního klíče.
4. Patricia přeskočí jednoznačné cesty. Vyhledej kandidátní klíč, s novým klíčem najdi první rozdílný bit d.
5. Znovu sestup, dokud testované indexy bitů leží před d, a vlož rozvětvení v bitu d. Hledání končí úplným porovnáním kandidátního klíče. Při mazání listu jeho zbytečné rodičovské rozvětvení nahraď sourozencem.

## Malý příklad

Klíče 000001 a 000011 sdílejí prvních čtyři bity. Patricia nemusí ukládat čtyři samostatné uzly, ale musí zaznamenat správný index rozlišujícího bitu.

## Co přesně upravit pro nové zadání

Urči MSB/LSB pořadí, pevnou délku klíčů a co znamenají vedoucí nuly. Pro různě dlouhé klíče je třeba konec slova/terminátor, aby prefix mohl být samostatný klíč. Threaded Patricia z přednášky používá i zpětné odkazy; její insert/delete nesmíš míchat s popsanou listovou komprimovanou variantou.

## Čas a paměť

Binární trie O(L) na operaci, až O(NL) uzlů. Patricia má O(N) rozvětvení, ale stále uchovává klíče; hledání/porovnání může stát O(L).

## Kdy se tento postup pokazí

Porovnávat jen rozlišovací bity bez finálního porovnání celého klíče vede k falešné shodě. Pro XOR maximum lze binární trie procházet preferencí opačného bitu, ale není to totéž co lexikografické minimum.

## Podklady a návaznosti

[paska13trie, s. 2–31](../zdroje/prednasky/paska13trie.pdf#page=2); [cv14_2017](../zdroje/cviceni/cv14_2017.pdf#page=1).
