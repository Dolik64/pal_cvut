# Silné křižovatky a náklady na rozvoz

[Kód](../reseni/swimming_pools.cpp) · [Zadání](../zadani/swimming_pools.txt)

Hrana mezi různými silně souvislými komponentami je slabá. Slabý vrchol má
aspoň jednu takovou odchozí hranu. Ostatní vrcholy jsou silné. Nejprve hledáme
maximum počtu cílů a pak minimum nákladů mezi stejně dobrými kandidáty.

## Postup

1. `scc` určí komponenty původního grafu.
2. Pro mezikomponentovou hranu označíme pouze její počáteční vrchol jako slabý.
3. Odstraníme všechny slabé vrcholy a spočítáme SCC znovu.
4. Variabilita silného vrcholu je velikost jeho nové SCC minus 1.
5. Jen v největších SCC počítáme BFS vzdálenosti mezi všemi dvojicemi vrcholů.

Druhé SCC je nutné: v původním grafu mohla vzájemná dostupnost využívat
vrchol, který jsme odstranili. Při BFS smíme využít pouze silné vrcholy.

## Bitové BFS

Jeden bit v řádku `adjacency[u]` odpovídá jednomu sousedovi. Sjednocení sousedů
vrcholů aktuální vrstvy provádíme operací OR nad 64bitovými slovy. Potom
odstraníme už navštívené vrcholy. To šetří práci v hustých grafech.

Když BFS ze source objeví v ve vzdálenosti d, přičte `2*d` do ceny source a
`d` do ceny v. Po průchodu všech zdrojů má každý kandidát přesně součet
`2*d(x,y)+d(y,x)`. Další BFS v obráceném grafu tedy už není potřeba.

## Co změnit

Změna vah cesty ven a zpět mění dva přírůstky do `cost`. Změna definice
bezpečnosti mění označování slabých vrcholů, ale může vyžadovat i jiné filtrování
grafu. Při použití pouze jednoho kandidátního startu není možné automaticky
vynechat ostatní BFS, pokud chceš dál z jejich běhů získávat součet zpátečních
vzdáleností; ten pak dopočítej BFS v obráceném grafu.

Čas má horní mez `O(N^2*ceil(N/64)+N^2+M)`, paměť `O(N*ceil(N/64)+N+M)`.
Tato reprezentace je určená pro N≤3000. Pro milion vrcholů použij jinou
reprezentaci, samotná bitová matice by byla příliš velká.
