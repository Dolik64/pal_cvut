
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <iomanip>
#include <limits>

using namespace std;

/*
======================================================================
PAL 03 – VSTUP A VÝSTUP (I/O) | STUDIJNÍ MANUÁL
======================================================================
cin = standardní vstup (stdin), cout = standardní výstup (stdout),
cerr = chybový výstup (stderr).
BRUTE předává data přes stdin a kontroluje stdout. Nevypisujeme výzvy
k zadání hodnot ani vysvětlení výsledku, pokud je zadání nepožaduje.

Ukázky níže jsou SAMOSTATNÉ šablony. Zkopíruj potřebnou část do main().
Používáme C++17, běžný for, range-based for a while.
======================================================================
*/

// 1. ZÁKLADNÍ KOSTRA PROGRAMU A RYCHLÝ VSTUP/VÝSTUP
int main() {
    ios::sync_with_stdio(false); // vypne synchronizaci s C stdio
    cin.tie(nullptr); // cin nemusí před čtením vyprazdňovat cout

    // 1. Načtení vstupu
    // 2. Zpracování dat
    // 3. Výpočet výsledku
    // 4. Výpis výsledku

    return 0;
}

/*
Po vypnutí synchronizace raději nemíchej cin/cout se scanf/printf.

======================================================================
2. NAČÍTÁNÍ JEDNOTLIVÝCH HODNOT
======================================================================
Vstup: 5 10 20

    int a, b, c;
    cin >> a >> b >> c;

Výsledek: a=5, b=10, c=20.
Operátor >> automaticky přeskakuje mezery, tabulátory a konce řádků.
Čísla tedy mohou být i na různých řádcích.

======================================================================
3. KONTROLA ÚSPĚŠNÉHO NAČTENÍ
======================================================================
    int n, m;
    if (!(cin >> n >> m)) return 0;

Při chybě čtení nebo nedostatku dat program ukončíme.
Pořadí proměnných musí odpovídat zadání.
Snow Calamity: cin >> T >> D >> R;
Horizon City: cin >> n >> m >> a >> p;

======================================================================
4. DATOVÉ TYPY A PŘETEČENÍ
======================================================================
    int n;            // běžně 32bitové celé číslo
    long long cost;   // nejméně 64bitové celé číslo
    double prob;      // desetinné číslo
    char symbol;      // jeden znak
    string name;      // textový řetězec
    bool possible;    // true/false
    cin >> n >> cost >> prob >> symbol >> name;

Pozor na přetečení ještě před uložením výsledku:
    int a = 100000, b = 100000;
    long long result = 1LL * a * b; // násobení probíhá v long long
    // long long result = a * b;   // CHYBA: násobení typu int

======================================================================
5. NAČÍTÁNÍ POLE / VEKTORU
======================================================================
Vstup:
    5
    10 20 30 40 50

    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

Alternativa (range-based for):
    for (int& x : arr) {
        cin >> x;
    }
Reference & umožňuje zapsat přímo do prvku vektoru.
Oba cykly fungují i pro n=0. Používej jen jednu variantu.

======================================================================
6. PUSH_BACK, RESERVE A RESIZE
======================================================================
    int n;
    cin >> n;
    vector<int> arr;
    arr.reserve(n);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        arr.push_back(x);
    }

reserve(n) rezervuje kapacitu, ale nevytvoří prvky.
resize(n) nastaví velikost a vytvoří případné nové prvky.
Po reserve(100) nelze u prázdného vektoru zapisovat arr[10].
Po resize(100) lze přistupovat k indexům 0..99.

======================================================================
7. INDEXOVÁNÍ OD 1 A OD 0
======================================================================
Varianta A (Snow Calamity):
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; ++i) cin >> arr[i];
Index 0 nepoužíváme.

Varianta B (Horizon City):
    int u, v;
    cin >> u >> v;
    --u;
    --v;
Vstup 1 5 převedeme na 0 4. Používej konzistentně indexy 0..n-1.
Pokud výstup vyžaduje původní ID, přičti 1: cout << u + 1 << '\n';

======================================================================
8. NAČÍTÁNÍ DVOJIC – PAIR
======================================================================
Vstup:
    3
    1 2
    2 5
    4 7

    int n;
    cin >> n;
    vector<pair<int, int>> pairs(n);
    for (int i = 0; i < n; ++i) {
        cin >> pairs[i].first >> pairs[i].second;
    }

Alternativa C++17:
    for (auto& [u, v] : pairs) cin >> u >> v;
Structured bindings: u = first, v = second, & = reference.
Vlastní alias: using Edge = pair<int, int>;

======================================================================
9. NAČÍTÁNÍ TROJIC – STRUCT
======================================================================
Vstup:
    3
    1 2 10
    2 3 20
    1 3 50

    struct Edge { int u, v, cost; };
    int m;
    cin >> m;
    vector<Edge> edges(m);
    for (Edge& e : edges) {
        cin >> e.u >> e.v >> e.cost;
    }

Alternativa C++17:
    for (auto& [u, v, cost] : edges) cin >> u >> v >> cost;

======================================================================
10. NAČÍTÁNÍ NEORIENTOVANÉHO GRAFU
======================================================================
Vstup:
    4 4
    1 2
    1 3
    2 4
    3 4

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); // oba směry
    }

adj[1]={2,3}, adj[2]={1,4}, adj[3]={1,4}, adj[4]={2,3}.
Seznam sousedů vyžaduje O(n+m) paměti.

======================================================================
11. NAČÍTÁNÍ ORIENTOVANÉHO GRAFU
======================================================================
Vstup: 4 3  1 2  2 3  3 4

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v); // pouze u -> v
    }

adj[1]={2}, adj[2]={3}, adj[3]={4}, adj[4]={}.
Opačný směr nepřidáváme automaticky.

======================================================================
12. NAČÍTÁNÍ OHODNOCENÉHO GRAFU
======================================================================
Vstup: 4 4  1 2 5  1 3 8  2 4 3  3 4 2

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, cost;
        cin >> u >> v >> cost;
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost}); // jen u neorientovaného grafu
    }

adj[1] obsahuje dvojice (2,5), (3,8). Dvojice = (soused, cena).
Průchod sousedy:
    for (const auto& [v, cost] : adj[u]) {
        cout << v << ' ' << cost << '\n';
    }

======================================================================
13. HRANY DO CENOVÝCH PŘIHRÁDEK – SNOW CALAMITY
======================================================================
Pokud cena c leží v intervalu 1..250:
    struct Edge { int u, v; };
    vector<Edge> edges_by_cost[251];
    for (int i = 0; i < m; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        edges_by_cost[c].push_back({u, v});
    }
Cena je dána indexem přihrádky. Hranu (1,4,20) uložíme do indexu 20.

======================================================================
14. NAČÍTÁNÍ MATICE ČÍSEL
======================================================================
Vstup:
    3 4
    1 2 3 4
    5 6 7 8
    9 0 1 2

    int h, w;
    cin >> h >> w;
    vector<vector<int>> grid(h, vector<int>(w));
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) cin >> grid[r][c];
    }

grid[řádek][sloupec]: grid[0][0]=1, grid[1][0]=5, grid[2][3]=2.
Nezaměň počet řádků h a sloupců w.

======================================================================
15. NAČÍTÁNÍ MŘÍŽKY ZNAKŮ
======================================================================
Vstup:
    3 5
    ..#..
    .#...
    ...#.

    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    for (string& row : grid) cin >> row;

grid[0][2] == '#'. Pro řádky bez vnitřních mezer je string jednoduchý.
Alternativa (funguje i pro znaky oddělené mezerami):
    vector<vector<char>> grid(h, vector<char>(w));
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) cin >> grid[r][c];
    }
Operátor >> pro char automaticky přeskakuje bílé znaky.

======================================================================
16. NAČÍTÁNÍ TEXTU
======================================================================
    string s;
    cin >> s;          // jedno slovo, končí na bílém znaku
Nebo:
    string s;
    getline(cin, s);   // celý řádek včetně mezer
Pro vstup Hello World první varianta uloží Hello, druhá Hello World.

======================================================================
17. KOMBINACE CIN A GETLINE
======================================================================
Vstup:
    5
    Hello World

    int n;
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string s;
    getline(cin, s);

Bez ignore zůstane po čtení čísla ve vstupu konec řádku a getline
může načíst prázdný řetězec. ignore odstraní zbytek aktuálního řádku.
Alternativa: getline(cin >> ws, s);
Pozor: ws odstraní všechny počáteční bílé znaky, i prázdné řádky.

======================================================================
18. NAČÍTÁNÍ AŽ DO KONCE VSTUPU – EOF
======================================================================
    int x;
    while (cin >> x) {
        cout << x << '\n';
    }

Dvojice: while (cin >> u >> v) { ... }
Řádky:  while (getline(cin, line)) { ... }
Cyklus skončí při konci vstupu nebo chybě čtení.
Nepoužívej while (!cin.eof()): chyba čtení může nastat dříve.

======================================================================
19. VÍCE TESTOVACÍCH PŘÍPADŮ
======================================================================
Vstup: 3  2 5  4 7  10 20

    int t;
    cin >> t;
    for (int i = 0; i < t; ++i) {
        int a, b;
        cin >> a >> b;
        cout << a + b << '\n';
    }
Výstup: 7, 11, 30 (každé na samostatném řádku).

======================================================================
20. ČTENÍ DO UKONČOVACÍ HODNOTY
======================================================================
Vstup: 10 20 30 40 -1

    int x;
    while (cin >> x && x != -1) {
        // Zpracování x, nikoli ukončovací hodnoty -1.
    }
Použij jen tehdy, pokud zadání takovou hodnotu definuje.

======================================================================
21. ZÁKLADNÍ VÝSTUP – COUT
======================================================================
    int answer = 42;
    cout << answer << '\n';

    int a = 10, b = 20;
    cout << a << ' ' << b << '\n'; // 10 20
    cout << a << '\n' << b << '\n'; // každá hodnota na vlastním řádku

======================================================================
22. ENDL VS. '\n'
======================================================================
    cout << answer << endl;
    cout << answer << '\n';
Obě varianty vytvoří nový řádek. endl navíc vynutí flush výstupu.
Pro velké množství výpisů preferuj '\n'.

======================================================================
23. VÝPIS VEKTORU
======================================================================
    vector<int> arr = {10, 20, 30, 40};

Každá hodnota na vlastním řádku:
    for (int x : arr) cout << x << '\n';

Na jednom řádku bez nadbytečné mezery na konci:
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << arr[i];
    }
    cout << '\n';

======================================================================
24. VÝPIS MATICE
======================================================================
    vector<vector<int>> grid = {{1,2,3},{4,5,6},{7,8,9}};
    for (const auto& row : grid) {
        for (size_t c = 0; c < row.size(); ++c) {
            if (c > 0) cout << ' ';
            cout << row[c];
        }
        cout << '\n';
    }

======================================================================
25. VÝPIS DVOJIC
======================================================================
    vector<pair<int, int>> edges = {{1,2},{2,3},{3,4}};
    for (const auto& [u, v] : edges) cout << u << ' ' << v << '\n';
Při převodu indexů zpět na původní ID:
    cout << u + 1 << ' ' << v + 1 << '\n';

======================================================================
26. VÝPIS DESETINNÝCH ČÍSEL
======================================================================
    double result = 3.14159265358979;
    cout << fixed << setprecision(3) << result << '\n'; // 3.142
    cout << fixed << setprecision(6) << result << '\n'; // 3.141593
Knihovna <iomanip>. fixed + setprecision(k) = k desetinných míst.
Bez fixed určuje setprecision typicky počet platných číslic.

======================================================================
27. VÝPIS LOGICKÝCH HODNOT
======================================================================
    bool possible = true;
    cout << possible << '\n'; // 1 (výchozí formát)
    cout << boolalpha << possible << '\n'; // true
    cout << (possible ? "YES" : "NO") << '\n';
Alternativa:
    if (possible) cout << "YES\n";
    else cout << "NO\n";
Používej přesný text požadovaný zadáním.

======================================================================
28. DEBUGOVACÍ VÝPIS – CERR
======================================================================
    cerr << "Pocet vrcholu: " << n << '\n';
    cout << answer << '\n';
Pomocné informace na cerr, výsledek na cout. Před odevzdáním je vhodné
odstranit i ladicí výpisy na cerr, protože mohou zpomalovat program.

======================================================================
29. LOKÁLNÍ TESTOVÁNÍ V TERMINÁLU
======================================================================
    g++ -O2 -std=c++17 main.cpp -o main
    ./main < input.txt
    ./main < input.txt > output.txt
    ./main < input.txt > output.txt 2> debug.txt
    diff output.txt expected.txt
Pokud diff nic nevypíše a skončí s kódem 0, soubory jsou shodné.
Není nutné měnit C++ program ani používat fstream.

======================================================================
30. NEJČASTĚJŠÍ CHYBY
======================================================================
- Nesprávné pořadí načítaných hodnot, záměna n a m.
- Přístup mimo rozsah: u vektoru velikosti n je poslední index n-1.
- Zapomenutý nebo dvojitý převod indexování.
- Přidání špatného počtu směrů hrany.
- Přetečení typu int, záměna reserve a resize.
- getline bez ošetření zbytku řádku po cin >>.
- Pomocný text na cout, příliš častý endl.

======================================================================
31. PRAKTICKÉ ŠABLONY Z ÚLOH PAL
======================================================================

SNOW CALAMITY: neorientovaný ohodnocený graf
    int T, D, R;
    if (!(cin >> T >> D >> R)) return 0;
    struct Edge { int u, v, cost; };
    vector<Edge> edges(R);
    for (auto& [u, v, cost] : edges) cin >> u >> v >> cost;

HORIZON CITY: orientovaný graf, seznam startů, cílový vrchol
    int n, m, a, p;
    if (!(cin >> n >> m >> a >> p)) return 0;
    --p;
    vector<int> starts(a);
    for (int& s : starts) {
        cin >> s;
        --s;
    }
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) {
        cin >> u >> v;
        --u;
        --v;
    }

======================================================================
32. ANGLICKÉ FORMULACE V ZADÁNÍ
======================================================================
The first line contains     -> načti hodnoty v uvedeném pořadí.
The following M lines      -> for s M iteracemi.
Space-separated integers   -> cin >> a >> b.
Each line contains a pair  -> pair<int,int> nebo dvě proměnné.
Numbered from 1 to N       -> indexy 1..N nebo převod na 0..N-1.
Undirected edges           -> ulož oba směry do seznamu sousedů.
Directed edges             -> ulož pouze uvedený směr.
Weighted edges             -> načti i váhu hrany.
Until end of input         -> while (cin >> x).
Distinct integers          -> vzájemně různá celá čísla.
Listed in random order     -> vstup nemusí být seřazený.
Output consists of one integer -> cout << answer << '\n';
On separate lines          -> odděl hodnoty znakem '\n'.
With six decimal places    -> fixed << setprecision(6).
======================================================================
*/
