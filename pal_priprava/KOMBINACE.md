# Jak spojit algoritmy do řešení nového zadání

V implementačních úlohách bývá hlavní práce ve správném předání informací mezi kroky. Tady jsou čtyři kompletní rozbory modelu; nejsou to přepisy starých zadání.

## A · Cesta s jedním porušením pravidla

**Modelové zadání:** V neorientované síti jsou běžné a zavřené hrany. Každý průchod stojí jeden krok. Smíš nejvýše jednou projít zavřenou hranou. Najdi minimum kroků ze s do t.

**Diagnóza:** Nepropojuji celou síť, hledám jednu cestu. Cena je jednotková ⇒ BFS. Možnosti pokračování závisejí na tom, zda už jsem výjimku využil ⇒ nestačí vrchol.

**Stav:** (v,used), used∈{0,1}; kód 2v+used. Start 2s. Cíle 2t a 2t+1. Běžná hrana vytváří přechody v obou vrstvách. Zavřená dovolí pouze přechod z vrstvy 0 do 1. **V obou směrech původní neorientované hrany**, ale nikoli zpátky z used=1 na used=0.

```cpp
pal::Graph state(2*n);
for (auto [u,v,closed] : edges) {
    for (int used=0; used<=1; ++used) {
        if (used+closed<=1) {
            state[2*u+used].push_back(2*v+used+closed);
            state[2*v+used].push_back(2*u+used+closed);
        }
    }
}
auto r=pal::bfs(state,{2*s});
auto answer=min(r.d[2*t],r.d[2*t+1]);
```

Úryvek předpokládá `edges` jako seznam trojic `(u,v,closed)` a definované n,s,t. Vstupní formát je nutné doplnit. Cesta 0—1 (zavřená), 1—2 (běžná) má délku 2; dvě zavřené hrany za sebou jsou nepovolené. Pokud zadání změní „nejvýše jednou“ na „právě jednou“, cílem bude jen 2t+1. Pokud přidá ceny, zachovej stav a změň BFS na Dijkstru, jsou-li nezáporné.

**Důkaz:** Každé povolené procházení odpovídá cestě stavovým grafem a naopak; počet hran je zachován. BFS proto minimalizuje požadovaný počet kroků. Čas a paměť O(N+M).

## B · Kolik různých míst mohu postupně navštívit

**Modelové zadání:** Orientovaný graf, začínáš v s. Vrcholy a hrany lze navštěvovat opakovaně, každý vrchol započti jen jednou. Maximalizuj počet různých navštívených vrcholů, konec je libovolný.

**Diagnóza:** Běžná nejdelší jednoduchá cesta by byla těžká, ale tady se návraty dovolují. Uvnitř SCC lze projít všechny vrcholy a potom dojít k libovolnému potřebnému výstupu. To opravňuje součet velikostí komponent.

1. `c=scc(g)`, `weight[c.id[v]]++` pro každý v.
2. Topologické pořadí `c.dag`.
3. `best[startComponent]=weight[startComponent]`, ostatní −INF.
4. Z dosažitelné komponenty u aktualizuj `best[v]=max(best[v],best[u]+weight[v])`.
5. Odpověď je maximum best přes všechny dosažitelné komponenty.

Příklad: {0,1} tvoří SCC, za ní lze jít buď do {2,3}, nebo do {4}. Start 0 dává maximum 4, nikoli součet všech pěti uzlů — větve DAG se nedají libovolně posbírat. Pokud se zakáže opakování vrcholů, už nelze zaručit vybrání celé SCC a redukce přestává platit.

**Důkaz:** Procházení mezi komponentami tvoří cestu DAG; zpět do opuštěné komponenty se nelze vrátit. Každou vybranou SCC lze vnitřně projít a opustit požadovanou hranou. DP porovnává právě takové cesty. S dodanou deduplikací O(N+M log M), samotné průchody a DP O(N+M).

## C · Nejkratší slovo splňující dvě podmínky

**Modelové zadání:** Nad {a,b} najdi nejkratší slovo se sudým počtem a, obsahující podřetězec bb. Mezi nejkratšími vyber lexikograficky nejmenší.

**První automat:** stavy 0=sudý,1=lichý; a přepíná, b zachovává, přijímá 0.

**Druhý automat:** 0=ještě nic,1=poslední znak je b,2=bb už nalezeno. Z 0: a→0,b→1; z 1: a→0,b→2; z 2 oba znaky do 2. Přijímá 2.

```cpp
pal::DFA parity{0, {{1,0},{0,1}}, {true,false}};
pal::DFA contains{0, {{0,1},{0,2},{2,2}}, {false,false,true}};
auto both=pal::product(parity,contains,'&');
auto answer=pal::shortest_word(both);
// Indexy 0,1 znamenaji a,b. Vysledek je {1,1}, tedy bb.
```

Pro „neobsahuje bb“ doplň/ověř úplnost druhého DFA a změň přijímající stavy, případně použij rozdíl jazyků. Pro pevnou délku L potřebuješ DP podle délky, nikoli pouze první nalezený přijímající stav. Pro počty slov lze na deterministickém produktu sčítat po znacích; neslévej hrany s různými znaky do jedné neoznačené hrany.

**Důkaz:** Produkt si přesně pamatuje oba nezávislé popisy přečteného prefixu; přijímá právě průnik. BFS generuje délky vzestupně a díky pořadí a,b řeší shody. Nejvýše 6 stavů, 12 přechodů.

## D · Slovník a maximum nepřekrývajících se výskytů

**Modelové zadání:** V textu najdi co nejvíce navzájem nepřekrývajících se výskytů slov ze slovníku. Každý výskyt má stejnou hodnotu, dotyk konců je dovolen.

1. Aho–Corasick vyrobí (konec,ID), převeď na [konec+1−délka[ID],konec+1).
2. Seřaď intervaly podle pravého konce.
3. Drž konec posledního vybraného, na začátku 0. Ber interval, pokud l≥konec, a nastav konec=r.
4. Chceš-li i konkrétní výběr, ukládej ID a interval při přijetí.

Text ababa, slovník {aba,ba}: intervaly [0,3),[2,5),[1,3),[3,5). Lze vybrat dva, například [0,3) a [3,5). Duplicitní alternativy se stejným koncem nepotřebuješ počítat jako dva současně vybrané překrývající se výskyty.

**Důkaz greedy:** První interval optimálního výběru lze nahradit nejdříve končícím intervalem, aniž se zmenší prostor pro zbytek. Opakování dává optimum. Při různých vahách intervalů tento důkaz neplatí ⇒ [vážená intervalová DP](algoritmy/intervaly.md). Při editovacích výskytech je navíc obtížné získat správné začátky; [jediný poslední řádek DP](algoritmy/editace.md) tuto informaci neobsahuje.

## Jak poznat, že kombinace není oprávněná

| Lákavý krok | Co je třeba dokázat |
|---|---|
| Sloučím SCC a sečtu váhy | Vnitřní omezení dovolují získat celou váhu a odejít potřebným výstupem |
| Sloučím stejné vzdálenosti | Shody nemění další povolené kroky ani požadované počítání |
| Vezmu jen nejlepší začátek výskytu | Všechny zahozené začátky jsou pro navazující výběr skutečně horší |
| Seřadím děti stromu | Zadání považuje pořadí dětí za nepodstatné |
| Z intervalů vyberu nejkratší | Správné greedy je podle nejdřívějšího konce, ne samotné délky |
| Provedu BFS na automatu | Hrany stojí jeden znak; epsilon přechody mají cenu nula |
