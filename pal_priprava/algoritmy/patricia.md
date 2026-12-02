# 31 · Binární trie a Patricia

**Datové struktury · Postup / pseudokód**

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
