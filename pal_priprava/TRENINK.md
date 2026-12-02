# Trénink rozpoznávání nové úlohy

U každé situace si nejdřív napiš **stav, algoritmus a jednu podmínku, bez které nefunguje**. Teprve potom rozbal řešení. Cílem je vybrat stavební kameny bez opisování hotového zadání.

## 1 · Záchranné stanice

Na mapě neorientovaných silnic je několik stanic. Všechny silnice mají stejnou dobu průjezdu. Pro každou obec chceš dobu příjezdu nejbližšího záchranáře.

<details><summary>Ukázat diagnózu</summary><p>Vícezdrojové BFS. Stav = obec, všechny stanice vlož s nulou před průchodem. Nespouštěj samostatné BFS z každé stanice. Při různých nezáporných dobách změň frontu na Dijkstru. Pokud se požaduje i ID stanice a pravidlo pro shody, přidej jej do porovnávání; samotná vzdálenost nestačí.</p></details>

## 2 · Stavba kabelů

Potřebuješ nejlevněji propojit všechny budovy obousměrnými kabely. Několik kabelů musí být použito a netvoří cyklus.

<details><summary>Ukázat diagnózu</summary><p>Kruskal s počátečním sloučením povinných hran. Jejich cenu přičti právě jednou, pak běžné hrany seřaď a přidávej jen mezi různými komponentami. Zkontroluj souvislost. Není to nejkratší cesta z jedné budovy.</p></details>

## 3 · Napájecí síť po směrech

V orientované síti chceš najít skupiny, kde si každý prvek může poslat zprávu s každým. Potom najdi minimum přechodů mezi skupinou obsahující x a skupinou obsahující y.

<details><summary>Ukázat diagnózu</summary><p>SCC → kondenzace → BFS. Hrany kondenzace představují jeden přechod mezi skupinami. Pokud se požaduje počet navštívených komponent včetně startu, přičti k počtu hran 1. Pro x a y ve stejné SCC je počet přechodů 0, počet navštívených komponent 1.</p></details>

## 4 · Součet vlastností slova

Najdi nejkratší binární slovo, které má lichý počet jedniček a jeho hodnota jako binárního čísla dává po dělení 3 zbytek 2. Vedoucí nuly jsou povoleny.

<details><summary>Ukázat diagnózu</summary><p>DFA parity × DFA zbytku. Stav (parita,r), přechod po bitu b: (parita XOR b,(2r+b) mod 3). Start (0,0), cíl (1,2). BFS v šesti stavech, znaky 0 a 1 v tomto pořadí pro lexikografickou shodu. Pravidlo o vedoucích nulách je součást modelu; při zákazu je nutné upravit startovní přechody.</p></details>

## 5 · Podobné kódy

Pro všechny pozice dlouhého textu hledej řetězce vzdálené od vzoru nejvýše dvěma změnami znaků. Délka se nesmí změnit.

<details><summary>Ukázat diagnózu</summary><p>Hamming a okna pevné délky, nikoli obecná Levenshteinova vzdálenost. Začni naivními okny O(NM) a zhodnoť limit; pro krátký vzor lze bitový Hamming. Jakmile jsou povolené Insert/Delete, okna různých délek a DP potřebují jiný model.</p></details>

## 6 · Miliontá možnost

Vypiš miliontou lexikografickou permutaci hodnot 1..10, pořadí začíná od jedné.

<details><summary>Ukázat diagnózu</summary><p>Unrank permutace s rankem 999999, n=10. Modul vrací hodnoty 0..9, před výpisem přičti 1. Faktoriál 10! převyšuje rank, takže objekt existuje. Není třeba generovat 999999 předchůdců.</p></details>

## 7 · Dva stejné tvary

Dva neorientované neobarvené stromy mají stejný seřazený seznam stupňů. Máš rozhodnout, zda jsou izomorfní.

<details><summary>Ukázat diagnózu</summary><p>Stupně jsou pouze nutná podmínka. Centra → zakořenění → kanonické typy přes sdílený slovník. U dvou center zvaž obě možnosti druhého stromu. Pokud se změní zadání na obecné grafy, stromový certifikát nelze použít.</p></details>

## 8 · Nekonečný automat?

V automatu existuje dosažitelný cyklus, ale po vstupu do něj už nelze dosáhnout žádného přijímajícího stavu. Je jazyk nutně nekonečný?

<details><summary>Ukázat diagnózu</summary><p>Ne. Pro nekonečnost je potřeba cyklus ležící na nějaké cestě start→F a spotřebovávající znaky. Omez graf na dosažitelné a zároveň užitečné stavy. Cyklus ve slepé části nemá na přijímaná slova vliv.</p></details>

## 9 · Který strom mám napsat?

Zadání říká: průběžně vkládej čísla a odpovídej, zda dané číslo leží v množině. Není předepsán tvar ani pořadí vyvažování.

<details><summary>Ukázat diagnózu</summary><p>Stačí set pro zaručený logaritmický čas, případně unordered_set s očekávaným konstantním časem a vhodnými podmínkami. Vlastní RB/AVL není nutný. Pokud nové zadání žádá výšku po konkrétních AVL rotacích, STL set výsledek nenahradí.</p></details>

## 10 · Perioda generátoru

Máš ověřit, zda LCG x←(a·x+c) mod m prochází všech m hodnot. m je příliš velké na simulaci, ale lze jej rozložit.

<details><summary>Ukázat diagnózu</summary><p>Hull–Dobellovy podmínky, ne Floyd přes celou periodu. Ověř gcd(c,m), prvočinitele m proti a−1 a zvláštní dělitelnost 4. Pro c=0 a prvočíslo m je jinou otázkou maximální nenulová Lehmerova perioda m−1, kterou určuje řád a.</p></details>

## Jak trénovat úpravy místo memorování

Vyber si jednu kartu denně. Spusť její malý příklad, změň jednu podmínku a před změnou kódu napiš, co to udělá se stavem, cílem a složitostí. Nejprve BFS → více zdrojů → stav s výjimkou; potom SCC → kondenzace → DP; pak DFA → produkt → slovo; nakonec editovací DP a stromové typy. Jakmile zvládneš tyto přechody bez nápovědy, zkoušej archivní zadání bez čtení jeho řešení.
