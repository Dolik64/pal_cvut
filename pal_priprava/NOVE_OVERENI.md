# Ověření nových materiálů · 2. prosince 2026

Nové algoritmické moduly prošly **333 849 jednotlivými kontrolami** v běžném optimalizovaném překladu i se sanitizery AddressSanitizer a UndefinedBehaviorSanitizer. Jde o počty kontrolních tvrzení, nikoli stejný počet různých zadání. Náhodné testy používají pevný seed 20261202.

## Rozsah

| Oblast | Nezávislé srovnání / kontrola |
|---|---|
| 300 malých orientovaných grafů | Dijkstra a SCC proti Floydovi, dosažitelnost BFS, více zdrojů, topologické pořadí; 0–1 BFS proti Dijkstrovi |
| 180 minimálních lesů | Úplná enumerace podmnožin hran, včetně záporných vah a nesouvislosti |
| 300 Eulerových instancí | Podmínky existence a kontrola spotřeby každé hrany v multigrafu |
| 100 dvojic stromů | Všechny permutace vrcholů jako oracle |
| 500 sad řetězců | Naivní výskyty, plná editovací matice, všechny substringy, slovníkové výskyty |
| 100 sad automatů | Produkt proti odděleným DFA, NFA proti grafu pozice × stav, nejkratší slova enumerací |
| Rank/unrank | Všechny permutace do N=8 a podmnožiny do N=12 ve skutečném lexikografickém pořadí |
| Gray | 65 536 ranků, inverze a změna právě jednoho bitu |
| Čísla | Rozklady do 10 000, síto, 500 náhodných LCG/mocnin/cyklů, řády pro prvočísla do 100 |
| Hraniční vstupy | 100 000 vrcholů v řetězu, ceny nad 32bitovým rozsahem, 64bitový mezisoučin, ranky N=20/60 |

Překlad používá `-Wall -Wextra -Werror`. Záznamy obsahují překladač, přepínače, výsledek, čas a SHA-256 jednotlivých modulů:

- [Optimalizovaný běh](overeni/sablony.json).
- [ASan + UBSan](overeni/sablony_sanitize.json). Detekce úniků paměti byla vypnutá; leak test se tímto během nepotvrzuje.

Návody bez hotových modulů nejsou těmito C++ testy ověřeny jako implementace. Nejde o potvrzení neveřejných testů BRUTE ani o měření výkonu na školním počítači.

Reprodukce: [kontrola programu](KONTROLA.md). Starší řešení a jejich oddělené výsledky: [původní ověření](OVERENI.md).

## Offline příručka a přenos · 3. prosince 2026

V místním prohlížeči s vypnutou sítí prošlo zobrazení 34 karet, hledání, filtry, všech sedm větví rozcestníku, přímé odkazy do kapitol, kopírování kódu a rozbalování tréninkových odpovědí. Kontrolována byla desktopová i mobilní šířka, světlé/tmavé zobrazení a čitelnost kapitol bez JavaScriptu. Konzole nehlásila chyby stránky.

Samostatná kontrola porovnala všech 43 originálů a jejich zabalené kopie s kontrolními součty. Odkazy v Markdownu a HTML mají existující cíle. Staré C++ programy v `reseni/` se při rozšíření příručky nezměnily. ZIP obsahuje i původní DOC/DOCX a odvozená PDF pro čtení v prohlížeči.

Pro opakování kontroly rozhraní je v `tools/test_html.cjs` volitelný vývojový test s Playwrightem. Tyto vývojové závislosti nejsou nutné pro použití příručky u zkoušky.
