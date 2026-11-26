# Kombinované generátory a nesoudělné moduly

[Kód](../reseni/combined_lcg.cpp) · [Zadání](../zadani/combined_lcg.txt)

Nejdřív vybíráme prvočíselná p v intervalu, pro která p−1 obsahuje druhou
mocninu nějakého lichého prvočísla. Mocnina dvojky sama nestačí.

## Matematické zjednodušení

Polož a=(p−1)/2. Číslo p=2 už odpadlo předchozím filtrem, takže a je kladné.
Rovnost NSN ze zadání se změní na `lcm(a1,...,aR)=a1*...*aR`. To je právě
podmínka, že jsou všechna a párově nesoudělná: každý prvočinitel se může
vyskytovat nejvýše v jednom z nich.

Síto `smallest` dává současně prvočíselnost a nejmenší prvočinitel pro rozklady.
Pro vybrané kandidáty předpočítáme kompatibilitu pomocí gcd. Potom rekurze
vybírá R-prvkovou množinu; po každé volbě zbývají jen kandidáti kompatibilní
se všemi dosavadními volbami.

## Bitové množiny

Kompatibilitu ukládáme do 64bitových slov. Další kandidáti vznikají průnikem
bitových množin. Uchováváme pouze hrany k větším indexům, takže každá množina
modulů vznikne právě jednou, nikoliv R! různými pořadími.
Pokud nezbývá dost kandidátů, větev končí; při poslední volbě stačí počet bitů.

## Úpravy a složitost

Jiná podmínka jednotlivého modulu mění filtr při faktorizaci. Jiná podmínka
společné periody může změnit kompatibilitu a pak je potřeba znovu odvodit,
zda ji vůbec lze vyjádřit pouze po dvojicích.

Síto má čas `O(U log log U)` a paměť `O(U)`, kompatibilita K kandidátů
`O(K^2 log U)` času a `O(K^2/64)` slov. Vlastní výběr má v nejhorším případě
exponenciální počet větví; R≤8 a prořezávání jsou podstatné.
