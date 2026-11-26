# Ověření programů a známé meze

Kontroly byly provedeny 26. listopadu 2026 v tomto pracovním prostředí.
Výsledky a SHA256 kontrolní součty zdrojových programů obsahuje
[strojový protokol](overeni/vysledky.json).

## Výsledky funkčních kontrol

| Kontrola | Rozsah | Výsledek |
|---|---|---|
| Překlad C++17 s optimalizací a varováními | 17 programů | úspěch |
| Příklady vytažené z pal.txt | 47 testů pro všech 17 úloh | shoda všech výstupů |
| Náhodné malé vstupy první skupiny | 8 programů × 150 = 1200 testů | shoda s nezávislými referencemi |
| Náhodné malé vstupy druhé skupiny | 9 programů × 80 = 720 testů | shoda s nezávislými referencemi |
| AddressSanitizer a UndefinedBehaviorSanitizer | všech 47 příkladů | bez nalezené chyby |
| Náhodné testy se sanitizéry | 8 × 30 + 9 × 20 = 420 běhů | bez nalezené chyby a se správným výsledkem |
| Počítání prvočísel pi | 7 hodnot od 999983 do 10 miliard | shoda s nezávislou knihovnou SymPy |

Poslední kontrola používá SymPy jen při vývoji. Distribuované programy ani
běžné testovací skripty tuto knihovnu nepotřebují. Pro pi(10^10) vyšla hodnota
455052511. Kontrolu samotného složeného řešení Counting LCG zajišťují navíc
malé simulace skutečné periody generátoru, nejen kontrola jeho vzorců.

LeakSanitizer byl vypnutý, protože v tomto prostředí selhává pod ptrace.
AddressSanitizer a UndefinedBehaviorSanitizer zůstaly zapnuté. Tato kontrola
tedy není testem úniků paměti. Všechny C++ programy vlastní své struktury
pomocí standardních kontejnerů.

## Co porovnávají nezávislé reference

Grafová řešení se podle úlohy porovnávají s Floydovým algoritmem, enumerací
všech podmnožin hran, enumerací pokrývajících množin nebo průchodem stavů
`(vrchol, navštívená množina)`. NFA se porovnávají s enumerací slov či běhů;
izomorfismus s úplnými permutacemi malých grafů.

Non-overlapping matches používá jako referenci samostatný výpočet Levenshteinovy
vzdálenosti pro všechny malé intervaly a následný výběr intervalů. Chain Cutting
se porovnává s Dijkstrou přímo nad malými řetězci a povolenými operacemi;
nejde tedy jen o druhou kopii stejné intervalové rekurence.

## Vybrané velké vstupy

Časy jsou orientační měření v tomto pracovním prostředí, nikoliv na školním
počítači nebo v BRUTE. Nejde o tvrzení o nejhorším případu. Paměť je maximální
rezidentní paměť procesu podle GNU time, zaokrouhlená na MiB.

| Program | Tvar vstupu | Čas přibližně | Paměť přibližně |
|---|---|---:|---:|
| Minibus | řetěz 1 milion vrcholů | 0,11 s | 42 MiB |
| Conveyors | obrácený řetěz 1 milion vrcholů | 0,10 s | 38 MiB |
| Utility Pipes | 10 tisíc vrcholů, 1 milion hran, stejné ceny | 0,12 s | 34 MiB |
| Laser Highways | 20 tisíc vrcholů, 2 miliony hran, stejné ceny | 0,20 s | 46 MiB |
| Matching Pairs | 2000 stejných znaků | 0,02 s | 34 MiB |
| Incomplete Automaton | 300 stavů, 7000 slov délky 30000 s dlouhými běhy a | 0,16 s | 4 MiB |
| Swimming Pools | 3000 vrcholů a 999000 hran | 0,31 s | 24 MiB |
| Border Networks | dva řetězové stromy po 3 milionech vrcholů | 0,23 s | 118 MiB |
| Non-overlapping matches | text 1,1 milionu znaků, vzor 180, D=23, stejné znaky | 4,70 s | 5 MiB |
| Network Transfer | klika 9 vrcholů v klice 26 vrcholů | 0,003 s | 4 MiB |
| Counting LCG | Mmax=20 miliard, pevné A a C | 0,06 s | 21 MiB |

U posledních dvou úloh jde o strukturované vstupy výhodné pro prořezávání
nebo součtové vzorce. Jejich nízký čas se nesmí zobecnit na všechny vstupy.
Stejně tak slova Incomplete Automaton s téměř samými a představují zvlášť
dobře komprimovatelný případ. Přesná data měření včetně dalších dvou
automatových testů jsou ve strojovém protokolu.

## Co zůstává neověřené

- Nebyly staženy celé veřejné datové sady ze školního webu a neproběhlo
  odevzdání do BRUTE. 47 příkladů není totéž jako veřejná datová sada.
- Časové a paměťové limity hodnoticího systému a školní software nejsou známé.
- Izomorfismus a výběr kompatibilních množin mají exponenciální nejhorší
  případ. Lehmer závisí na počtu hladkých kandidátů. U těchto úloh nelze
  z malých testů zaručit výkon na všech maximálních vstupech.
- **Optimal Chain Cutting má pouze přesnou malou referenci.** Program
  neřeší plné limity a velké vstupy výslovně odmítá. Karta popisuje rozsah
  a otázku sémantiky operací potřebnou pro další optimalizaci.

## Opakování kontrol

```bash
python3 tools/test.py
python3 tools/random_tests.py
python3 tools/random_more.py
python3 tools/test.py --sanitize
python3 tools/random_tests.py --sanitize --count 30
python3 tools/random_more.py --sanitize --count 20
```

Velké testy jsou samostatně: `python3 tools/stress.py` a
`python3 tools/stress_more.py`. Vytvářejí dočasné soubory, jeden z nich má
přibližně 210 MB; po dokončení se smažou. Náhodné generátory ukládají první
neshodu do `build/failure.in` a očekávanou odpověď do `build/failure.out`.
