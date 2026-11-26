# Nejbližší centra a nejlevnější potrubí

[Kód](../reseni/utility_pipes.cpp) · [Zadání](../zadani/utility_pipes.txt) · [První test](../tests/utility_pipes/sample1.in)

Každá farma patří svému jednoznačně nejbližšímu hubu podle součtu délek cest.
Farmy se shodou více nejbližších hubů vyřadíme. Potom uvnitř každé oblasti
postavíme síť s nejmenší celkovou délkou potrubí.

## Tři fáze

1. Dijkstra začíná současně ve všech hubech se vzdáleností 0.
2. Vrcholy seřadíme podle `dist`. Po hranách splňujících
   `dist[u] + w == dist[v]` přenášíme vlastníka oblasti.
3. Kruskal vybírá hrany se stejným jednoznačným vlastníkem na obou koncích.

Vlastník `owner[u]` je ID hubu, `-1` znamená dosud neurčený stav a `-2`
znamená nejednoznačnost. Dvě různé nejkratší cesty od **stejného** hubu
nezpůsobují vyřazení. Dvě různá ID zdrojů už ano. Jakmile je předchůdce
nejednoznačný, přenese nejednoznačnost i po dalších hranách nejkratších cest.

Váhy jsou přísně kladné, takže při zpracování v pořadí vzdáleností jsou všichni
předchůdci hotovi. Tato vlastnost je důvodem, proč druhá fáze funguje bez
opakovaného vracení do fronty.

## Proč následuje kostra

Nejkratší cesta určuje příslušnost farmy. Výsledná potrubní síť však nemusí
obsahovat nejkratší cestu pro každou farmu. Cílem je minimální **součet všech
položených trubek**. Proto znovu použijeme všechny hrany uvnitř jedné oblasti.
Jednoznačně přiřazený vrchol má nejkratší cestu ke svému hubu celou v téže
oblasti, takže oblast zůstává souvislá i po vyloučení nejednoznačných farem.

## Co upravit

- Jiná cena budování než délka cesty vyžaduje dva údaje hrany: jednu váhu pro
  Dijkstru a druhou pro řazení v Kruskalovi.
- Při shodě vybírat menší ID místo vyřazení znamená změnit sloučení vlastníků:
  porovnávej ID hubů, nikoliv počet nejkratších cest.
- Pokud je vzdálenost počet hran, první fáze může být vícezdrojové BFS.
- Nulové váhy porušují přísné pořadí druhé fáze; bez dalšího zpracování nulových
  komponent je nepovoluj. Záporné váhy navíc ruší použití Dijkstry.

## Složitost a test

Řazení hran `O(M log M)`, Dijkstra s použitou frontou nejvýše `O((N+M) log(N+M))`,
řazení vrcholů `O(N log N)`, paměť `O(N+M)`. Zkus dva huby spojené přes farmu
stejně dlouhými silnicemi a ještě jednu farmu navázanou za ni. Obě farmy musí
být vyřazené, i když druhá není přímo sousedem žádného hubu.
