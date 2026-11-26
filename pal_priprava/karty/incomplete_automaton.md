# Určení počátečního a koncových stavů DFA

[Kód](../reseni/incomplete_automaton.cpp) · [Zadání](../zadani/incomplete_automaton.txt) · [První test](../tests/incomplete_automaton/sample1.in)

Přechody deterministického automatu známe, chybí start a F koncových stavů.
Máme pozitivní a negativní slova. Zadání navíc říká, že každý skutečný koncový
stav je dosažen alespoň jedním pozitivním příkladem.

## Klíčové zjednodušení

Pro pevný kandidátní start spusť všechna pozitivní slova. Množina jejich
koncových stavů musí být **přesně** hledaná množina přijímajících stavů.
Není potřeba zkoušet všechny F-prvkové podmnožiny stavů.

Kandidát vyhovuje, pokud tato množina má velikost F a žádné negativní slovo
v ní neskončí. `accepting[start][q]` značí, že pozitivní příklad ze startu
skončil ve stavu q. `alive[start]` umožní okamžitě přestat počítat pro kandidáty,
kteří už mají příliš mnoho koncových stavů nebo porušili negativní příklad.

## Dlouhé vstupy

Slova mohou mít délku 30 000, ale většina jejich prefixu je tvořena znakem a.
`jump[b][q]` je stav po přečtení `2^b` znaků a ze stavu q. Běh například
13 znaků a přeskočíme jako 8+4+1, místo 13 jednotlivých přechodů.

Slova zpracováváme postupně, takže neukládáme všechny příklady do paměti.
Komprimují se jen běhy a; ostatní znaky se projdou jednotlivě. Výpočet je
správný i pro jiné rozložení znaků, ale výkon pak nemusí těžit ze struktury
zadaného generátoru příkladů.

## Úpravy

- Pokud odstraníš podmínku, že pozitivní příklady navštíví všechny koncové
  stavy, už množina pozitivních konců nemusí být celá hledaná množina.
- Pokud zadání obsahuje NFA místo DFA, po slově nemáš jediný koncový stav;
  tento postup pak nelze převzít bez změny.
- Chceš-li pouze počet možných konfigurací, nahraď výpis platných startů
  čítačem; díky podmínce pokrytí každému startu přísluší nejvýše jedna konfigurace.

## Složitost

Příprava `O(S log L)`. Pro každé slovo se nejprve přečte L znaků a pro každého
dosud platného starta se provede `O(B + R log L)` práce, kde B je počet znaků
jiných než a a R počet běhů a. Paměť `O(S^2 + S*A + S log L + L)`.
Pro maximální vstupy je nutné zohlednit také čas prostého načtení souboru.
