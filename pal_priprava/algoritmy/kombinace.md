# 19 · Podmnožiny, permutace a prohledávání

## A · Vyber variantu

Pro výběry bez pořadí vyjmenuj všechny `k`-podmnožiny indexů. Pro všechna pořadí celého seznamu vyjmenuj jeho permutace. Pro hledání jediného objektu podle pořadí použij [rank a unrank](rank.md).

## B · Připrav vstup

Pro podmnožiny načti počet prvků `n` a velikost výběru `k`, kde `0 <= k <= n`. Pro permutace předej `std::vector<int> values`. Jestliže stejně hodnotné prvky zadání rozlišuje, permutuj jejich různé indexy a hodnoty z nich teprve přečti.

## C · Zkopíruj kód

Celý soubor lze rovnou přeložit v C++17. Pro odevzdání nahraď ukázkový `main` načtením skutečného vstupu a výpisem podle zadání.

<!-- CPP: postupy/kombinace.cpp -->

## D · Zavolej funkci a uprav výstup

`for_subsets(n, k, visit)` postupně předává `visit` rostoucí seznamy indexů. `for_permutations(values, visit)` předává různé permutace hodnot v lexikografickém pořadí. V těle `visit` kandidáta vypiš nebo vyhodnoť. Pro všechny velikosti zavolej `for_subsets` pro každé `k` od 0 do `n`, pokud pořadí po velikostech vyhovuje zadání. Ukázka tiskne nejprve tři podmnožiny a potom tři permutace.

Ukázkový program vytiskne

```text
0 1
0 2
1 2
1 1 2
1 2 1
2 1 1
```

## Podrobnosti a reference

**Kombinatorika · Postup / pseudokód**

## Kdy tuto kartu otevřít

Počet vybíraných prvků je malý nebo zadání skutečně žádá všechny možnosti. Je rozdíl mezi podmnožinou, uspořádanou k-ticí a permutací.

## Postup krok za krokem

1. Pojmenuj jeden kandidát: maska, rostoucí seznam k prvků, nebo pořadí všech prvků.
2. Spočítej počet kandidátů: 2^N, C(N,k), N! nebo N!/(N−k)!.
3. Podmnožiny: masky 0..2^N−1; k-podmnožiny generuj rostoucím výběrem, aby nevznikaly duplicity.
4. Permutace: seřaď vstup a použij do/while(next_permutation). Prázdná permutace je jeden kandidát.
5. V backtrackingu zamítej už neplatný prefix. Pro optimalizaci odvoď optimistickou mez; zamítej jen tehdy, když ani tato mez nemůže překonat nejlepší řešení.

## Malý příklad

Ze šesti prvků vybírám tři bez pořadí: 20 možností. Výběr tří v pořadí: 120. Generovat permutace všech šesti a brát první tři dává každou trojici šestkrát.

## Co přesně upravit pro nové zadání

Vybírej pozice, pokud se stejné hodnoty považují za různé objekty. Pokud je důležitá jen hodnota, odstraň duplicity nebo používej počty. Pro DP[mask][last] reprezentuje maska již vybrané objekty a last konec cesty, viz Hamilton.

## Čas a paměť

Čas alespoň úměrný velikosti výstupu. 20! se vejde do uint64_t, ale nikdy to neznamená, že je možné 20! kandidátů vypsat. Paměť backtrackingu O(N), maskové DP exponenciální.

## Kdy se tento postup pokazí

`1<<N` používá typ int; pro masky použij `1ULL<<N`, jen pro N<64. Samotné malé N bez vyčíslení 2^N/N! nestačí.

## Podklady a návaznosti

[pal06, s. 2–5, 15–22](../zdroje/prednasky/pal06.pdf#page=2); [combi_notes, s. 4–18](../zdroje/prednasky/combi_notes.pdf#page=4); [kombi1](../zdroje/cviceni/kombi1.pdf#page=1).
