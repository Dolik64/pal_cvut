# Minibus a maximum na kondenzovaném grafu

[Kód](../reseni/minibus.cpp) · [Zadání](../zadani/minibus.txt) · [První test](../tests/minibus/sample1.in)

Hledáme procházku orientovaným grafem, která navštíví co nejvíce různých
bezpečných vrcholů. Vrcholy i hrany se mohou opakovat, ale každý bezpečný
vrchol přispěje do výsledku pouze jednou.

## Převod zadání

Silně souvislá komponenta neboli SCC je skupina vrcholů, mezi každými dvěma
z nich lze dojít v obou směrech podle šipek. Hrana je nebezpečná právě tehdy,
když vede mezi různými SCC. Oba její konce jsou nebezpečné zastávky.

Po nahrazení každé SCC jediným vrcholem vznikne kondenzace: orientovaný graf
bez cyklů, zkráceně DAG. Váha komponenty je počet jejích bezpečných zastávek.

## Postup v programu

1. `components` spočítá SCC iterativním Kosarajuovým algoritmem.
2. Cyklus přes původní hrany nastaví `safe[u] = safe[v] = false`, jestliže
   `component[u] != component[v]`.
3. `weight` sečte bezpečné zastávky v komponentách.
4. Hrany přepíšeme na hrany komponent; vnitřní hrany odstraníme.
5. Kahnův algoritmus zpracuje DAG v topologickém pořadí. Přechod je
   `best[v] = max(best[v], best[u] + weight[v])`.

Začít lze kdekoliv, proto `best` na začátku kopíruje `weight`. Odpověď je
maximum přes všechny koncové komponenty. Vícenásobné hrany nevadí: při počítání
vstupních stupňů i jejich snižování se každá započítá stejně.

## Proč to funguje

Uvnitř SCC lze z libovolného vstupu navštívit všechny bezpečné vrcholy a
potom dojít k požadovanému výstupu; opakování vrcholů je dovolené. Mezi
komponentami se procházka nikdy nemůže vrátit, jinak by šlo o jednu SCC.
Hledání se tedy přesně mění na maximální součet vah podél cesty v DAG.

## Co lze změnit

- **Jiná hodnota vrcholu:** místo `safe[u]` sčítej do `weight` jeho hodnotu,
  pokud ji během pobytu v SCC opravdu lze celou získat. Pro obecné velké
  součty změň `weight`, `best` a `answer` na `long long`.
- **Pevný start:** ostatní `best` nastav na nedosažitelnou hodnotu; pouze
  startovní komponentu nastav na její váhu. Z nedosažitelných stavů nepropaguj.
- **Pevný cíl:** vypiš `best[component[cil]]`, včetně řešení nedosažitelnosti
  podle nového zadání.

Zákaz opakování vrcholů tuto redukci obecně ruší. Také bezpečnost pouze podle
odchozích hran vyžaduje jinou klasifikaci než tento program.

## Složitost a kontrola

Čas `O(N+M)`, paměť `O(N+M)`. CSR znamená, že sousedé jsou uloženi v jednom
poli `to`; sousedé u mají indexy od `offset[u]` do `offset[u+1]-1`.
Rekurze se nepoužívá. Samostatný cyklus má všechny vrcholy bezpečné; v čistém
jednosměrném řetězu s alespoň dvěma vrcholy jsou všechny nebezpečné.
