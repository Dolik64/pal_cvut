# 06 · Silné komponenty a kondenzace

**Grafy · C++ modul**

## Kdy tuto kartu otevřít

Orientovaný graf obsahuje cykly; uvnitř skupiny se lze dostat odkudkoli kamkoli. Úloha mluví o vzájemné dostupnosti, směrových oblastech nebo přechodech mezi nimi.

## Postup krok za krokem

1. Udělej DFS celého grafu a zapisuj vrcholy při dokončení.
2. Otoč všechny hrany.
3. Ve druhém grafu procházej vrcholy v opačném pořadí dokončení; každý nový průchod označí jednu SCC.
4. Hranu u→v mezi různými komponentami převeď na id[u]→id[v]. Vznikne DAG.
5. Zvlášť odvoď, jaká informace uvnitř komponenty se smí shrnout do váhy nebo přechodu; potom použij DAG DP/BFS.

## Malý příklad

0→1→0, 1→2→3→2: komponenty {0,1} a {2,3}, kondenzace má jednu hranu. Samotné ID komponenty není její velikost ani vzdálenost.

## Co přesně upravit pro nové zadání

`auto c=scc(g);` → `c.id`, `c.count`, `c.dag`. Velikosti sečti průchodem původních uzlů. Modul odstraní násobné hrany kondenzace; jestli počítáš původní přechody, sestav vlastní seznam s násobnostmi.

## Čas a paměť

Oba průchody O(N+M). Dodaná deduplikace řazením navíc O(M log M) jako bezpečná horní mez. Paměť O(N+M).

## Kdy se tento postup pokazí

Nelze automaticky prohlásit „v SCC posbírám všechno“, jestli smíš každý vrchol navštívit nejvýše jednou nebo má každý průchod cenu. Tarjan je alternativa: index/lowlink a zásobník aktivních uzlů, komponenta se uzavře při low[u]=index[u].

## Podklady a návaznosti

[2012pal03, s. 3–6, 54, 80](../zdroje/prednasky/2012pal03.pdf#page=3); [cvorigfy 4, 7, 13](../zdroje/cviceni/cvorigfy.pdf#page=1); [Minibus](../karty/minibus.md).

[Otevřít C++ modul](../sablony/grafy.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
