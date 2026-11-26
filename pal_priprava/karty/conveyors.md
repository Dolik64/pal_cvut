# Dopravníky a cena obrácených hran

[Kód](../reseni/conveyors.cpp) · [Zadání](../zadani/conveyors.txt) · [První test](../tests/conveyors/sample1.in)

Ze skladu posíláme balíčky do zvolených zdrojových bodů. Z těchto bodů musí být
po původních směrech dostupná celá továrna. Cena dopravy balíčku je počet hran
projetých proti původnímu směru; obrácení se platí zvlášť pro každý balíček.

## Dvě nezávislé části

**Kam musíme poslat balíček:** spočítej SCC původního grafu. Každá komponenta
bez vstupní hrany z jiné komponenty musí obsahovat aspoň jeden zvolený zdroj.
Z jiných komponent se do ní dostat nelze. Tyto zdrojové komponenty zároveň
stačí: v DAG je každá komponenta dostupná z nějaké zdrojové komponenty.

**Kolik to stojí:** původní hranu `u → v` lze projet ve směru za 0 a proti
směru za 1. Nejkratší cesty ze skladu spočítá 0–1 BFS. Používá oboustrannou
frontu: zlepšení přes hranu 0 přidá dopředu, přes hranu 1 dozadu.

Výsledek je součet minimálních vzdáleností pro všechny zdrojové SCC.
Uvnitř SCC jsou všechny vrcholy vzájemně dostupné za 0, takže jejich optimální
vzdálenost ze skladu je stejná; program přesto přehledně vybírá minimum.

## Orientace polí

`g` obsahuje původní směry, `rg` obrácené. `incoming[c]` říká, zda do SCC c
vede nějaká původní hrana zvenčí. `dist[u]` počítá cenu doručení balíčku do u.
`settled` zajistí, že po konečném odebrání vrcholu už neprocházíme jeho hrany
znovu kvůli starší položce ve frontě.

## Úpravy

- Jiný sklad mění pouze načtený `central`.
- Pokud obrácení každé hrany stojí jinak a ceny jsou nezáporné, nahraď 0–1 BFS
  Dijkstrou. Pravidlo výběru zdrojových SCC zůstává při stejném požadavku pokrytí.
- Pokud by se jednou obrácená hrana zaplatila společně pro všechny balíčky,
  součet nezávislých nejkratších cest už není správným modelem.
- Použití neorientované souvislosti místo SCC by ztratilo informaci o tom,
  které skupiny potřebují vlastní zdroj.

## Složitost a test

Čas i paměť `O(N+M)`, součet cen je `long long`. Jednosměrný řetěz směřující
od skladu potřebuje 0 obrácení. Tentýž řetěz směřující ke skladu potřebuje
pro jediný balíček do opačného konce `N-1` obrácení.
