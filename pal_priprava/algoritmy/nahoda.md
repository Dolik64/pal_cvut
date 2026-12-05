# 24 · Cykly, náhodný výběr, Miller–Rabin a rho

## A · Vyber variantu

Spusť Floydův algoritmus, když je další stav jednoznačně určen a chceš délku předperiody a periody trajektorie od konkrétního seedu. Fisher–Yates, Miller–Rabin a Pollardovo rho jsou jen v referenci níže.

## B · Připrav vstup

Připrav počáteční stav `u64 seed` a funkci nebo lambdu `next`, která bere a vrací jeden `u64`. Je-li stav složený z více hodnot, musí jejich uložení do čísla zachovat rozdíly mezi všemi stavy. Trajektorie musí vstoupit do cyklu.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/nahoda.cpp -->

## D · Zavolej funkci a uprav výstup

`auto [prefix, period] = cycle(seed, next);` vrací počet kroků do prvního stavu cyklu a počet kroků k oběhnutí cyklu. Pro samotnou periodu vytiskni `period`. Ukázková trajektorie je `0 → 1 → 2 → 3 → 2`.

Ukázkový program vytiskne

```text
2 2
```

## Podrobnosti a reference

**Čísla · C++ modul**

## Kdy tuto kartu otevřít

Generuješ deterministickou posloupnost, potřebuješ periodu bez tabulky, rovnoměrné zamíchání, test velkého prvočísla nebo rychlejší rozklad než dělením.

## Postup krok za krokem

1. Floyd: pomalý stav postupuje f, rychlý f∘f. Po setkání vrať jeden na seed a oba posouvej po jednom; další setkání je vstup do cyklu. Oběh odtud změří periodu.
2. Rovnoměrné míchání: Fisher–Yates pro i=N−1..1 vybere j rovnoměrně z 0..i a prohodí a[i],a[j].
3. Redukce náhodné hodnoty: odmítni konec rozsahu, který netvoří celý násobek cílové velikosti, teprve pak použij modulo.
4. Miller–Rabin: n−1=2^s·d, d liché; pro bázi a zkoušej a^d mod n a opakované čtverce. Pokud nezískáš povolené 1/−1, n je složené.
5. Pollard rho: iteruj např. x²+c mod n dvěma rychlostmi, hledej gcd(|x−y|,n). Pokud gcd=n, restartuj s jiným seed/c; nalezený netriviální d rekurzivně rozlož.

## Malý příklad

Funkce f(x)=(x+1) mod 5 od seedu 2 má předperiodu μ=0 a periodu λ=5. Pro rovnoměrné 0..10 ze dvou hodů kostkou získej 0..35, odmítni 33..35, zbytek modulo 11.

## Co přesně upravit pro nové zadání

`cycle(seed,f)` je otestovaný Floyd v modulu; musí existovat cyklus. Miller–Rabin a Pollard rho nejsou součástí tohoto nového modulu. Ověřený pro konkrétní úlohu použitý test prvočíselnosti je v [Lehmer řešení](../reseni/lehmer.cpp); zkontroluj jeho typy a rozsah, než jej přeneseš.

## Čas a paměť

Floyd O(μ+λ) volání a O(1) paměti. Miller–Rabin je v obecné náhodné variantě pravděpodobnostní; pevné báze jsou deterministické jen pro prokázaný omezený rozsah. Rho má očekávaný, nikoli pevně garantovaný čas.

## Kdy se tento postup pokazí

Fermatův test může projít i pro složená Carmichaelova čísla. Rovnoměrné rand()%k není obecně rovnoměrné. Nepředpokládej, že simulace periody 10^12 skončí rychle jen proto, že nepotřebuje paměť.

## Podklady a návaznosti

[pal07_2015, s. 3–4, 24–28](../zdroje/prednasky/pal07_2015.pdf#page=24); [cvrndprimes 1–3](../zdroje/cviceni/cvrndprimes.pdf#page=1).

[Otevřít C++ modul](../sablony/cisla.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
