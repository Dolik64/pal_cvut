# Nejkratší slovo obsahující vzor

[Kód](../reseni/lexicographic_word.cpp) · [Zadání](../zadani/lexicographic_word.txt) · [První test](../tests/lexicographic_word/sample1.in)

Hledáme nejkratší slovo přijaté NFA, které obsahuje zadaný vzor jako souvislý
podřetězec. Mezi stejně krátkými slovy vybereme lexikograficky nejmenší.
To jsou dvě samostatná kritéria: nejdřív délka, potom abecední pořadí.

## Rozšířený stav

Stav je dvojice `(u, matched)`: stav původního NFA a délka nejdelšího suffixu
dosud přečteného slova, který je prefixem vzoru. Přechody druhé složky
připravuje prefixová funkce KMP. Když už vzor celý nalezneme, druhá složka
zůstane navždy rovna délce vzoru. Výskyt se dalším čtením nesmí „zapomenout“.

Dvojici uložíme jako číslo `u*(length+1)+matched`. Přijímající produktové stavy
mají původní koncový stav a nalezený celý vzor.

## Vzdálenosti a rekonstrukce

Z přijímajících stavů provedeme BFS po obrácených hranách. `dist[state]` je
nejmenší počet znaků, které ještě potřebujeme k úspěchu. Při konstrukci slova
používáme pouze přechody, které tuto vzdálenost sníží přesně o 1.

`frontier` uchovává všechny stavy dosažitelné právě vybraným prefixem na
nejkratších řešeních. Z jejich vhodných přechodů vybereme nejmenší znak,
ale zachováme **všechny** cíle přechodů s tímto znakem. Nevybíráme jeden
náhodný běh NFA: některý jiný může mít lepší pokračování.

## Úpravy

- Pro pouhé nejkratší přijaté slovo bez vzoru můžeš vynechat druhou složku.
- Pro zákaz výskytu vzoru musíš stavy s úplnou shodou naopak vyřadit;
  nestačí přepnout koncové příznaky a ponechat pohlcující přechody beze změny.
- Počítání různých slov je jiná úloha než počítání cest: NFA může jedno slovo
  přijmout několika různými běhy.
- Znaková abeceda a přechodová tabulka v tomto kódu předpokládají `a…`.
  Jinou abecedu je nutné nejprve jednoznačně převést na indexy.

## Složitost a test

Pro L znaků vzoru vzniká `(L+1)*N` stavů a `(L+1)*E` hran. BFS a rekonstrukce
jsou lineární ve velikosti produktu; rekonstrukce prochází stav jen v jeho
jediné vzdálenostní vrstvě. Jednoduchá příprava KMP přechodů zde má horní mez
`O(A*L^2)`, což pro L≤10 nevadí. Paměť `O((L+1)*(N+E)+A*L)`.

V prvním příkladu je správný explicitní výstup `acabb`. Popisek chybějícího
obrázku uvádí jiné slovo; řiď se testem a formálními podmínkami.
