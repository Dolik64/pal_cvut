# Dvojice podřetězců s přesně danou změnou

[Kód](../reseni/matching_pairs.cpp) · [Zadání](../zadani/matching_pairs.txt) · [První test](../tests/matching_pairs/sample1.in)

Počítáme nepřekrývající se dvojice podřetězců. Buď mají oba délku L a liší se
na přesně K pozicích, nebo má jeden délku L a druhý vznikne odstraněním jednoho
souvislého bloku délky K. Rozhodují pozice, ne jen obsah řetězců.

## Předpočítané tabulky

`lcp[i][j]` udává délku společného začátku suffixů na pozicích i a j.
Pokud jsou znaky stejné, hodnota je `1+lcp[i+1][j+1]`, jinak 0.
`mismatch[i][j]` udává počet rozdílů při souběžném procházení suffixů až do
konce kratšího z nich. Počet rozdílů prvních L znaků tedy je
`mismatch[i][j] - mismatch[i+L][j+L]`.

Tabulky počítáme odzadu. V programu jsou ploché: index buňky získá `at(i,j)`.
Dodatečný nulový řádek a sloupec umožňují přístup přesně za konec textu.

## Nahrazení a odstranění

Pro nahrazení zkoušíme pouze `j >= i+L`: obě části mají stejnou délku a
prohozením pořadí nevzniká další dvojice. Počet rozdílů musí být **rovný K**.

Pro odstranění má první úsek délku L, druhý délku `shorter=L-K`. Kratší úsek
může ležet vlevo i vpravo. Nejprve vezmeme jejich nejdelší společný prefix
`p=min(shorter,lcp[i][j])`. Pak vyzkoušíme odstranit K znaků hned za ním:
zbytek musí splnit `lcp[i+p+K][j+p] >= shorter-p`.

Stačí jediná taková pozice odstranění. Pokud existovalo platné odstranění
dříve, lze ho posunout doprava až na konec společného prefixu: posunutá část
se na obou stranách shoduje a zbytek už byl shodný v původním řešení.

## Zvláštnosti počítání

Stejná dvojice pozic se počítá jednou i tehdy, když lze odstranit blok na
více místech. Pro K=0 počítáme identické nepřekrývající se úseky jen jednou;
potvrzuje to druhý příklad s výsledkem 10. Nepřičítáme další kopii za nulové
odstranění. Úseky se smějí těsně dotýkat, ale nesmějí sdílet znak.

## Úpravy a složitost

Při změně na „nejvýše K náhrad“ lze v první části změnit `== k` na `<= k`;
odděleně musíš rozhodnout, co nové zadání požaduje v části s mazáním.
Nesouvislé mazání by už nebylo tímto algoritmem pokryto.

Čas i paměť jsou `O(n^2)`. Dvě tabulky 32bitových čísel při n=2000 zabírají
přibližně 32 MB v desetinných jednotkách. Tento postup nepřenášej na milion
znaků. Výsledek se ukládá do `long long`.
