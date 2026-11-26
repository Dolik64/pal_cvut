# Přibližné výskyty bez překryvu

[Kód](../reseni/nonoverlap.cpp) · [Zadání](../zadani/nonoverlap.txt)

Každý vybraný neprázdný úsek má Levenshteinovu vzdálenost od vzoru nejvýše D.
Nejprve maximalizujeme počet úseků, potom jejich celkovou délku. Výstup druhé
složky je počet **nepokrytých** znaků textu.

## Spojení dvou dynamických programů

Po přečtení prefixu textu je `best` nejlepší hotový výběr intervalů. Vedle něj
udržujeme rozpracovaný interval: stav `(i,d)` znamená zpracovaných i znaků
vzoru s nejvýše d editacemi. U něj uchováváme nejlepší předchozí výběr a počet
znaků pokrytých včetně právě rozpracovaného intervalu.

Skóre kódujeme jako `hotové_intervaly*(|T|+1)+pokryté_znaky`. Počet pokrytých
znaků nikdy nepřekročí |T|, takže obyčejné maximum přesně odpovídá požadovanému
pořadí kritérií. Pro stejný stav `(i,d)` je horší skóre zbytečné: všechny
budoucí možnosti jsou stejné a přičítají stejné přírůstky.

## Přechody

- Shoda nebo náhrada spotřebuje znak textu i vzoru a přidá 1 pokrytý znak.
- Vložení spotřebuje jen znak textu, stojí editaci a přidá 1 pokrytý znak.
- Smazání spotřebuje jen znak vzoru a stojí editaci.
- Po dosažení celého vzoru lze interval uzavřít a zvýšit počet hotových úseků.
- Za aktuálním znakem lze začít nový interval; mimo interval lze znak přeskočit.

Podmínka D<|P| zaručuje, že nelze dokončit prázdný interval jen smazáním vzoru.
Nový interval začíná až za právě přečteným znakem, takže se intervaly nepřekrývají.

## Úpravy a složitost

Pro jinou cenu editací uprav spotřebu rozpočtu a znovu ověř, že odpovídá
definici vzdálenosti. Pro samotný počet intervalů by stačilo menší skóre,
ale odstraněním druhého kritéria ztratíš požadavek původního zadání.

Čas `O(|T|*|P|*(D+1))`, paměť `O(|P|*(D+1))`. Při maximálních limitech jde
o miliardy jednoduchých přechodů. Konkrétní velký test je v ověření; přijetí
v BRUTE závisí na jeho časovém limitu. Výhodou této varianty je přesnost,
malá paměť a přímočará kontrola stavů.
