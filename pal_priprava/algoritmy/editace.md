# 17 · Hamming, Levenshtein a hledání s chybami

**Řetězce · C++ modul**

## Kdy tuto kartu otevřít

Vzor se smí lišit. Jen substituce a pevná délka → Hamming. Vkládání/mazání/substituce → Levenshtein. Operace předepsané v zadání mají přednost před názvem vzdálenosti.

## Postup krok za krokem

1. Definuj D[i][j] pro prefix vzoru délky i a prefix textu délky j.
2. Levenshtein: min(D[i−1][j]+1, D[i][j−1]+1, D[i−1][j−1]+[znaky se liší]).
3. Celé řetězce: D[0][j]=j a D[i][0]=i. Hledání libovolného podřetězce: D[0][j]=0, D[i][0]=i.
4. Poslední řádek pak dává nejmenší cenu výskytu končícího na hranici j. Ber konce s cenou ≤k.
5. Pro zákaz Replace vynech neshodnou diagonálu. Pro Hamming porovnávej jen okna přesně délky vzoru.

## Malý příklad

Vzor abc, text xxabc: globální LD=2, nejlepší podřetězec končící na konci má cenu 0. Rozdíl způsobí pouze inicializace prvního řádku.

## Co přesně upravit pro nové zadání

`edit_row(p,t,false).back()` = vzdálenost celých slov. `edit_row(p,t,true)` = ceny podle konců, `replace=false` dovolí jen Insert/Delete. Výsledek k neznamená existenci právě k editačních kroků: jde o minimální vzdálenost. Pro výpis všech začátků musíš uchovat více informací; samotná jedna cena nestačí.

## Čas a paměť

O(|p|·|t|), paměť dodaného modulu O(|t|). Pro globální rozhodnutí do k lze použít pás |i−j|≤k; pro libovolné starty v textu tento diagonální pás neplatí přímo.

## Kdy se tento postup pokazí

Když k≥|p|, může být přijat i prázdný výskyt po smazání celého vzoru. Víc operací, např. SWAP nebo vyříznutí bloku, vyžaduje novou rekurenci/stavy. Neměň náhodně minimum na maximum.

## Podklady a návaznosti

[paska09, s. 14–25](../zdroje/prednasky/paska09.pdf#page=14); [pal09_2025, s. 17–24](../zdroje/prednasky/pal09_2025.pdf#page=17); [ata3, úlohy 1–2, 6–10](../zdroje/cviceni/ata3.pdf#page=1).

[Otevřít C++ modul](../sablony/retezce.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
