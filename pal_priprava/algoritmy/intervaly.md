# 34 · Nepřekrývající se výskyty a intervalové plánování

**Diagnostika · Postup / pseudokód**

## Kdy tuto kartu otevřít

Nejprve umíš najít výskyty, ale zadání chce jejich nepřekrývající se výběr. Hledání výskytů a výběr řeš jako dvě oddělené části.

## Postup krok za krokem

1. Každý výskyt zapiš jako polouzavřený interval [l,r), r je první pozice za koncem.
2. Pokud maximalizuješ pouze počet stejně hodnotných intervalů, řaď podle konce a ber první s l≥konec posledního vybraného.
3. Pro vážené intervaly seřaď podle r. Binárně najdi p(i), poslední dřívější interval s koncem ≤l_i.
4. DP[i]=max(DP[i−1],váha_i+DP[p(i)]), základ DP[0]=0 pro prázdný prefix.
5. Pro rekonstrukci ulož, kterou možnost jsi vzal. Případné další podmínky (přesně K kusů, náklady mezi nimi) přidej do stavu.

## Malý příklad

Intervaly [0,3),[2,4),[3,5) → greedy vezme první a třetí, dva kusy. Pokud [2,4) má váhu 100 a ostatní 1, greedy podle konců už maximalizaci váhy neřeší.

## Co přesně upravit pro nové zadání

Hamming/KMP poskytuje starty při pevné délce, Aho konce a ID. Editovací DP vracející jen nejmenší cenu na konci neposkytuje automaticky všechny potřebné intervaly. Musíš prokázat, které začátky lze zahodit, nebo je uchovat.

## Čas a paměť

Řazení + vážená DP O(Z log Z) pro Z intervalů, paměť O(Z). Počet výskytů Z může být mnohem větší než délka textu.

## Kdy se tento postup pokazí

Požadavek „nesmějí sdílet znak“ dovoluje dotyk r1=l2. Při uzavřených intervalech je podmínka jiná. Prázdné výskyty řeš podle zadání, jinak mohou zkreslit počet.

## Podklady a návaznosti

[Non-overlapping matches](../karty/nonoverlap.md); [editovací hledání v ata3](../zdroje/cviceni/ata3.pdf#page=1). Intervalové plánování je doplňkový postup navázaný na archivní úlohu, ne samostatná dodaná přednáška.
