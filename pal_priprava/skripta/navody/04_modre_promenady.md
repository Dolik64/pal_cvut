# Modré promenády

[Samostatný program C++17](../cpp/04_modre_promenady.cpp) · [Zadání a řešení ve skriptech, strany 25–31](../../zdroje/pal_skripta.pdf#page=25) · [SCC](../../algoritmy/scc.md) · [BFS](../../algoritmy/bfs.md) · [DP nad DAGem](../../algoritmy/dag.md)

## Co má program zjistit

Pohybuj se po šipkách. Bílá místa můžeš navštěvovat znovu. U modrých počítej každé místo jednou. Nejdřív získej největší počet různých modrých míst, potom mezi takovými procházkami zkrať počet prošlých hran.

**Silně souvislá komponenta**, zkráceně SCC, je oblast, kde se z každého vrcholu dostaneš do každého jiného a můžeš se vrátit. Každá oblast má právě jeden modrý vrchol. Jakmile přejdeš do jiné oblasti, zpět se nevrátíš, jinak by obě patřily do stejné SCC. Graf oblastí je proto **DAG**, tedy graf šipek bez orientované smyčky.

## Vstup a výstup

- Na prvním řádku je `N B M`. Máš N vrcholů, B modrých vrcholů a M orientovaných hran.
- Druhý řádek obsahuje B čísel modrých vrcholů. Všechna čísla vrcholů jsou od 0 do N − 1.
- Následuje M dvojic `A B`, každá znamená pohyb právě z A do B.
- Vypiš `V L`. V je maximum různých navštívených modrých vrcholů. L je nejmenší počet prošlých hran mezi procházkami s výsledkem V.

## Projdi si malý příklad

Uvnitř první oblasti jsou šipky `0 → 1` a `1 → 0`. Modrý je 0. Z 1 vede šipka do modrého 2, odkud už nic nevede. Projdi `0 → 1 → 2`. Získáš dva modré vrcholy a projdeš dvě hrany. Výstup je `2 2`. Kdybys začal v 1, cesta `1 → 2` by byla kratší, ale splnila by jen jeden modrý vrchol.

## Jak sledovat kód

1. `najdiKomponenty` provede Kosarajův algoritmus. První DFS na původních šipkách ukládá pořadí dokončení. Druhý DFS po obrácených šipkách začíná od naposledy dokončených vrcholů a každému přidělí ID oblasti. Šipka mezi oblastmi pak vždy vede od menšího ID k většímu.
2. `vzdalenostiOdModrych` pro každou oblast spustí BFS od jejího modrého vrcholu, drží se uvnitř oblasti a počítá kroky. Přímý graf dá vzdálenost od modrého vrcholu, obrácený graf dá vzdálenost k němu.
3. U šipky `a → b` mezi oblastmi získej délku přechodu jako `odModreho[a] + 1 + kModremu[b]`. Kroky uvnitř oblastí můžeš spojit, protože konec jednoho přechodu je přesně modrý vrchol, od kterého vychází další přechod.
4. `nejlepsiPromenada` drží u každé oblasti nejlepší dvojici počtu a délky. Na začátku v ní můžeš stát na modrém vrcholu, tedy dvojice `1 0`. Při přechodu přičti jeden modrý vrchol a délku přechodu.
5. `jeLepsi` nejprve porovná počet modrých vrcholů a při shodě vybere menší délku. Díky pořadí ID jsou všechny možnosti příchodu do oblasti vyřízené dřív, než z ní DP pokračuje.

## Jak řešení upravit

- Když je potřeba u každé skupiny navštívit více modrých vrcholů, jeden BFS od jednoho modrého vrcholu už nepopíše, jak uvnitř skupiny co nejkratší trasou sebrat všechny důležité body. Nejprve navrhni stav zahrnující navštívené body.
- Když jsou šipky kladně ohodnocené a minimalizuješ součet vah, změň oba směry BFS na Dijkstrův algoritmus. Při přechodu přičti váhu šipky místo jedničky.
- Když musí cesta začít na zadaném modrém vrcholu, inicializuj `1 0` jen v jeho oblasti. Ostatní označ jako nedosažitelné a žádnou nedosažitelnou dvojici nešiř.

## Ověření a rozdíly proti skriptům

- Když graf neobsahuje žádné hrany, odpověď je `1 0`. Zkus dvě možnosti stejného počtu modrých vrcholů a odlišné délky. Zkus také více šipek mezi stejnými oblastmi. DP je porovná jednotlivě.
- Skripta spojují rekurzivní Tarjanův algoritmus s BFS a DP. Tato verze použije iterativní Kosarajův rozklad a fáze spustí zvlášť. Zásobník z `vector` zvládne velký graf i s dlouhým řetězcem.
- Každá fáze čte hrany nejvýše konstantněkrát. Čas a paměť jsou O(N + M).
