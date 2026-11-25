/*
================================================================
                        SNOW CALAMITY
================================================================

PREVOD ZADANI NA GRAFOVOU ULOHU
------------------------------

Mesto         = vrchol grafu
Silnice       = neorientovana hrana grafu
Cena uklidu   = ohodnoceni hrany
Okresni mesto = zdrojovy vrchol

T = pocet vrcholu (mest)
D = pocet okresnich mest (zdroju)
R = pocet hran (silnic)

Okresni mesta maji identifikatory 1 az D.

Kazde mesto patri do okresu, jehoz okresni mesto je
nejblize podle POCTU HRAN, nikoliv podle ceny hran.

Pokud jsou dve okresni mesta stejne daleko,
vyhrava okresni mesto s mensim ID.


ROZDELENI PROBLEMU
-----------------

1. Multi-source BFS
   - Rozdelime vsechna mesta do okresu.
   - Najdeme nejblizsi okresni mesto pro kazdy vrchol.

2. Kruskaluv algoritmus - prvni faze
   - Propojime vsechna mesta uvnitr jednotlivych okresu.
   - V kazdem okrese vytvorime minimalni kostru.

3. Kruskaluv algoritmus - druha faze
   - Propojime jednotlive okresy mezi sebou.
   - Kazdy okres uz predstavuje jednu komponentu.

4. Vypiseme soucet cen vsech vybranych hran.


JAK POZNAT PODOBNOU ULOHU
------------------------

Pokud zadani obsahuje:

- nejmensi pocet hran mezi vrcholy -> BFS
- nejblizsi z nekolika zdroju     -> Multi-source BFS
- propojeni vsech vrcholu        -> Kostra grafu
- minimalni cenu propojeni       -> Minimalni kostra (MST)
- spojovani komponent            -> DSU
- male celociselne ceny hran      -> Bucket Sort
- propojeni nejdrive skupin
  a potom celeho grafu            -> Vicefazovy Kruskal


DULEZITE:
---------

V teto uloze NESMIME pouzit obycejny Kruskaluv algoritmus
najednou na vsechny hrany.

Zadani vyzaduje, abychom nejdrive propojili jednotlive
okresy uvnitr a az potom okresy mezi sebou.

Tuto podminku musime respektovat, i kdyby nektere hrany
mezi okresy byly levnejsi nez hrany uvnitr okresu.

================================================================
*/


// =============================================================
// 0. KNIHOVNY
// =============================================================

#include <iostream>   // cin, cout
#include <fstream>    // Prace se soubory (zde se nepouziva)
#include <vector>     // Dynamicka pole
#include <queue>      // Fronta (zde mame vlastni implementaci)
#include <tuple>      // Trojice hodnot (zde se nepouziva)
#include <algorithm>  // Napr. sort() (zde se nepouziva)

using namespace std;


// =============================================================
// 1. STRUKTURA HRANY
// =============================================================

/*
    Hrana spojuje dva vrcholy u a v.

    Priklad:

        3 -------- 7

    u = 3
    v = 7

    Graf je neorientovany, takze hrana 3 -> 7
    zaroven predstavuje hranu 7 -> 3.

    Cena hrany neni ulozena primo ve strukture Edge,
    protoze hrany budeme ukladat do prihradek podle ceny.

    Napriklad:

        edges_by_cost[5]

    obsahuje vsechny hrany s cenou 5.

    V obecne uloze bychom mohli pouzit:

    struct Edge {
        int u, v, cost;
    };
*/

struct Edge {
    int u, v;
};


// =============================================================
// 2. DISJOINT SET UNION (DSU / UNION-FIND)
// =============================================================

/*
    DSU je datova struktura pro evidenci komponent grafu.

    Komponenta je skupina vrcholu, ktere jsou vzajemne
    propojene.

    Na zacatku je kazdy vrchol samostatnou komponentou.

    Priklad:

        {1} {2} {3} {4} {5}

    Po spojeni vrcholu 1 a 2:

        {1, 2} {3} {4} {5}

    Po spojeni vrcholu 2 a 3:

        {1, 2, 3} {4} {5}


    DSU poskytuje tri hlavni operace:

    init(n)
        - Vytvori n samostatnych komponent.

    find(x)
        - Najde reprezentanta komponenty vrcholu x.

    unite(x, y)
        - Spoji komponenty vrcholu x a y.
        - Vraci true, pokud doslo ke spojeni.
        - Vraci false, pokud uz byly ve stejne komponente.


    K CEMU JE DSU DOBRE?

    - Kruskaluv algoritmus
    - Detekce cyklu v neorientovanem grafu
    - Dynamicke spojovani komponent
    - Overeni, zda jsou dva vrcholy propojene
    - Minimalni kostry grafu
    - Propojovani mest, siti, skupin atd.


    DULEZITE:

    DSU neuchovava skutecne silnice ani cestu mezi mesty.
    Uchovava pouze informaci o tom, kdo patri do stejne
    komponenty.
*/

struct DSU {

    /*
        parent[i] = rodic vrcholu i ve vnitrni strukture DSU.

        Pokud plati:

            parent[i] == i

        je vrchol i korenem stromu DSU, tedy reprezentantem
        sve komponenty.

        Napriklad:

            parent[1] = 1
            parent[2] = 1
            parent[3] = 2

        Vnitrni struktura DSU:

                 1
                 |
                 2
                 |
                 3

        Vsechny tri vrcholy patri do stejne komponenty,
        protoze maji stejny koren - vrchol 1.

        Tyto vazby parent NEJSOU skutecne hrany grafu.
    */

    vector<int> parent;


    /*
        rnk[i] = rank (hodnost) stromu DSU.

        Rank pouzivame pri spojovani komponent, abychom
        nevytvareli zbytecne vysoke stromy.

        Rank predstavuje horni odhad vysky stromu.

        Po kompresi cesty nemusi odpovidat skutecne vysce.

        Cim nizsi strom DSU, tim rychleji nalezneme koren.
    */

    vector<int> rnk;


    // ---------------------------------------------------------
    // 2.1 Inicializace DSU
    // ---------------------------------------------------------

    void init(int n) {

        /*
            Vrcholy jsou cislovane od 1 do n.

            Proto vytvorime pole velikosti n + 1.

            Index 0 nebudeme pouzivat.

            resize() nastavi velikost vektoru.
            assign() nastavi velikost a zaroven vyplni hodnoty.
        */

        parent.resize(n + 1);

        // Vsechny komponenty maji na zacatku rank 0.
        rnk.assign(n + 1, 0);

        int i = 1;

        /*
            Kazdy vrchol je na zacatku vlastnim rodicem.

            parent[1] = 1
            parent[2] = 2
            parent[3] = 3
            ...

            Kazdy vrchol tedy tvori samostatnou komponentu.
        */

        /*
            Pozor na do-while:

            do-while se provede alespon jednou, i kdyby
            podminka na konci nebyla splnena.

            Proto pred nim kontrolujeme, zda existuje
            alespon jeden vrchol.
        */

        if (i <= n) {

            do {

                parent[i] = i;

                i++;

            } while (i <= n);
        }
    }


    // ---------------------------------------------------------
    // 2.2 FIND - hledani reprezentanta komponenty
    // ---------------------------------------------------------

    /*
        Funkce find(i) najde koren komponenty vrcholu i.

        Napriklad:

            parent[4] = 3
            parent[3] = 2
            parent[2] = 1
            parent[1] = 1

        Volani:

            find(4)

        Vrati:

            1


        Dva vrcholy jsou ve stejne komponente prave tehdy,
        kdyz maji stejneho reprezentanta:

            find(u) == find(v)
    */

    int find(int i) {

        // Pokud vrchol neni vlastnim rodicem,
        // musime postupovat smerem ke koreni.

        if (parent[i] != i) {

            do {

                /*
                    PATH HALVING
                    ------------

                    Optimalizace hledani korene.

                    Misto abychom pouze postupovali:

                        i = parent[i];

                    presmerujeme rodice na jeho rodice.

                    Pred upravou:

                        4 -> 3 -> 2 -> 1

                    Po uprave parent[4]:

                        4 ------> 2 -> 1

                    Vrchol 4 nyní preskocil vrchol 3.

                    Tim zkracujeme cestu ke koreni
                    a dalsi volani find() budou rychlejsi.

                    parent[parent[i]] znamena:
                    rodic rodice vrcholu i.
                */

                parent[i] = parent[parent[i]];

                // Posuneme se o uroven nahoru
                // v jiz upravene strukture.
                i = parent[i];

            } while (parent[i] != i);

            // Koncime, jakmile jsme nalezli koren.
        }

        // Vraci reprezentanta cele komponenty.
        return i;
    }


    // ---------------------------------------------------------
    // 2.3 UNITE - spojeni dvou komponent
    // ---------------------------------------------------------

    /*
        Funkce unite(i, j):

        1. Najde reprezentanty obou komponent.
        2. Porovna je.
        3. Pokud jsou ruzne, spoji komponenty.
        4. Pokud jsou stejne, nic neprovede.


        Navratova hodnota:

        true:
            Doslo ke spojeni dvou ruznych komponent.
            Hranu muzeme pridat do kostry.

        false:
            Vrcholy uz jsou propojene.
            Pridanim hrany bychom vytvorili cyklus.


        Toto je zakladni princip Kruskalova algoritmu.
    */

    bool unite(int i, int j) {

        // Najdeme reprezentanta komponenty vrcholu i.
        int root_i = find(i);

        // Najdeme reprezentanta komponenty vrcholu j.
        int root_j = find(j);


        // Pokud jsou koreny ruzne,
        // vrcholy patri do ruznych komponent.

        if (root_i != root_j) {

            /*
                UNION BY RANK
                -------------

                Mensi strom pripojime pod vetsi strom.

                Presneji porovnavame jejich ranky.

                Cil:
                Nevytvaret dlouhe retezce, ktere by
                zpomalovaly funkci find().
            */

            if (rnk[root_i] < rnk[root_j]) {

                // Strom i ma mensi rank.
                // Pripojime jeho koren pod koren j.

                parent[root_i] = root_j;

            } else if (rnk[root_i] > rnk[root_j]) {

                // Strom j ma mensi rank.
                // Pripojime jeho koren pod koren i.

                parent[root_j] = root_i;

            } else {

                /*
                    Oba stromy maji stejny rank.

                    Muzeme si vybrat, ktery pripojime
                    pod ktery.

                    V tomto pripade pripojime j pod i.

                    Rank vysledneho korene zvysime o 1.
                */

                parent[root_j] = root_i;

                rnk[root_i]++;
            }

            // Dve komponenty byly uspesne spojeny.
            return true;
        }

        /*
            Pokud root_i == root_j:

            Vrcholy uz jsou ve stejne komponente.

            Pridanim dalsi hrany mezi nimi bychom
            vytvorili cyklus.

            Proto tuto hranu nechceme pridat do kostry.
        */

        return false;
    }
};


// =============================================================
// 3. HLAVNI FUNKCE
// =============================================================

int main() {


    // ---------------------------------------------------------
    // 3.1 Zrychleni vstupu a vystupu
    // ---------------------------------------------------------

    /*
        U algoritmickych uloh mohou byt statisice
        az miliony vstupnich hodnot.

        Standardni cin a cout mohou byt pomale.

        Nasledujici dva radky se bezne pouzivaji
        v competitive programmingu.
    */

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    /*
        sync_with_stdio(false):
            Vypne synchronizaci C++ vstupu a vystupu
            s funkcemi jazyka C, jako scanf a printf.

        cin.tie(NULL):
            Zrusi automaticke vyprazdnovani cout
            pred kazdym ctenim pomoci cin.

        Po vypnuti synchronizace je lepsi nemichat
        cin/cout se scanf/printf.
    */


    // ---------------------------------------------------------
    // 3.2 Nacteni parametru zadani
    // ---------------------------------------------------------

    int T, D, R;

    /*
        T = towns
            Pocet mest, tedy vrcholu grafu.

        D = districts
            Pocet okresnich mest.

        R = roads
            Pocet silnic, tedy hran grafu.

        Omezeni:

            T <= 250 000
            D <= 2 000
            R <= 450 000

        Cena hrany:

            1 <= C <= 250
    */

    // Pokud se nepodari nacist vstup,
    // program korektne ukoncime.

    if (!(cin >> T >> D >> R)) return 0;


    // =========================================================
    // 4. REPREZENTACE GRAFU
    // =========================================================

    /*
        ADJACENCY LIST - SEZNAM SOUSEDU
        ------------------------------

        adj[u] obsahuje seznam vsech sousedu vrcholu u.

        Priklad grafu:

            1 ----- 2
            |       |
            3 ----- 4

        Reprezentace:

            adj[1] = {2, 3}
            adj[2] = {1, 4}
            adj[3] = {1, 4}
            adj[4] = {2, 3}

        Protoze vrcholy jsou cislovane od 1,
        vytvorime vektor velikosti T + 1.


        PROC NE MATICE SOUSEDNOSTI?

        Matice sousednosti ma pametovou slozitost O(T^2).

        Pro 250 000 vrcholu by byla neprakticky velka.

        Seznam sousedu ma slozitost O(T + R),
        coz je pro tuto ulohu mnohem vhodnejsi.

        Seznam sousedu budeme pouzivat pro BFS.
    */

    vector<vector<int>> adj(T + 1);


    // ---------------------------------------------------------
    // 4.1 Bucket Sort - prihradky podle ceny
    // ---------------------------------------------------------

    /*
        Kruskaluv algoritmus potrebuje zpracovavat
        hrany od nejlevnejsi po nejdrazsi.

        Obvykle bychom vsechny hrany seradili pomoci sort():

            sort(edges.begin(), edges.end(), ...);

        Casova slozitost:

            O(R * log(R))


        V teto uloze ale vime, ze cena je vzdy od 1 do 250.

        Misto obecneho razeni proto muzeme pouzit prihradky:

            edges_by_cost[1]   = hrany s cenou 1
            edges_by_cost[2]   = hrany s cenou 2
            ...
            edges_by_cost[250] = hrany s cenou 250

        Prihradky nasledne prochazime vzestupne.

        Napriklad:

            Hrana (1, 2), cena 5
            Hrana (2, 3), cena 2
            Hrana (1, 3), cena 5

        Ulozeni:

            edges_by_cost[2] = {(2, 3)}
            edges_by_cost[5] = {(1, 2), (1, 3)}

        Nemusime tedy explicitne radit jednotlive hrany.


        Slozitost:

            O(R + 250)

        Obecne:

            O(R + Cmax)

        Tato technika se vyplati, pokud maji hrany
        maly rozsah celociselnych hodnot.


        POZOR:

        Toto razeni nelze stejne efektivne pouzit,
        pokud by ceny hran byly napriklad az 10^9.
        V takovem pripade je lepsi klasicky sort().
    */

    vector<Edge> edges_by_cost[251];


    // =========================================================
    // 5. NACTENI HRAN
    // =========================================================

    /*
        Kazda hrana ma na vstupu tri hodnoty:

            u v c

        u = prvni vrchol
        v = druhy vrchol
        c = cena hrany

        Kazdou hranu ulozime dvema zpusoby:

        1. Do seznamu sousedu pro BFS.
        2. Do cenove prihradky pro Kruskala.

        BFS nepotrebuje znat cenu hrany.

        Kruskal naopak cenu hrany potrebuje.
    */

    if (R > 0) {

        int i = 0;

        do {

            int u, v, c;

            cin >> u >> v >> c;


            /*
                Graf je NEORIENTOVANY.

                Pokud existuje silnice mezi u a v,
                muzeme cestovat obema smery.

                Proto musime pridat obe sousednosti.

                U orientovaneho grafu bychom pripadne
                pridavali pouze adj[u].push_back(v).
            */

            adj[u].push_back(v);
            adj[v].push_back(u);


            /*
                Hranu ulozime do prihradky podle ceny.

                Na rozdil od seznamu sousedu zde hranu
                ukladame pouze jednou.

                Napriklad:

                    u = 2
                    v = 5
                    c = 10

                Vlozime {2, 5} do edges_by_cost[10].
            */

            edges_by_cost[c].push_back({u, v});

            i++;

        } while (i < R);
    }


    // =========================================================
    // 6. MULTI-SOURCE BFS
    // =========================================================

    /*
        BFS - BREADTH FIRST SEARCH
        -------------------------

        Prohledavani grafu do sirky.

        BFS prochazi graf po vrstvach:

            Vzdalenost 0
            Vzdalenost 1
            Vzdalenost 2
            Vzdalenost 3
            ...

        BFS nachazi nejkratsi cesty v neohodnocenem grafu,
        tedy podle poctu pouzitych hran.


        BFS VS. DIJKSTRA
        ---------------

        BFS:
            Minimalni pocet hran.

        Dijkstra:
            Minimalni soucet vah hran, pokud jsou
            vsechny vahy nezaporne.

        V teto uloze je sice graf ohodnoceny cenami,
        ale vzdalenost od okresniho mesta je definovana
        POCTEM SILNIC.

        Proto pouzijeme BFS, nikoliv Dijkstru.


        MULTI-SOURCE BFS
        ----------------

        Obycejne BFS zacina v jednom zdrojovem vrcholu.

        Multi-source BFS zacina ve vice vrcholech
        SOUCASNE.

        V nasem pripade jsou zdrojovymi vrcholy
        okresni mesta 1, 2, ..., D.


        Priklad:

            1 --- 3 --- 4 --- 5 --- 2

        Okresni mesta:

            1 a 2

        Vysledek:

            Mesto 1 -> okres 1
            Mesto 3 -> okres 1
            Mesto 4 -> okres 1
            Mesto 5 -> okres 2
            Mesto 2 -> okres 2

        Mesto 4 je od obou okresnich mest stejne daleko.

        Podle zadani vyhraje okres 1, protoze ma mensi ID.


        PROC NEPOUSTIME BFS PRO KAZDY OKRES ZVLAST?

        Samostatne BFS z kazdeho okresniho mesta:

            O(D * (T + R))

        Multi-source BFS:

            O(T + R)

        Kazdy vrchol navstivime pouze jednou.

        To je pri D <= 2000 obrovsky rozdil.
    */


    /*
        dist[v] = vzdalenost vrcholu v od jeho
                  nejblizsiho okresniho mesta.

        Inicializace na -1 znamena, ze vrchol jeste
        nebyl objeven.

        dist soucasne slouzi jako pole visited.

        Nemusime tedy vytvaret dalsi:

            vector<bool> visited;
    */

    vector<int> dist(T + 1, -1);


    /*
        district[v] = ID okresniho mesta,
                      do ktereho patri vrchol v.

        Napriklad:

            district[15] = 2

        znamena, ze mesto 15 patri do okresu 2.

        Hodnota 0 znamena, ze okres jeste nebyl prirazen.
    */

    vector<int> district(T + 1, 0);


    // ---------------------------------------------------------
    // 6.1 Vlastni implementace fronty
    // ---------------------------------------------------------

    /*
        BFS pouziva frontu typu FIFO.

        FIFO = First In, First Out.

        Prvni vlozeny prvek je take prvni odebrany.


        Normalne bychom mohli pouzit:

            queue<int> q;

            q.push(v);
            q.front();
            q.pop();


        Zde si ale frontu implementujeme pomoci vektoru
        a dvou indexu.

        q_head = pozice dalsiho prvku ke zpracovani
        q_tail = pozice pro vlozeni noveho prvku


        Priklad:

            q = [1, 2, 3, 7, 9, ...]
                       ^        ^
                     head      tail

        Prvky pred head uz byly zpracovany.

        Platna fronta obsahuje prvky od q_head
        do q_tail - 1.


        Fronta je prazdna, pokud:

            q_head == q_tail


        Kazdy vrchol vlozime nejvyse jednou,
        proto staci predem alokovat T + 5 prvku.

        Jde o linearni frontu, neni potreba
        implementovat kruhovy buffer.
    */

    vector<int> q(T + 5);

    int q_head = 0, q_tail = 0;


    // ---------------------------------------------------------
    // 6.2 Inicializace vsech zdrojovych vrcholu
    // ---------------------------------------------------------

    /*
        Do fronty vlozime vsechna okresni mesta.

        DULEZITE:

        Vkladame je ve vzestupnem poradi jejich ID:

            1, 2, 3, ..., D

        Tohle poradi automaticky zajisti rozhodovani
        pri stejne vzdalenosti.

        BFS zpracovava vrcholy po vrstvach.

        V kazde vrstve se nejdrive rozsiruji vrcholy
        prirazene zdroji s mensim ID.

        Vrchol, ktery je stejne daleko od vice okresnich
        mest, proto poprve objevi zdroj s mensim ID.

        Jiz objevene vrcholy neprepisujeme.


        Pokud by zadani pri shode preferovalo vetsi ID,
        mohli bychom zdroje vlozit v opacnem poradi.

        Pokud by zdrojova mesta nebyla ocislovana 1 az D,
        museli bychom nacist jejich ID a pripadne je seradit.
    */

    if (D > 0) {

        int d = 1;

        do {

            // Vzdalenost okresniho mesta od sebe je 0.
            dist[d] = 0;

            // Okresni mesto patri do vlastniho okresu.
            district[d] = d;


            /*
                Vlozeni okresniho mesta do fronty.

                q[q_tail++] = d;

                je zkraceny zapis:

                    q[q_tail] = d;
                    q_tail++;

                Postinkrement ++ nejprve pouzije
                puvodni hodnotu a nasledne ji zvysi.
            */

            q[q_tail++] = d;

            d++;

        } while (d <= D);
    }


    // ---------------------------------------------------------
    // 6.3 Hlavni cyklus BFS
    // ---------------------------------------------------------

    /*
        Opakujeme, dokud ve fronte existuje alespon
        jeden nezpracovany vrchol.

        Standardni zapis by byl:

            while (q_head < q_tail) {
                ...
            }

        Zde zachovavame puvodni implementaci do-while.
    */

    if (q_head < q_tail) {

        do {

            /*
                Vyjmeme prvni nezpracovany vrchol.

                Tento zapis:

                    int u = q[q_head++];

                je ekvivalentni:

                    int u = q[q_head];
                    q_head++;
            */

            int u = q[q_head++];


            /*
                Ziskame seznam vsech sousedu vrcholu u.

                const auto&:

                auto:
                    Kompilator sam odvodí datovy typ.

                &:
                    Pracujeme s referenci a nekopirujeme
                    cely vektor sousedu.

                const:
                    Seznam sousedu nemuzeme menit.

                Je to efektivnejsi nez:

                    vector<int> neighbors = adj[u];

                coz by vytvorilo kopii seznamu.
            */

            const auto& neighbors = adj[u];


            /*
                size_t je nezaporny celociselny typ,
                ktery se bezne pouziva pro velikosti
                kontejneru a jejich indexy.
            */

            size_t sz = neighbors.size();


            // Pokud ma aktualni vrchol nejake sousedy:

            if (sz > 0) {

                size_t j = 0;

                do {

                    // Ziskame jednoho souseda vrcholu u.
                    int v = neighbors[j];


                    /*
                        Zasadni podminka BFS:

                        Zpracovavame pouze dosud
                        nenavstivene vrcholy.

                        dist[v] == -1

                        znamena, ze jsme vrchol v
                        jeste neobjevili.

                        Kontrolu provadime pred vlozenim
                        do fronty, aby se zadny vrchol
                        nevlozil vicekrat.
                    */

                    if (dist[v] == -1) {

                        /*
                            Soused v je o jednu hranu
                            dale nez aktualni vrchol u.

                            Proto:

                                dist[v] = dist[u] + 1
                        */

                        dist[v] = dist[u] + 1;


                        /*
                            Vrchol v prevezme okres
                            aktualniho vrcholu u.

                            Okres se tedy siri grafem
                            od sveho okresniho mesta.

                            Napriklad:

                                district[u] = 2

                            potom:

                                district[v] = 2
                        */

                        district[v] = district[u];


                        /*
                            Nove objeveny vrchol vlozime
                            na konec fronty.

                            Jeho sousedy budeme zpracovavat
                            pozdeji.
                        */

                        q[q_tail++] = v;
                    }

                    // Prejdeme na dalsiho souseda.
                    j++;

                } while (j < sz);
            }

        } while (q_head < q_tail);
    }


    /*
        PO SKONCENI BFS
        ---------------

        Pro kazdy vrchol v zname:

            dist[v]
                Vzdalenost k nejblizsimu okresnimu mestu.

            district[v]
                ID okresu, do ktereho vrchol patri.


        Napriklad:

            Vrchol | Vzdalenost | Okres
            -------+------------+-------
               1   |     0      |   1
               2   |     0      |   2
               3   |     1      |   1
               4   |     1      |   2
               5   |     2      |   1

        Pole dist uz dale nepotrebujeme.

        Pro Kruskaluv algoritmus nas zajima pouze,
        jestli dva vrcholy patri do stejneho okresu.


        PROC JE KAZDY OKRES SOUVISLY?

        Kazdy vrchol dostal okres od jineho vrcholu,
        ktery je o jednu hranu blize okresnimu mestu.

        Pokud bychom sledovali tyto predchudce,
        dostaneme se az k okresnimu mestu.

        Vsechny vrcholy na teto ceste maji stejny okres.

        Proto je mozne propojit kazdy okres pouze
        pomoci hran uvnitr tohoto okresu.


        Slozitost BFS:

            Casova:   O(T + R)
            Pametova: O(T)

        Kazdy vrchol zpracujeme jednou.
        Kazdou neorientovanou hranu prohledneme dvakrat.
    */


    // =========================================================
    // 7. KRUSKALUV ALGORITMUS
    // =========================================================

    /*
        MINIMUM SPANNING TREE (MST)
        ---------------------------

        Minimalni kostra grafu.

        Kostra je podgraf, ktery:

        1. Obsahuje vsechny vrcholy.
        2. Je souvisly.
        3. Neobsahuje cykly.

        Kostra s N vrcholy ma presne N - 1 hran.

        Minimalni kostra ma navic nejmensi mozny
        soucet cen vybranych hran.


        KRUSKALUV ALGORITMUS
        --------------------

        1. Seradime hrany vzestupne podle ceny.

        2. Kazdy vrchol tvori samostatnou komponentu.

        3. Prochazime hrany od nejlevnejsi.

        4. Pokud hrana spojuje dve ruzne komponenty,
           pridame ji do kostry a komponenty spojime.

        5. Pokud hrana spojuje vrcholy ve stejne
           komponente, preskocime ji.

        6. Opakujeme, dokud nevytvorime kostru.


        Priklad:

            Hrana    Cena
            1 - 2      2
            2 - 3      3
            1 - 3      4

        Vybereme:

            1 - 2, cena 2
            2 - 3, cena 3

        Hranu 1 - 3 uz nepotrebujeme,
        protoze by vytvorila cyklus.

        Minimalni cena = 2 + 3 = 5.


        PROC JE KRUSKAL OPTIMALNI?

        Vychazi z tzv. cut property.

        Nejlevnejsi hrana spojujici dve ruzne
        komponenty je bezpecnou volbou pro konstrukci
        minimalni kostry.


        V teto uloze provedeme Kruskala ve dvou fazich.

        Faze 1:
            Pouze hrany uvnitr jednotlivych okresu.

        Faze 2:
            Pouze hrany mezi ruznymi okresy.
    */


    // ---------------------------------------------------------
    // 7.1 Inicializace DSU
    // ---------------------------------------------------------

    DSU dsu;

    // Na zacatku je kazde mesto samostatnou komponentou.
    dsu.init(T);


    // ---------------------------------------------------------
    // 7.2 Prihradky pro meziookresni hrany
    // ---------------------------------------------------------

    /*
        Hrany rozdelime do dvou kategorii:

        VNITRNI HRANA:

            district[u] == district[v]

        Oba koncove vrcholy patri do stejneho okresu.


        MEZIOKRESNI HRANA:

            district[u] != district[v]

        Koncove vrcholy patri do ruznych okresu.


        Meziokresni hrany si odlozime na druhou fazi.

        Opet je ukladame do prihradek podle ceny,
        abychom je pozdeji nemuseli radit.
    */

    vector<Edge> inter_edges[251];


    /*
        total_cost uchovava soucet cen vsech
        vybranych hran v obou fazich.

        long long pouzivame jako bezpecny typ pro
        scitani velkeho mnozstvi hodnot.

        V teto konkretni uloze by vzhledem k omezenim
        postacoval i int, ale long long je univerzalnejsi
        pro podobne ulohy s vetsimi cenami.
    */

    long long total_cost = 0;


    // =========================================================
    // 8. FAZE 1 - PROPOJENI MEST UVNITR OKRESU
    // =========================================================

    /*
        V prvni fazi smime propojovat pouze mesta,
        ktera patri do stejneho okresu.

        Kazdy okres musi vytvorit vlastni minimalni kostru.

        Pokud mame napriklad:

            Okres 1: 5 mest
            Okres 2: 4 mesta
            Okres 3: 3 mesta

        Musime vybrat:

            Okres 1: 4 hrany
            Okres 2: 3 hrany
            Okres 3: 2 hrany

        Celkem:

            4 + 3 + 2 = 9 hran

        Obecne v prvni fazi vybereme:

            T - D hran


        PROC NEMUSIME POUSTET KRUSKALA PRO KAZDY
        OKRES SAMOSTATNE?

        Protoze ignorujeme vsechny hrany mezi okresy.

        Jednotlive okresy se tak nemohou ovlivnovat.

        Jednim pruchodem hran tedy soucasne
        vytvarime minimalni kostry vsech okresu.
    */


    /*
        Zacneme od nejnizsi mozne ceny.

        Prochazime prihradky:

            1, 2, 3, ..., 250

        Tim zajistime poradi potrebne pro Kruskala.
    */

    int c = 1;

    do {

        // Ziskame vsechny hrany s aktualni cenou c.

        const auto& bucket = edges_by_cost[c];

        size_t sz = bucket.size();


        // Pokud prihradka obsahuje nejake hrany:

        if (sz > 0) {

            size_t j = 0;

            do {

                // Vybereme aktualni hranu z prihradky.
                Edge e = bucket[j];


                /*
                    Overime, zda oba koncove vrcholy
                    patri do stejneho okresu.
                */

                if (district[e.u] == district[e.v]) {


                    /*
                        VNITRNI HRANA

                        Tuto hranu muzeme pouzit
                        v prvni fazi.

                        unite() zjisti, jestli hrana
                        spojuje dve ruzne komponenty.

                        Pokud ano:

                        1. Spoji komponenty.
                        2. Vrati true.
                        3. Prictete cenu hrany.

                        Pokud ne:

                        1. Vrcholy uz jsou propojene.
                        2. Hrana by vytvorila cyklus.
                        3. Cena se nepricte.
                    */

                    if (dsu.unite(e.u, e.v)) {

                        total_cost += c;
                    }


                } else {

                    /*
                        MEZIOKRESNI HRANA

                        Tuto hranu zatim nesmime pouzit.

                        Ulozime ji do druhe sady
                        cenovych prihradek.

                        Ve druhe fazi ji pripadne
                        pouzijeme k propojeni okresu.
                    */

                    inter_edges[c].push_back(e);
                }

                // Prejdeme na dalsi hranu stejne ceny.
                j++;

            } while (j < sz);
        }

        // Prejdeme na hrany s o jedna vyssi cenou.
        c++;

    } while (c <= 250);


    /*
        STAV PO PRVNI FAZI
        ------------------

        Kazdy okres je nyni vnitrne propojeny.

        V DSU mame presne D komponent,
        jednu pro kazdy okres.


        Napriklad:

            Okres 1: {1, 4, 5, 7}
            Okres 2: {2, 6, 8}
            Okres 3: {3, 9, 10}


        Vsechny vrcholy jednoho okresu maji
        stejneho reprezentanta v DSU.

        Reprezentant DSU ale nemusi byt okresnim mestem!

        district[v]:
            Administrativni okres mesta.

        dsu.find(v):
            Aktualni reprezentant spojene komponenty.

        Tyto dve hodnoty nesmime zamenovat.


        V total_cost je zatim ulozena minimalni cena
        potrebna pro dokonceni prvni faze.
    */


    // =========================================================
    // 9. FAZE 2 - PROPOJENI OKRESU MEZI SEBOU
    // =========================================================

    /*
        V teto fazi uz jsou vsechny okresy
        vnitrne propojene.

        Kazdy okres si muzeme predstavit jako
        jeden velky vrchol.


        Pred kontrakci:

            (1)--(4)--(5)     (2)--(6)
                  |                  |
                 (7)                (8)


        Po myslene kontrakci:

              [Okres 1]    [Okres 2]


        Hrany mezi mesty ruznych okresu se stavaji
        hranami mezi temito velkymi vrcholy.

        Tomuto principu se rika KONTRAKCE GRAFU.

        Nemusime skutecne vytvaret novy graf,
        protoze propojeni uvnitr okresu uz eviduje DSU.


        DULEZITE:

        NESMIME znovu inicializovat DSU!

        Nesmime zavolat:

            dsu.init(T);

        Tim bychom zapomneli vsechna propojeni,
        ktera vznikla v prvni fazi.


        Druha faze navazuje na vysledek prvni faze.


        Pro D okresu potrebujeme minimalne:

            D - 1 hran

        Pokud mame napriklad 5 okresu,
        potrebujeme vybrat 4 meziokresni hrany.
    */


    /*
        Opet pouzijeme Kruskaluv algoritmus.

        Tentokrat prochazime pouze hrany z inter_edges.

        Hrany opet zpracovavame od nejlevnejsi.
    */

    c = 1;

    do {

        // Vsechny meziokresni hrany s cenou c.

        const auto& bucket = inter_edges[c];

        size_t sz = bucket.size();


        if (sz > 0) {

            size_t j = 0;

            do {

                Edge e = bucket[j];


                /*
                    Pokud hrana spojuje dve dosud
                    nepropojene komponenty:

                    - spojime je,
                    - prictete cenu hrany.

                    Pokud uz jsou komponenty propojene,
                    hranu preskocime.


                    Pozor:

                    To, ze dve mesta patri do ruznych
                    okresu, jeste neznamena, ze jejich
                    komponenty nejsou propojene.

                    Mohla byt spojena jinou hranou
                    ve druhe fazi.

                    Proto stale potrebujeme DSU.
                */

                if (dsu.unite(e.u, e.v)) {

                    total_cost += c;
                }

                j++;

            } while (j < sz);
        }

        c++;

    } while (c <= 250);


    /*
        STAV PO DRUHE FAZI
        ------------------

        Vsechna mesta jsou v jedne komponente.

        Z libovolneho mesta je mozne se dostat
        do libovolneho jineho mesta.


        Celkovy pocet vybranych hran:

            Prvni faze: T - D
            Druha faze: D - 1

            (T - D) + (D - 1) = T - 1

        Vysledkem je tedy kostra celeho grafu.

        Navic respektuje podminku zadani,
        ze nejdrive musi byt propojeny jednotlive okresy.


        PROC JE RESENI OPTIMALNI?
        ------------------------

        V prvni fazi musime vytvorit souvisly podgraf
        uvnitr kazdeho okresu.

        Protoze vsechny ceny jsou kladne, nema smysl
        pridavat zbytecne hrany vytvarejici cykly.

        Pro kazdy okres tedy hledame minimalni kostru.

        Po jejich vytvoreni nezalezi na tom,
        ktere konkretni vnitrni hrany byly vybrany.

        Dulezite je, ze vsechna mesta kazdeho okresu
        jsou vzajemne propojena.

        Ve druhe fazi proto muzeme hledat minimalni
        kostru nad kontrahovanym grafem okresu.

        Minimalni cena prvni faze + minimalni cena
        druhe faze dava optimalni reseni cele ulohy.
    */


    // =========================================================
    // 10. VYSTUP
    // =========================================================

    /*
        Zadani vyzaduje vypsat pouze jedno cislo:

        Minimalni celkovou cenu uklidu silnic
        v obou fazich.

        Nevypisujeme zadne pomocne informace,
        texty ani debugovaci vypisy.

        Automaticky vyhodnocovaci system ocekava
        presny format vystupu.
    */

    cout << total_cost << "\n";

    return 0;
}


/*
================================================================
11. CASOVA A PAMETOVA SLOZITOST
================================================================

Oznaceni:

    T = pocet vrcholu
    R = pocet hran
    D = pocet okresu
    Cmax = maximalni cena hrany (250)


1. Nacteni grafu

    O(T + R + Cmax)


2. Multi-source BFS

    O(T + R)

    Kazdy vrchol navstivime jednou.
    Kazdou hranu prohledneme dvakrat.


3. Inicializace DSU

    O(T)


4. Prvni faze Kruskala

    O(Cmax + R * alpha(T))


5. Druha faze Kruskala

    O(Cmax + R * alpha(T))

    V nejhorsim pripade muze byt velka cast hran
    meziokresnich.


Funkce alpha(T) je inverzni Ackermannova funkce.

Roste extremne pomalu, proto muzeme operace DSU
v praxi povazovat za temer konstantni.


CELKOVA CASOVA SLOZITOST:

    O(T + R * alpha(T) + Cmax)

Prakticky se algoritmus chova temer linearne:

    O(T + R)


CELKOVA PAMETOVA SLOZITOST:

    O(T + R + Cmax)


PROC JE RESENI EFEKTIVNI?

    - Pouzivame seznam sousedu misto matice.
    - Pouzivame jedno multi-source BFS.
    - Kazdy vrchol navstivime pouze jednou.
    - Pouzivame DSU s optimalizacemi.
    - Neradime hrany klasickym sort().
    - Vyuzivame maleho rozsahu cen.
    - Nemusime vytvaret novy kontrahovany graf.
    - Nepoustime Kruskala pro kazdy okres zvlast.


PLANARITA GRAFU:

    Zadani rika, ze se hlavni silnice mimo mesta
    nekrizi. Graf je tedy planarni.

    Nas algoritmus tuto vlastnost nepotrebuje.

    Fungoval by i pro obecny souvisly
    neorientovany graf.

================================================================
12. NEJCASTEJSI CHYBY
================================================================

1. Pouziti Dijkstry misto BFS.

   Zadani chce nejmensi pocet hran, nikoliv
   nejmensi soucet cen.


2. Spusteni samostatneho BFS pro kazdy okres.

   Zbytecne vysoka casova slozitost.


3. Vlozeni okresnich mest do fronty
   v nespravnem poradi.

   Pri stejne vzdalenosti by mohl vyhrat
   okres s vetsim ID.


4. Nepridani obou smeru hrany.

   Graf je neorientovany.


5. Vlozeni vrcholu do fronty vicekrat.

   Vrchol musime oznacit za navstiveny
   hned pri jeho vlozeni do fronty.


6. Pouziti obycejneho Kruskala nad vsemi hranami.

   Nerespektovalo by to podminku dvou fazi.


7. Resetovani DSU mezi prvni a druhou fazi.

   Zapomneli bychom propojeni uvnitr okresu.


8. Pridani ceny hrany bez kontroly unite().

   Platili bychom i za zbytecne hrany
   vytvarejici cykly.


9. Pouziti matice sousednosti.

   Pro takto velky graf by zabrala prilis mnoho pameti.


10. Zamena district[v] a dsu.find(v).

    district[v] je administrativni prirazeni.

    dsu.find(v) je reprezentant komponenty.


11. Pouziti do-while bez kontroly prazdneho vstupu.

    do-while se vzdy provede alespon jednou.

================================================================
13. UNIVERZALNI SABLONY PRO PODOBNE ULOHY
================================================================


KLASICKY BFS:

    queue<int> q;
    vector<int> dist(n + 1, -1);

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        for (int v : adj[u]) {

            if (dist[v] == -1) {

                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }


MULTI-SOURCE BFS:

    queue<int> q;
    vector<int> dist(n + 1, -1);
    vector<int> owner(n + 1, 0);

    // Zdroje seradime podle priority.

    for (int s : sources) {

        dist[s] = 0;
        owner[s] = s;
        q.push(s);
    }

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        for (int v : adj[u]) {

            if (dist[v] == -1) {

                dist[v] = dist[u] + 1;
                owner[v] = owner[u];

                q.push(v);
            }
        }
    }


KLASICKY KRUSKAL:

    // Zde musi mit Edge take polozku cost.

    sort(edges.begin(), edges.end(),
        [](const Edge& a, const Edge& b) {
            return a.cost < b.cost;
        }
    );

    DSU dsu;
    dsu.init(n);

    long long cost = 0;

    for (const Edge& e : edges) {

        if (dsu.unite(e.u, e.v)) {

            cost += e.cost;
        }
    }


KRUSKAL S BUCKET SORTEM:

    DSU dsu;
    dsu.init(n);

    long long cost = 0;

    for (int c = 1; c <= max_cost; c++) {

        for (const Edge& e : edges_by_cost[c]) {

            if (dsu.unite(e.u, e.v)) {

                cost += c;
            }
        }
    }


KONTROLA, ZDA JSOU DVA VRCHOLY PROPOJENE:

    if (dsu.find(u) == dsu.find(v)) {

        // Vrcholy jsou ve stejne komponente.
    }


DETEKCE CYKLU V NEORIENTOVANEM GRAFU:

    if (!dsu.unite(u, v)) {

        // Pridanim hrany vznikl cyklus.
    }


POCITANI KOMPONENT:

    int components = n;

    for (const Edge& e : edges) {

        if (dsu.unite(e.u, e.v)) {

            components--;
        }
    }


================================================================
*/