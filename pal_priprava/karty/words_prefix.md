# Nejkratší a nejdelší přijaté slovo s prefixem

[Kód](../reseni/words_prefix.cpp) · [Zadání](../zadani/words_prefix.txt) · [První test](../tests/words_prefix/sample1.in)

NFA je nedeterministický automat: po jednom znaku může mít více možných stavů.
Hledáme délky přijatých slov začínajících pevným prefixem. Jazyk je podle
zadání konečný a každý přechod spotřebuje jeden znak.

## Postup

`active` je množina možných stavů. Začne v `{0}` a pro každý znak prefixu
sjednotí všechny možné cíle odpovídajících přechodů. Po zpracování prefixu
jsou všechny aktivní stavy rovnocenné možné začátky pokračování.

Z koncových stavů projdeme obrácený graf a označíme `useful`: stavy, odkud
je možné vůbec přijmout nějaké pokračování. Potom označíme `relevant`, které
jsou zároveň dostupné z aktivní množiny. Slepé větve vynecháme.

Relevantní graf je DAG. Kdyby v něm byl cyklus, bylo by možné ho libovolněkrát
opakovat a poté slovo přijmout; jazyk by nebyl konečný. V topologickém pořadí
počítáme nejkratší a nejdelší pokračování. Do výstupu přičteme délku prefixu.

## Důležité detaily

Celý graf nemusí být DAG: může obsahovat nedosažitelný cyklus nebo slepý cyklus,
ze kterého se nelze dostat do koncového stavu. Proto filtrujeme před topologickým
řazením. Koncový stav také nemusí mít nulový výstupní stupeň: slovo může skončit
zde, ale delší přijaté slovo může pokračovat dál.

Pokud po prefixu už jsme v koncovém stavu, minimální délka pokračování může
být 0. Pokud není žádné přijaté slovo s prefixem, zadání neurčuje výstup;
program oznámí tuto situaci na stderr a skončí s kódem 1.

## Úpravy

- Jiný počáteční stav mění inicializaci `active`.
- Více počátečních stavů: označ všechny v `active` ještě před prefixem.
- Povolíš-li nekonečný jazyk, musíš pro maximum řešit produktivní cykly a
  výstup pro nekonečno. Současná chyba při cyklu je kontrola předpokladu zadání.
- Pro slova obsahující vzor kdekoliv otevři kartu Lexicographically Smallest
  Word; pouhé jednorázové přečtení prefixu tento požadavek neřeší.

## Složitost

Pro K znaků prefixu, N stavů a E přechodů je čas nejvýše `O(K*(N+E)+N+E)`.
Paměť je `O(N*A+E)`, kde A je velikost abecedy. Duplikace cest není důvodem
opakovat stav v aktivní množině; příznak uloží každý stav jen jednou.
