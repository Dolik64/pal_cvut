// NFA: simulace prefixu mnozinou stavu, odriznuti slepych vetvi, min/max cesta na DAG.
#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, alphabet;
    if (!(cin >> n >> alphabet))
        return 0;
    vector<vector<vector<int>>> go(n, vector<vector<int>>(alphabet));
    vector<vector<int>> graph(n), reverse_graph(n);
    vector<char> final_state(n);
    string line;
    getline(cin, line);
    for (int row = 0; row < n; ++row) {
        getline(cin, line);
        istringstream in(line);
        int u;
        string flag, token;
        in >> u >> flag;
        final_state[u] = flag == "F";
        int c = -1;
        while (in >> token) {
            if (token.size() == 1 && token[0] >= 'a' && token[0] <= 'z')
                c = token[0] - 'a';
            else {
                int v = stoi(token);
                go[u][c].push_back(v);
                graph[u].push_back(v);
                reverse_graph[v].push_back(u);
            }
        }
    }
    string prefix;
    cin >> prefix;
    vector<char> active(n);
    active[0] = true;
    for (char letter : prefix) {
        vector<char> next(n);
        for (int u = 0; u < n; ++u)
            if (active[u])
                for (int v : go[u][letter - 'a'])
                    next[v] = true;
        active = move(next);
    }
    vector<char> useful(n);
    queue<int> q;
    for (int u = 0; u < n; ++u)
        if (final_state[u]) {
            useful[u] = true;
            q.push(u);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : reverse_graph[u])
            if (!useful[v]) {
                useful[v] = true;
                q.push(v);
            }
    }
    // Jen stavy dosazitelne po prefixu, ze kterych lze dojit do koncoveho stavu.
    vector<char> relevant(n);
    for (int u = 0; u < n; ++u)
        if (active[u] && useful[u]) {
            relevant[u] = true;
            q.push(u);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u])
            if (useful[v] && !relevant[v]) {
                relevant[v] = true;
                q.push(v);
            }
    }
    int total = count(relevant.begin(), relevant.end(), true);
    if (!total) {
        cerr << "Zadani neurcuje vystup, pokud zadne slovo s prefixem neexistuje.\n";
        return 1;
    }
    vector<int> indegree(n);
    for (int u = 0; u < n; ++u)
        if (relevant[u])
            for (int v : graph[u])
                if (relevant[v])
                    ++indegree[v];
    const int INF = numeric_limits<int>::max() / 4;
    vector<int> shortest(n, INF), longest(n, -1);
    for (int u = 0; u < n; ++u)
        if (relevant[u]) {
            if (active[u])
                shortest[u] = longest[u] = 0;
            if (!indegree[u])
                q.push(u);
        }
    int processed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ++processed;
        for (int v : graph[u])
            if (relevant[v]) {
                if (shortest[u] != INF)
                    shortest[v] = min(shortest[v], shortest[u] + 1);
                if (longest[u] != -1)
                    longest[v] = max(longest[v], longest[u] + 1);
                if (--indegree[v] == 0)
                    q.push(v);
            }
    }
    if (processed != total) {
        cerr << "Produktivni cyklus porusuje konecnost jazyka.\n";
        return 1;
    }
    int minimum = INF, maximum = -1;
    for (int u = 0; u < n; ++u)
        if (final_state[u] && relevant[u]) {
            minimum = min(minimum, shortest[u]);
            maximum = max(maximum, longest[u]);
        }
    cout << prefix.size() + minimum << ' ' << prefix.size() + maximum << '\n';
}
