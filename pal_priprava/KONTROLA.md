# Ověření nového řešení před odevzdáním

## Pět nejčastějších příčin pádu nebo špatné odpovědi

| Projev | Co ověřit jako první |
|---|---|
| Správný příklad, špatné další testy | Orientace, indexy 0/1, duplicity, shody, prázdný případ, „právě“ vs „nejvýše“ |
| Náhodné pády | Index mimo pole, reference do vector po push_back, zásobník rekurze, nepovolený bitový posun |
| Příliš pomalé | Skrytá další smyčka, opakovaný BFS na všech zdrojích, kopírování stringů, exponenciální počet stavů/výsledků |
| Příliš mnoho paměti | Matice místo seznamu, celý produkt automatů, výstupy AC, parent pro každý DP stav, halda se starými záznamy |
| Nesmyslné záporné ceny/počty | int přetečení, INF+váha, násobení před převodem typu, odečítání v unsigned |

## Testovací sada, kterou uděláš i bez školních dat

1. Nejmenší povolený vstup: jeden uzel, prázdné slovo pokud povoleno, žádná hrana.
2. Nedosažitelný cíl / prázdný jazyk / nemožný výběr.
3. Více stejně dobrých výsledků a požadované rozhodování shod.
4. Smyčka, paralelní hrany, opakovaný vzor/klíč — pokud jsou povolené.
5. Dlouhý řetěz, hvězda a hustý graf; všechny stejné znaky; úplně odlišné znaky.
6. Hraniční číselné hodnoty a součet větší než 2^31−1.
7. Více testovacích případů v jednom vstupu, pokud to formát vyžaduje; musí se resetovat všechna data.

Pro malá data vytvoř **nezávislou referenci**: všechny cesty do malé délky, všechny permutace, všechny substringy či všechny podmnožiny hran. Porovnávej mnoho malých náhodných instancí. Pokud selžou, vypiš seed a vstup a zmenšuj ho, dokud uvidíš důvod. Dva algoritmy se stejným chybným modelem mohou souhlasit, takže stále potřebuješ ruční příklady.

## Překlad a kontrola paměti

Z pracovní složky:

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o program
./program < vstup.txt > skutecnost.txt
diff -u ocekavano.txt skutecnost.txt
```

Při vývoji, pokud překladač prostředí podporuje sanitizery:

```bash
g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer main.cpp -o kontrola
./kontrola < vstup.txt
```

Sanitizery zpomalují a zvyšují paměť. Pro měření limitů použij optimalizovaný program bez nich. Pro Linux, pokud je příkaz dostupný:

```bash
/usr/bin/time -v ./program < velky_vstup.txt > vystup.txt
```

Sleduj uplynulý čas a maximum resident set size. Výsledek na domácím PC nepřenášej jako záruku na školní počítač. Nejdřív změř třídu vstupů, která je pro tvůj algoritmus skutečně nepříznivá.

## Kontrola formátu

Vypisuj pouze požadovaná data, ne popisky typu „Vysledek:“. Ladicí informace patří na cerr a před odevzdáním je odstraň. Ověř konec řádku, pořadí hran/vrcholů, číslování a zvláštní výstup pro neexistující řešení. Whitespace tolerantní lokální porovnání nemusí odhalit všechny rozdíly školního kontroloru.

## Nové moduly v tomto balíčku

Ověření spustíš `python3 tools/test_sablony.py`. Testuje náhodné malé grafy proti Floydovi a enumeraci lesů, stromový izomorfismus proti permutacím, řetězce proti naivnímu hledání/všem substringům, produkt automatů proti samostatným simulacím, NFA proti dosažitelnosti v grafu (pozice,stav), ranky proti explicitnímu pořadí a periody proti simulaci. Zkouší i řetěz o 100 000 vrcholech a velké číselné hodnoty.

Výsledek a kontrolní součty ukládá do `overeni/sablony.json`. Verze se sanitizery: `python3 tools/test_sablony.py --sanitize`. Starší testy sedmnácti zadání jsou zvlášť v [původním ověření](OVERENI.md); nové ověření je nenahrazuje.

## Příprava na flashku

Rozbal celý ZIP a otevři `pal_priprava/START.html` bez připojení. Otestuj hledání, odkaz na PDF a překlad malé šablony. Materiály fungují v prohlížeči; Python je potřeba jen pro vývojové nástroje/testy, ne pro čtení ani běh přeložených C++ řešení. Konkrétní povolené programy, překladač a pravidla zkoušky je stále nutné ověřit z aktuálních školních pokynů; tyto dodané přednášky samy povolení neurčují.
