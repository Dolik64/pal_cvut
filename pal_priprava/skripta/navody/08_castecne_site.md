# Částečně specifikované sítě

## Co počítáš

Pro každé firemní schéma zjisti, zda po přečíslování jeho serverů můžeš použít typy kabelů z plánu. Poloha všech tunelů je zadaná plánem a je stejná u všech schémat. Tunel bez uvedeného typu může dostat jakýkoli kabel. **Bijekce** znamená, že každý server schématu dostane právě jeden cíl a každý server plánu se použije právě jednou.

## Vstup a výstup

Na prvním řádku je `N M`. Poté následuje `M` řádků `a b c` s tunely plánu. Servery jsou od 0 do `N-1`, typ 1 je ekonomický a typ 2 silný kabel. Pak přijde počet schémat `S`. Každé schéma začíná počtem `D` tunelů s pevnou volbou a pokračuje `D` trojicemi `a b c`. Vypiš přijatelné indexy schémat od 1 vzestupně na jeden řádek. Když žádné nevyhoví, vypiš prázdný řádek.

## Zkus si to ručně

Plán má cestu `0–1–2`. Tunel `0–1` je ekonomický a `1–2` silný. Firma vyžaduje silný kabel na `0–1` a druhý tunel nechává volný. Server 1 musí zůstat uprostřed. Prohoď servery 0 a 2 a požadavek vyjde. Kdyby firma vyžadovala silný kabel na obou tunelech, jedno přečíslování oba požadavky splnit nemůže.

## Kde to najdeš v programu

1. `main` vytvoří plán a kopii se stejnými tunely, u nichž je na začátku povoleno obojí. Každá firma přepíše své pevné požadavky v samostatné kopii.
2. `splnuje_plan` pro každý server připraví masku možných protějšků. Číslo uzlu je číslo bitu. Kandidáti potřebují stejný seznam stupňů sousedů a alespoň tolik kabelů každého typu, kolik firma v tomto uzlu vyžaduje.
3. `hledej_zobrazeni` vezme server s nejmenším počtem možností a zkouší jeho cíle. Pomocná kontrola `maji_ruzne_cile` ověřuje, že si zbývající servery vůbec dokážou mezi sebe rozdělit různé cíle.
4. Po výběru cíle se u všech dalších serverů ponechají jen možnosti s odpovídajícím vztahem k tomuto cíli. Zohlední se pevný kabel, tunel s volným kabelem i chybějící tunel. Při konfliktu se zkusí další cíl. Úplné přiřazení znamená úspěch.

## Jak program přizpůsobit

- Pro další typ kabelu rozšiř hodnoty typů, pole `dovoleneCile` a kontrolu počtů v `splnuje_plan`. Samostatná hodnota pro chybějící tunel má stále svůj význam.
- Pro dva vstupy s různou topologií načti oba grafy a vypočti podpisy stupňů každého zvlášť. Pro hledání podgrafu se podmínky mění podle toho, zda mají platit i chybějící hrany.
- Zachovej zkoušení dalších cílů po konfliktu. První lokálně vhodná volba může zablokovat celé zobrazení.
- Pro více než 63 serverů přepiš masky na větší bitová pole nebo použij seznamy kandidátů. Počet větví může růst rychle i s větší datovou strukturou.

## Čas, paměť a hraniční zkoušky

V nejhorším případě se prozkoumá až `O(N!)` stavů pro jedno schéma, každý s kontrolami do `O(N³)`. Paměť je `O(N²)`. Dobrá volba pořadí serverů a průběžné zmenšování množin kandidátů pomáhá na malých vstupech.

Zkus nutné přečíslování, 0 vhodných firem, izolovaný server a dva stejné kabely ve firmě proti jedinému takovému kabelu v plánu.

[Skripta, str. 43–47](../../zdroje/pal_skripta.pdf#page=43) · [Izomorfismus malých grafů](../../algoritmy/graf_iso.md) · [Bitové operace](../../algoritmy/bity.md)
