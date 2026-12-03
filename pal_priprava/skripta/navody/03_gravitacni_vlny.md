# Nová síť pro pozorování gravitačních vln

[Samostatný program C++17](../cpp/03_gravitacni_vlny.cpp) · [Zadání a řešení ve skriptech, strany 18–24](../../zdroje/pal_skripta.pdf#page=18) · [Kruskal a DSU](../../algoritmy/mst.md) · [DFS](../../algoritmy/dfs.md)

## Co má program zjistit

Postav strom propojující všechny detektory. Nejdřív se počítá, kolik hran jedné a téže délky může být ve stromu. Co největší počet má přednost před cenou. Mezi stromy, které tento rekord splní, vyber nejkratší součet délek.

**Použitelnost skupiny** je počet hran určité délky, které lze vybrat bez kružnice. Zjistíš jej jedním průchodem skupiny přes `Komponenty` neboli DSU. Strom doplníš **Kruskalem**, tedy výběrem od nejlevnějších hran a vynecháním těch, které uzavírají kružnici.

## Vstup a výstup

- První řádek má `N M`, počty detektorů a možných propojení.
- Následuje M řádků `D1 D2 L` s čísly konců kabelu a jeho délkou. Propojení je obousměrné. Čísla detektorů jsou 1 až N.
- Vypiš součet délek výsledných N − 1 propojení. Součet drž v `long long`, protože jednotlivé délky mohou dosahovat miliardy.

## Projdi si malý příklad

V prvním příkladu skript mají délku 5 hrany `1 5` a `5 4`, délku 6 mají hrany `1 2` a `2 3`. Obě skupiny mají použitelnost 2. Při vynucení hran délky 5 nejlevnější doplnění přidá `5 3` za 1 a jednu hranu délky 6 k detektoru 2. Vyjde 17. Při vynucení délky 6 přidej `5 3` za 1 a `4 1` za 2. Vyjde 15, které je výsledkem.

## Jak sledovat kód

1. `najdiSkupiny` po seřazení hran prochází souvislé úseky se stejnou délkou. Spočítá spojení, která v každém úseku projdou přes `spoj`. Po skupině obnoví dotčené konce, aby se další délka zkoušela samostatně.
2. `nejkratsiSit` najde obyčejnou minimální kostru. Pokud tato nejlevnější síť už rekord splnila, hned vypíše její cenu.
3. U ostatních případů se zkoušejí všechna vítězná seskupení délky. `cenaSeSkupinou` vloží les z dané skupiny jako první. K doplnění potom stačí hrany jedné obyčejné minimální kostry. Pokud přidáš hranu vynuceného lesa do kostry, vznikne kružnice a stačí z ní odebrat nejdelší hranu, kterou smíš odebrat. Opakováním udržíš nejlevnější doplnění dosud vloženého lesa.
4. Krok 3 by byl pomalý na celé kostře pro každou skupinu. `cenaSeSkupinou` proto z původní kostry zachová jen konce vynucených hran a místa, kde se cesty mezi nimi větví. Tato zmenšená kostra se nazývá **virtuální strom**. `spolecnyPredek` najde odbočku pro dvě místa a `maximumNaCesteNahoru` najde nejdelší hranu na nečleněném úseku.
5. Z každého takového úseku lze vynechat nejvýše jednu hranu. Při dvou přerušeních by prostřední část zůstala odříznutá. Jestliže úsek přerušíš, nejlevnější je odebrat jeho nejdelší hranu. Cena v kódu tedy začíná cenou původní kostry zmenšenou o maximum každého úseku. Když Kruskal úsek zachová, vrátí jeho maximum zpět k součtu. K tomu se přičtou vynucené hrany.

## Jak řešení upravit

- Pro jednu předem zadanou povinnou délku vyber její skupinu. Pořád vezmi jen tolik hran, kolik jich jde vybrat bez kružnice.
- Pro malý vstup můžeš ponechat `najdiSkupiny`. Pro každou skupinu s největší použitelností založ nové DSU, vyber z ní maximum hran a potom Kruskalem projdi všechny hrany podle délky. Je to snazší na úpravu, pokud je počet kandidátů malý.
- Při změně zadání tak, že hodnotíš například součet **dvou** nejčastějších délek, postup jednou skupinou nestačí. Musíš změnit část, která vybírá a vynucuje skupiny.
- Při výpisu konkrétních hran by `maximumNaCesteNahoru` musela uchovávat i identifikátor odebírané hrany.

## Ověření a rozdíly proti skriptům

- Zkus trojúhelník s jedinou délkou. Tři dostupné hrany dají použitelnost 2. Zkus také všechny délky různé. Každá neprázdná kostra má rekord 1 a stačí obyčejný Kruskal. Pro jediný detektor vyjde 0.
- Skupiny o jediné hraně se zpracují přímo. Java registruje typicky pouze skupiny velikosti alespoň dva a poslední interval přidává bez kontroly velikosti. Hraniční případ jednoho detektoru má vlastní návrat 0.
- Skripta upozorňují, že opakované skenování všech M hran může být kvadratické. Zde má zmenšená kostra pro každou skupinu velikost úměrnou počtu jejích hran. Řazení a průchody skupinami dohromady trvají O(M log M + (N + M) log N). Tabulky skoků ve stromu potřebují O(N log N) paměti, hrany navíc O(M).
