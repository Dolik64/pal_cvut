# Přesný obraz malé sítě ve větší síti

[Kód](../reseni/network_transfer.cpp) · [Zadání](../zadani/network_transfer.txt)

Hledáme injektivní přiřazení nejvýše deseti vrcholů do sítě nejvýše třiceti
serverů. Zachovat se musí hrany **i nehrany** mezi vybranými vrcholy.
Optimalizujeme dvojici: co nejvíce rychlých serverů, pak co nejmenší zpoždění.

## Stav hledání

`image[u]` je zatím vybraný obraz vrcholu u, `used[v]` chrání proti opakovanému
použití serveru. Při výběru dalšího vrcholu zkoušíme ten s nejmenším počtem
slučitelných kandidátů. Kandidát musí mít dost sousedů i nesousedů a všechny
vztahy k už přiřazeným vrcholům musí odpovídat vzoru.

Stupeň ve velkém grafu nemusí být **roven** stupni ve vzoru: další hrany mohou
vést k serverům mimo obraz. Rovnost kontrolujeme až u konkrétních vybraných dvojic.

## Prořezávání

Horní mez počtu rychlých serverů je dosavadní počet plus menší z počtu volných
pozic a počtu volných rychlých serverů. Pro nezáporné ceny máme i dolní mez
ceny: dosavadní cena plus nejlevnější hrana velké sítě za každou dosud
nezapočtenou hranu vzoru. Větev, která nemůže zlepšit výsledek, skončí.

Vrcholům se stejnými vztahy ke všem ostatním lze prohodit obrazy bez změny
řešení. Pro takové dvojice vynutíme pořadí ID a omezíme symetrická opakování.
Hrana přidá cenu přesně v okamžiku, kdy jsou přiřazené oba její konce.

## Úpravy a meze

Jiná vlastnost preferovaných serverů mění `fast`. Chceš-li zachovat jen hrany
a připustit další hrany mezi obrazy, změň kontrolu nehran; jde pak o jiný typ
podgrafového izomorfismu. Pro výpis konkrétního obrazu ulož `image` při zlepšení
optima. Při záporných cenách se bezpečnost cenového prořezávání musí znovu
odvodit; současný kód je v tom případě vypne.

Algoritmus je přesný, ale v nejhorším případě exponenciální. Základní mez
počtu úplných přiřazení je `H!/(H-N)!`. Prořezávání pomáhá prakticky, není
důkazem nízkého času na každém povoleném vstupu. Pokud žádný obraz neexistuje,
text neurčuje výstup; program tuto situaci oznámí na stderr.
