# Co je ověřené u C++ řešení ze skript

Všech **16 samostatných programů** se přeložilo v C++17 s `-O2 -Wall -Wextra -Werror`. Všech **44 otištěných příkladů** dalo očekávaný výsledek. Navíc prošlo **1 351 nezávislých kontrol**. Stejné příklady i všechny tyto kontroly prošly také sestavením s AddressSanitizerem a UndefinedBehaviorSanitizerem bez hlášené chyby.

## Co znamenají nezávislé kontroly

Na malých vstupech porovnáváme připravený program s pomalejším, jednodušším způsobem výpočtu. Test nekontroluje jen to, zda program nespadne: zná i správnou odpověď.

| Kapitoly | Kontroly nad rámec ukázek | Nezávislá reference |
|---|---:|---|
| 1–5, grafy | 608 | Vyjmenování všech malých koster; procházky po původním grafu s množinou již navštívených vrcholů. |
| 6–11, sítě a text | 459 | Přímé hledání izomorfismu, přímá kontrola přečíslování, tabulky editací, vyjmenování rozdělení textu a referenční výpočty vzdáleností. |
| 12–16, automaty a čísla | 284 | Vyjmenování krátkých slov a přímá simulace automatů; malé moduly a přímé ověřování generátorů a kořenů. |
| **Celkem** | **1 351** | Nezapočítává znovu 44 příkladů ani opakování se sanitizery. |

Součástí jsou případy, které míří na opravené chyby: dva spojené trojúhelníky u molekul, větvení NFA s výsledkem `aa`, prázdné slovo, velké číselné mezivýsledky a malé mezní vstupy. Podrobný rozsah je přímo v testovacích skriptech.

## Větší vstupy

[Dvě opakovatelné zátěžové zkoušky](tools/stress_skripta.py) mají předem odvoditelný výsledek:

- Gravitační vlny: 30 000 vrcholů, 59 997 hran a 14 999 kandidátních skupin. Výsledek `450154999`.
- Horizon: řetěz s milionem vrcholů a tisícem různých startů. Výsledek `999001`; průchody nepoužívají hlubokou rekurzi.

Obě prošly. [Záznam měření](overeni/skripta_stress.json) obsahuje tvar vstupu, výsledek, místní čas a otisk kódu. Nejde o všechny nejhorší případy ani o měření školního počítače. Například hledání přečíslování v kapitole 8 má stále faktoriální horní mez; větší změny limitů nelze posoudit jen podle úspěchu ukázek.

## Jak ověření zopakovat

V terminálu přejdi do složky `pal_priprava`. Potřebuješ Python 3 a g++; pro běžné čtení HTML potřeba nejsou.

```bash
python3 tools/test_skripta.py --random
python3 tools/test_skripta.py --sanitize --random
python3 tools/stress_skripta.py
```

První příkaz přeloží všech 16 programů zvlášť, spustí příklady a tři nezávislé testovací sady. Druhý zopakuje kontrolu s nástroji pro odhalování chyb paměti a nedefinovaného chování. Třetí používá programy přeložené prvním příkazem. Kontrola úniků paměti je u sanitizovaného běhu vypnutá kvůli prostředí; neslibujeme proto ověření úniků paměti.

Strojové záznamy: [běžný překlad](overeni/skripta.json), [sanitizovaný překlad](overeni/skripta_sanitize.json). Obsahují skutečný čas běhu podle místního systémového času, verzi překladače, seznam příkladů, výstupy testů a SHA-256 otisky programů, vstupů a referencí. Pokud kód později změníš, starý záznam už novou verzi nepotvrzuje.

**Rozsah závěru:** ověřeno místně na popsaných datech. Programy nebyly v tomto kroku odevzdány do BRUTE; skryté školní testy, jejich časové limity a konkrétní zkouškový hardware nejsou tímto potvrzené. Pro nové zadání vždy zkontroluj předpoklady v příslušném návodu.
