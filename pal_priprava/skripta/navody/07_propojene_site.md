# Propojené sítě

## Co počítáš

Z jedné velké sítě vyčti, kolik budov má který ze dvou typů lokální sítě. Typ určuje tvar stromu při pohledu od hlavního serveru. Ten je **kořenem**, takže dvě stejné neoznačené sítě mohou mít jiný typ, pokud se hlavní server nachází na jiném místě ve stromu.

## Vstup a výstup

Na prvním řádku je `N M`, tedy celkový počet uzlů a spojení. Následuje `M` neorientovaných dvojic `a b`. Uzly jsou od 0 do `N-1`. Vypiš dva počty vzestupně. Pokud existuje jen jeden typ, první počet je 0.

## Zkus si to ručně

Páteř je trojúhelník `0–1–2–0`. Na serveru 0 visí jeden list 3, na serveru 1 jeden list 4 a server 2 je v budově sám. Začni listy 3 a 4. Po jejich odebrání zůstane trojúhelník. Kořeny 0 a 1 mají stejný seznam dětí obsahující jeden list. Kořen 2 má prázdný seznam. Výstup je `1 2`.

## Kde to najdeš v programu

1. `spocitej_typy` spočítá stupně a vloží všechny listy do fronty. Vrchol s jedním zbývajícím sousedem má v lokálním stromu rodiče právě v tomto sousedovi.
2. Každý list, který právě odebíráš, už má hotové kódy všech dříve odebraných dětí. `SlovnikTvaru::cislo_tvaru` je seřadí a stejnému seznamu vždy přidělí stejné číslo. Číslo přidá rodiči. Po snížení stupně rodiče na 1 může být rodič dalším listem.
3. Uzly páteře nikdy nespadnou na stupeň 1, protože každý z nich má dva sousedy na páteřní smyčce. Po vyprázdnění fronty těmto kořenům také přiřaď čísla. Výsledek vznikne počítáním shodných čísel kořenů.

## Jak program přizpůsobit

- Pro více než dva typy změň poslední počítání ve `spocitej_typy` na mapu `typ → počet`. Odebírání listů ani tvorbu typu stromu přepisovat nemusíš.
- Jsou-li hlavní servery přímo zadané, nech je ve frontě vynechané a na konci spočítej tvary těchto označených kořenů.
- Pokud má páteř slepé větve, odřezávání je odebere spolu s lokálními sítěmi. Pak potřebuješ další pravidlo, podle něhož lze hlavní server poznat.
- Pro porovnávání všech budov zachovej jednu instanci `SlovnikTvaru`. Číslo ze samostatného slovníku může označovat jiný tvar.

## Čas, paměť a hraniční zkoušky

Odřezání listů trvá `O(N+M)`. Pro uzel s `d` dětmi trvá řazení jeho podpisu `O(d log(d+1))`. Tyto náklady se sčítají přes všechny uzly. Kód ukládá čísla tvarů místo celých zápisů podstromů, takže potřebuje `O(N+M)` paměti. Uzel může mít hodně dětí, což je důvod, proč zde zvlášť počítáme cenu řazení uvedenou ve skriptech jako součást lineárního průchodu.

Zkus síť složenou pouze z páteře, přidané zkratky mezi servery, shodné budovy s různým číslováním a dvě stejné cesty se serverem jednou uprostřed a podruhé na konci.

[Skripta, str. 39–42](../../zdroje/pal_skripta.pdf#page=39) · [Izomorfismus stromů](../../algoritmy/strom_iso.md) · [Fronta a průchod](../../algoritmy/bfs.md)
