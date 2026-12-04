# Slovní hra

## Co počítáš

Mezi dvojicí slov povol jeden tah, když se dají přeměnit nejvýše `L` vloženími, smazáními či přepsáními znaků. Každé slovo je uzel a každý povolený tah je hrana. Pro každou dosažitelnou dvojici slov najdi nejmenší počet tahů. Z těchto počtů vypiš maximum. Tento výsledek se nazývá **průměr grafu** a u nesouvislého grafu bereme maximum mezi jeho souvislými částmi.

## Vstup a výstup

První řádek je `L N`, následuje `N` slov, každé nejvýše 20 malých písmen. Výstup je jedno číslo. Počítej tahy, tedy hrany na cestě. Pro jediné slovo je odpověď 0.

## Zkus si to ručně

S limitem 1 projdi `post → host → hose → house`. V každém tahu stačí jeden znak přepsat nebo vložit. Přímý tah z `host` do `house` potřebuje více než jednu změnu, takže ve slovní zásobě z prvního příkladu má nejkratší cesta mezi `post` a `house` délku 3. Slovo `pause` je odpojené. Při volbě této dvojice počítáme čtyři slova a tři tahy.

## Kde to najdeš v programu

1. `jedna_transformace` nejdřív porovná délky obou slov. Když se liší o více než `L`, spojení nemůže existovat. Jinak počítá Levenshteinovu vzdálenost. Pro krátká slova používá Myersův bitový výpočet. Jeden bit zastupuje jeden znak prvního slova a každý další znak druhého slova aktualizuje celý sloupec pomyslné tabulky.
2. `sestroj_graf` vyzkouší každou dvojici jednou. Povolený tah zapíše oběma směrům. Pro uzly s málo sousedy uloží jejich explicitní seznam, u uzlů s více sousedy použije bloky po 64 bitech.
3. `bfs` vezme počáteční slovo s cenou 0 a do fronty přidává každého dosud nenavštíveného souseda s cenou o 1 vyšší. První návštěva dává nejmenší možný počet tahů. Poslední prvek fronty má nejvyšší dosaženou vzdálenost.
4. `nejdelsi_nejkratsi_cesta` opakuje BFS ze všech slov. První průchod každou souvislou částí navíc zjistí počet jejích slov. Další průchody v této části mohou skončit, jakmile našly všechna její slova.

## Jak program přizpůsobit

- Pro dotaz na konkrétní dvojici spusť `bfs` jen z požadovaného startu. V cíli přečti uložený počet kroků a ošetři případ, kdy do fronty vůbec nepřijde. Pro vypsání slov na cestě zaznamenej rodiče při vložení souseda do fronty.
- Pokud dostaneš delší slova a menší slovník, vyměň `jedna_transformace` za obyčejnou tabulku Levenshteinovy vzdálenosti. Levý a horní okraj je počet znaků, které musíš smazat nebo vložit. V každé další buňce vezmi minimum horní buňky plus 1, levé plus 1 a šikmé plus 0 při shodě znaků či plus 1 při neshodě. Výsledek porovnej s limitem. Stavbu grafu a BFS můžeš použít beze změny.
- Pokud má každý tah jinou cenu, fronta už obecně nedává optimální cesty. Vyber algoritmus pro nejkratší cesty podle ceny hran. U jednosměrných tahů vynech zápis obrácené hrany a předčasné ukončení BFS podle velikosti souvislé části.

## Čas, paměť a hraniční zkoušky

Pro `N` slov délky nejvýše `K <= 20` stojí porovnání všech dvojic `O(N²·(K+1))` času. Označ `E` počet hran a `B = ceil(N/64)` počet 64bitových bloků jednoho řádku. Jedno BFS je shora omezeno `O(N + min(E, N·B))`, spouští se až `N`krát. Paměť je `O(N·B + N·(K+1))`.

Zkus jediné slovo, dvojici zcela odpojených slov, vložení znaku na kraj, shodná slova a téměř úplný graf. Na řetězu `post → host → hose → house` zkontroluj, že výstup počítá tři tahy.

[Skripta, str. 57–61](../../zdroje/pal_skripta.pdf#page=57) · [BFS](../../algoritmy/bfs.md) · [Levenshteinova vzdálenost](../../algoritmy/editace.md)
