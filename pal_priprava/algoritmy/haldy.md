# 26 · Binární, d-ární, binomiální a Fibonacciho halda

## A — Vyber správnou variantu

Potřebuješ opakovaně vybrat prvek s nejnižší cenou; při zlepšení ceny smíš ponechat starý záznam ve frontě. Připravená je min-fronta STL s ignorováním starých nabídek, nikoli vlastní Fibonacciho či binomiální halda.

## B — Připrav data

Připrav počet prvků a jejich ID 0 až n−1. Vytvoř `nejlepsi(n,LLONG_MAX)` a `MinFronta fronta`. Dvojice má pořadí **cena, ID**.

## C — Zkopíruj celý program

<!-- CPP: postupy/haldy.cpp -->

## D — Zavolej funkci a uprav výstup

Pro zlepšení zavolej `nabidni(id,cena)`. V cyklu nejprve vezmi `top()`, potom `pop()` a zkontroluj starý záznam. Teprve za kontrolou zpracuj prvek. Main vypíše `0 2` a `1 4`. Shodné ceny řadí podle ID. Pokud chceš povolit opakovanou práci při stejné ceně, současný filtr ji záměrně zahazuje a musíš změnit význam stavu.

## Podrobnosti a reference

## Kdy tuto kartu otevřít

Opakovaně vybíráš minimum/maximum, měníš priority nebo slučuješ fronty. Pro běžnou implementačku začni priority_queue; vlastní složité haldy jen při skutečném požadavku.

## Postup krok za krokem

1. Binární halda v poli od 0: děti 2i+1,2i+2, rodič (i−1)/2. Insert připojí konec a probublá nahoru; DeleteMin nahradí kořen posledním a probublá dolů.
2. BuildHeap provede sift-down od posledního vnitřního uzlu k nule. Je lineární, i když jednotlivé sift-down mohou být logaritmické.
3. d-ární halda: děti di+1..di+d; při sift-down najdi minimum ze všech d dětí.
4. Binomiální halda: nejvýše jeden strom každého řádu. Merge spojuje dvojice stejných řádů jako přenosy při binárním sčítání; menší kořen zůstane rodičem. DeleteMin vyjme nejmenší kořen a sloučí jeho děti se zbytkem.
5. Fibonacciho halda odkládá konsolidaci do DeleteMin; DecreaseKey odřízne uzel porušující pořadí, druhá ztráta dítěte spouští kaskádový řez. Udržuje mark, parent, degree a kruhové seznamy.

## Malý příklad

Z [5,2,7] vznikne min-halda [2,5,7]. Snížíš-li někde priority v externím poli, std::priority_queue se sama nepřerovná. Proto vlož novou dvojici a starou při vyjmutí ignoruj.

## Co přesně upravit pro nové zadání

Pro min-frontu: `priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> q;`. Jestli potřebuješ skutečné DecreaseKey, u vlastní pole-haldy drž position[id] a aktualizuj jej při KAŽDÉM swap. Binomiální/Fibonacciho struktury zde mají postup, nikoli hotový vlastní C++ modul.

## Čas a paměť

Binární insert/pop O(log N), top O(1), build O(N). d-ární delete O(d log_d N). Binomiální merge/delete O(log N); Fibonacci insert/merge/decrease amortizovaně O(1), delete-min O(log N). Amortizované neznamená každá operace v nejhorším případě.

## Kdy se tento postup pokazí

Std priority_queue je defaultně MAX-halda. Fibonacciho haldu nezaměň s binomiální: po decrease se struktura stromů liší. Přínos asymptotiky může převážit složitost i cena ukazatelů.

## Podklady a návaznosti

[pal04, s. 3–40](../zdroje/prednasky/pal04.pdf#page=3); [binary_heap_py](../zdroje/prednasky/binary_heap_py.pdf#page=1); [binomial_heap_py](../zdroje/prednasky/binomial_heap_py.pdf#page=1); [haldy](../zdroje/cviceni/haldy.pdf#page=1); [animace Fibonacci](../zdroje/cviceni/fibonacci.pdf#page=1).
