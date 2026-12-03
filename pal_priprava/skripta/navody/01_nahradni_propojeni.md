# Náhradní propojení

[Samostatný program C++17](../cpp/01_nahradni_propojeni.cpp) · [Zadání a popis ve skriptech, strany 4–10](../../zdroje/pal_skripta.pdf#page=4) · [Kruskal a DSU](../../algoritmy/mst.md)

## Co má program zjistit

Nejprve vybuduj nejlevnější síť propojující všechny budovy. Pak z této sítě nanečisto odeber její nejlevnější kabel. Vypiš všechny původně nevybrané kabely, které znovu spojí síť a mají cenu mezi oběma limity včetně.

Kabel je **hrana**, budova **vrchol**. **Kostra** propojí všech N budov bez okružní trasy. Její cena je součet přesně N − 1 kabelů. **Komponenta** je skupina budov, mezi nimiž se dá cestovat. **DSU** je pomůcka na slučování těchto skupin. `najdi(v)` dá zástupce skupiny budovy v, `spoj(a,b)` obě skupiny sloučí a řekne, jestli byly různé.

## Vstup a výstup

- První řádek `N M C1 C2` znamená počet budov, počet nabízených kabelů, dolní a horní mez ceny náhrady.
- Následuje M trojic `A B C`. Kabel jde použít oběma směry. Budovy jsou číslované od 0 do N − 1. Všechny ceny jsou různé.
- Vypiš cenu původní nejlevnější sítě. Poté vypiš jeden řádek `A B C` pro každou náhradu. Vždy platí A < B. Řádky se řadí podle A, při shodě podle B, při další shodě podle C.

## Projdi si malý příklad

Máš kabely `0 1 1`, `1 2 2`, `0 2 3` a obě meze jsou 3. Kruskal vezme první dva kabely, tedy cena sítě je 3. Po odebrání kabelu `0 1 1` zůstane budova 0 sama a budovy 1, 2 jsou spolu. Kabel `0 2 3` spojuje právě tyto dvě skupiny. Výstup má řádky `3` a `0 2 3`.

## Jak sledovat kód

1. V `main` sjednoť pořadí konců kabelu a seřaď hrany podle ceny.
2. Procházej je od nejlevnější. `puvodni.spoj` vrátí `true` právě u hrany, která spojí dva dosud oddělené kusy. Započti její cenu. První taková hrana je ta poruchová.
3. Do `bezPoruchove` vlož každou další vybranou hranu. V tomto DSU zůstanou po dokončení přesně dvě skupiny.
4. Projdi všechny původní hrany. Vynech poruchovou, zkontroluj cenu a vytáhni zástupce obou konců z `bezPoruchove`. Různí zástupci znamenají, že máš náhradu. Žádná další hrana kostry už mezi skupinami vést nemůže.
5. Seřaď výsledky pomocí `tie`, která postupně porovná A, B a cenu, a vypiš je.

## Jak řešení upravit

- Pro kabel zadaný konkrétní dvojicí změň podmínku pro `poruchova` při stavbě kostry. Má-li být odstraněna hrana vybraná až po výpočtu, ulož si průběžně všechny vybrané hrany a teprve potom vytvoř `bezPoruchove`.
- Pro jednu nejlevnější náhradu si při hledání průběžně ukládej nejlevnější nalezenou hranu. Pro výpis všech náhrad potřebuješ řazení podle zadání.
- Při číslování 1 až N odečti jedničku na vstupu a vrať ji při výpisu. DSU ponech nad indexy 0 až N − 1.
- Při shodných cenách může existovat víc stejně levných koster. Zkontroluj, zda zadání určuje, kterou kostru a poruchovou hranu máš použít.

## Ověření a rozdíly proti skriptům

- Zkus hranu s cenou rovnou dolní nebo horní mezi. Obě krajní ceny projdou. Zkus také zadat konce kabelu v opačném pořadí.
- Java kód na stranách 7–8 používá nedeklarované `swap` a v Primově frontě při vyjmutí nezahazuje už uzavřený vrchol. Například u hran `0 1 1`, `1 2 2`, `0 2 4`, `2 3 6`, `0 3 7` může podruhé započítat vrchol 2 s cenou 4 a skončit před připojením vrcholu 3. Správná cena je 9. Tato verze použije Kruskala a dvě sady komponent.
- Řazení hran i náhrad trvá dohromady O(M log M). DSU nad N vrcholy a seznamy hran potřebují O(N + M) paměti.
