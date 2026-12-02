# 16 · Trie a Aho–Corasick pro slovník

**Řetězce · C++ modul**

## Kdy tuto kartu otevřít

Mnoho vzorů v jednom textu, prefixy slovníku, zákázané podřetězce. Samotná trie vyhledá slovo od daného začátku; Aho–Corasick zvládne všechny začátky v jednom průchodu.

## Postup krok za krokem

1. Vlož vzory do trie; společné prefixy sdílejí uzly. V koncovém uzlu ulož ID vzorů.
2. BFS od kořene spočítá failure link: nejdelší vlastní suffix, který je prefixem nějakého vzoru.
3. Doplní chybějící přechody pomocí failure odkazů.
4. Při čtení textu přejdi jednou hranou. Vypiš vlastní terminální ID i terminální suffixy přes output link.
5. Pro zákaz vzorů označ jako špatný každý stav s vlastním či suffixovým výstupem a nedovol do něj vstoupit.

## Malý příklad

Slovník {a,aaa}, text aaaa → a končí na 0,1,2,3 a aaa na 2,3: šest výskytů. Terminální suffixy se nesmějí zapomenout.

## Co přesně upravit pro nové zadání

`Aho a; a.add("aba",0); a.add("ba",1); a.build(); auto hits=a.matches(text);`. Výstup je (konec včetně,ID); start=konec−délka[ID]+1. Vše vlož před build. Abeceda modulu je a..z, prázdné vzory odmítá. Pro pouhé počty lze sčítat návštěvy stavů a propagovat je po failure stromu od listů.

## Čas a paměť

Pro S trie uzlů a abecedu 26: O(26S+N+Z) času, O(26S+Z) paměti při uložení Z výskytů. Při velkém Z výstupy zpracovávej průběžně nebo jen agreguj.

## Kdy se tento postup pokazí

Slovník {a,aa,aaa,…} může mít obrovský počet výskytů. Nezaměň přesné členství ve slovníku s výskytem suffixu v textu. Duplicitní vložené vzory v modulu vracejí samostatná ID.

## Podklady a návaznosti

[pal09_2025, s. 2–16](../zdroje/prednasky/pal09_2025.pdf#page=2); [ata3, úlohy 3–4](../zdroje/cviceni/ata3.pdf#page=1).

[Otevřít C++ modul](../sablony/retezce.hpp). Použití a zabalení do jediného souboru: [návod](../SABLONY.md).
