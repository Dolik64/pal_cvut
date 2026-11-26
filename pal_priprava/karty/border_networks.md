# Shodné okrajové podstromy

[Kód](../reseni/border_networks.cpp) · [Zadání](../zadani/border_networks.txt)

V T2 počítáme okrajové sítě, které mají požadovanou velikost a výšku a jejichž
tvar existuje alespoň jednou v T1. Četností v T1 výsledek nenásobíme.

## Dekódování a centra

Certifikát používá 0 pro otevření vrcholu a 1 pro jeho uzavření. Vnoření určuje
vztah rodič–dítě. Má-li certifikát dva vrcholové bloky, jejich kořeny spojíme
hranou. Tato konvence odpovídá přiloženým příkladům PAL. Program kontroluje
vyváženost a počet kořenů, poté centra přepočítá odstraňováním listových vrstev.

Strom zakořeníme od jednoho či dvou center. Hranu mezi dvěma centry nepoužijeme
jako rodičovskou hranu: obě centra jsou kořeny. Každý necentrální vrchol pak
určuje právě jednu okrajovou síť, totiž svůj podstrom.

## Kanonické typy

Vrchol zpracujeme až po jeho dětech. Velikost je 1 plus součet velikostí dětí,
výška je maximum jejich výšek plus 1, list má výšku 0. Typ podstromu je určen
seřazeným seznamem typů dětí. Tento vektor uložíme do společného slovníku obou
stromů a přiřadíme mu celé číslo. Hashovací tabulka kontroluje i přesnou rovnost
vektorů, takže kolize hashe nemění výsledek.

Příliš velké nebo vysoké podstromy neinternujeme. Jejich předci také nemohou
splnit horní meze, ale všechny jejich potomky jsme již samostatně zpracovali.
V T1 označujeme přítomné vyhovující typy, v T2 počítáme jejich výskyty.

## Úpravy a výkon

Pokud jsou děti uspořádané, odstranění řazení typů změní ekvivalenci na shodu
pořadí. Značku vrcholu přidej do kanonického klíče. Pro obecný graf tento
postup neplatí: využívá jednoznačnou stromovou strukturu.

Průchody a hledání center jsou lineární; řazení dětí dohromady nejvýše
`O(N log N)`. Hashovací slovník má očekávaně lineární práci vzhledem k délce
klíčů, v nejhorším případě záleží na kolizích. Paměť je `O(N)` plus slovník
typů. Celý průchod je iterativní kvůli limitu tří milionů vrcholů.
