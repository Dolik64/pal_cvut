# 18 · Bitové automaty a Shift-And

**Řetězce · Postup / pseudokód**

## Kdy tuto kartu otevřít

Množina stavů je malá a přechody mají pravidelný tvar. Jeden strojový bit může představovat aktivní pozici vzoru. Vhodné hlavně pro pevnou délku a malý chybový rozpočet.

## Postup krok za krokem

1. Přesná shoda, vzor délky 1..64: mask[c] má jedničku na každé pozici vzoru s tímto znakem.
2. Po znaku c aktualizuj `D=((D<<1)|1)&mask[c]`.
3. Pokud je nastaven bit m−1, vzor právě skončil. Bit 0 zakládá nový výskyt.
4. Pro Hamming do k udržuj D[e] pro „nejvýše e chyb“. Nové D[0] jako výše.
5. Pro e>0: `new[e]=(((old[e]<<1)|1)&mask[c]) | ((old[e−1]<<1)|1)`. Nakonec omez na m bitů. Počítej ze starých hodnot, nikoli směrem s přepisem závislostí.

## Malý příklad

Vzor aba: mask[a]=101₂, mask[b]=010₂. Po a,b,a jsou D postupně 001,010,101, tedy při posledním znaku vznikla shoda i začátek další.

## Co přesně upravit pro nové zadání

Pro delší vzor je potřeba více bloků a přenos při posunu. Pro NFA s nepravidelnými přechody bitset stále reprezentuje množinu, ale přechod už nemusí být jediný posun. Pro Levenshteina jsou potřeba i Insert/Delete a epsilon-uzávěr; Hammingův vzorec nestačí.

## Čas a paměť

Jednoslovná přesná verze O(N+|Σ|·M), Hamming O(kN) po přípravě masek. Paměť O(|Σ|+k). Není zde samostatný otestovaný bitový modul; pro první řešení použij jasnou DP z předchozí karty.

## Kdy se tento postup pokazí

`1ULL<<64` je nedefinované. Pro délku 64 je maska všech bitů `~0ULL`. Shift-And má jedničky pro aktivní stavy; Shift-Or používá opačnou konvenci a jeho vzorce nelze míchat.

## Podklady a návaznosti

[paska09, s. 23–25](../zdroje/prednasky/paska09.pdf#page=23); [ata3, úloha 5](../zdroje/cviceni/ata3.pdf#page=1).
