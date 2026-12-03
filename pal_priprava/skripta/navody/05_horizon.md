# Město Horizon

[Samostatný program C++17](../cpp/05_horizon.cpp) · [Zadání a návrh algoritmu ve skriptech, strany 32–33](../../zdroje/pal_skripta.pdf#page=32) · [SCC](../../algoritmy/scc.md) · [DP nad DAGem](../../algoritmy/dag.md) · [Bitové operace](../../algoritmy/bity.md)

## Co má program zjistit

Archeologové začínají na různých místech. Nejprve se musí sejít na jednom místě. Až od okamžiku setkání počítej různá místa navštívená společně. Mohou se vracet, ale každé místo zvyšuje výsledek jen jednou. Společná cesta musí končit v hlavním nalezišti.

**Silně souvislá komponenta** je skupina míst, kde lze dojít odkudkoliv kamkoliv uvnitř skupiny. Když do ní tým jednou dorazí, může celou projít a skončit u kteréhokoliv východu. Proto ji počítáme jako jediný bod s váhou rovnou počtu míst uvnitř. Šipky mezi skupinami tvoří **DAG**, takže po opuštění skupiny se do ní nelze vrátit.

## Vstup a výstup

- Na prvním řádku je `N M A P`. N je počet míst, M počet cest, A počet archeologů a P číslo hlavního naleziště.
- Druhý řádek má A navzájem různých čísel, odkud archeologové vyrážejí.
- Následuje M dvojic `S T`, každá označuje šipku z S do T. Místa jsou na vstupu číslovaná od 1 do N.
- Vypiš maximum různých míst na společné cestě včetně místa setkání a P. Zadání zaručuje, že se v P může sejít každý.

## Projdi si malý příklad

Ze startu 1 vede cesta do 3, ze startu 2 vede cesta do 4. Mezi 3 a 4 vedou cesty oběma směry a z 4 lze jít do cíle 5. Skupina `{3, 4}` má váhu 2 a oba archeologové se sejdou třeba v 3. Jejich společná cesta `3 → 4 → 5` dá výsledek 3. Kdyby se sešli až v 5, započítali by jen jedno místo.

## Jak sledovat kód

1. `Graf` drží cíle šipek v jednom dlouhém poli. Pomocí dvou indexů najde všechny sousedy daného vrcholu. Tím šetří paměť u milionu míst.
2. `najdiKomponenty` provede dva průchody Kosarajova algoritmu. V prvním zapíše pořadí dokončení vrcholů, v druhém od konce tohoto pořadí projde obrácené šipky. Dostane skupinu každého místa i velikost jednotlivých skupin. Mezi skupinami vedou šipky jen z menších ID do větších. `main` pak v seznamu nechá jen šipky mezi různými skupinami a nahradí konce jejich ID.
3. `nejdelsiDoCile` začne s hodnotou velikosti skupiny cíle. Výsledek pro skupinu je její velikost plus maximum z výsledků sousedů, kteří se mohou dostat do cíle. Protože menší ID ukazuje jen na větší, postup sestupně. Nulová hodnota označuje skupinu, odkud se do cíle nelze dostat.
4. `spolecneDostupne` ověří, kam se dostanou všichni. Jedna skupina startu má jeden bit v čísle. Bity se v pořadí od menších ID k větším šíří přes šipky pomocí `|`. Když se například v jednom místě setkají `001` a `110`, vznikne `111` a skupina je dostupná ze všech tří startů.
5. Jedno číslo má 64 bitů, takže víc startů se ověřuje ve více dávkách. Skupina může být místem setkání jen tehdy, když prošla každou dávkou. `main` mezi těmito skupinami vybere největší hodnotu z `nejdelsiDoCile`.

## Jak řešení upravit

- Když dostaneš jen jedno výchozí místo, stačí vzít hodnotu `nejdelsiDoCile` v jeho skupině. Společnou dostupnost nemusíš počítat.
- Když je cílové místo jiné, změň hodnotu `naleziste` před výpočtem. Pořadí a velikosti skupin pocházejí z cest a zůstávají použitelné.
- Když se místa nesmějí opakovat, už nelze zaručit, že při daném vstupu do skupiny a odchodu stihneš všechna její místa. Součet velikostí pak obecně nestačí.
- Pokud chceš výpis trasy mezi skupinami, ulož si u každého maxima z kroku 3 vybraného souseda a v závěru vybranou skupinu setkání. Pro výpis jednotlivých míst doplň hledání tras uvnitř SCC.

## Ověření a rozdíly proti skriptům

- Kapitola obsahuje návrh algoritmu, žádný Java program. C++ je nová implementace tohoto návrhu s iterativním DFS a dostupností po 64bitových dávkách.
- Zkus různé starty v jedné skupině, dva oddělené starty s možností setkání až v cíli a případ, kde společná cesta nemůže projít největší skupinou. Ověř také víc než 64 startovních skupin.
- V textu na straně 33 se popisuje samostatný průchod pro každého archeologa. Takový postup zabere v nejhorším případě O(A × (K + H)) pro K skupin a H hran mezi nimi. Tato verze používá R různých skupin startu a čas O(N + M + ⌈R / 64⌉ × (K + H)). Paměť je O(N + M).
