# Přesné malé případy řezání řetězu

[Kód](../reseni/chain_cutting.cpp) · [Zadání](../zadani/chain_cutting.txt)

**Toto je referenční řešení pro malé vstupy, nikoliv řešení plných limitů.**
Program přijme standardní řetězec nejvýše délky 80 a navíc kontroluje odhad
práce `N^4 * součet délek Clip vzorů ≤ 200000000`. Větší vstup odmítne na
stderr s návratovým kódem 2. Je vhodný k pochopení operací a k ověřování
budoucí rychlé implementace, ne k automatickému odevzdání libovolného vstupu.

## Proč nestačí jednoduché mazání původních výskytů

Operace Replace může připravit nový výskyt Clip vzoru. Také odstranění vnitřní
části může spojit dva původně oddělené kusy do dalšího Clip vzoru. Například
uvnitř úseku `aabb` lze s Clip vzorem `ab` odstranit prostřední `ab` a potom
zbývající `ab`. Oba kroky jsou možné, pokud úsek má zachované vnější sousedy.
Pouhé mazání výskytů v původním textu toto nezachytí.

## Přesná intervalová tabulka

`erase[l][r]` je nejmenší cena odstranění celého intervalu `[l,r)`, má-li
zachované vnější sousedy. Počítáme intervaly od nejkratších.

Buď se interval skládá ze dvou samostatně odstraněných částí, nebo poslední
Clip odstraní jeden vzor. Jeho znaky odpovídají vybraným původním pozicím;
mezery mezi nimi už musely být odstraněny. První a poslední zachovaný znak
tohoto posledního Clip leží na krajích atomického intervalu. Náhrady znaků
na požadovaný vzor započítáme přímo; opakované náhrady nejsou levnější než
přímá změna, protože cena je absolutní rozdíl krát stejný faktor.

Potom vybíráme zachované znaky výsledného řetězu. Mezi nimi zaplatíme `erase`,
na nich případnou náhradu na cílový znak. Zkoušíme začátek a konec kusu;
porovnáváme cenu, pak délku kusu, pak jeho začátek. Celý standardní řetěz
nepřipouštíme jako upravovaný kus podle zákazu v textu.

## Rozpor ve vstupu

Druhý příklad uvádí LD=7 a cílové slovo délky 8. Je to i na
[původní stránce zadání](https://cmp.felk.cvut.cz/~prusapa1/PAL/2022/PAL2022-06.html).
Program používá skutečnou délku slova a o rozdílu informuje na stderr;
vrací požadovaný výsledek `2 22 42`.

## Složitost a další použití

Přímá intervalová varianta má horní mez
`O(N^4 * součet délek Clip vzorů + |cíle|*N^3)` a paměť `O(N^2)`.
Před návrhem rychlého řešení plných limitů je třeba ověřit u vyučujícího,
zda se skutečně připouští libovolné prokládání Replace a Clip a vnořené
odstraňování. Tento program tyto možnosti zahrnuje a slouží jako přesná
malá reference, se kterou lze rychlejší návrhy porovnávat.
