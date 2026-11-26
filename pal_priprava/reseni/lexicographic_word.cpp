// NFA x automat hledajici podretezec: nejkratsi slovo, potom lexikograficky nejmensi.
#include <algorithm>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, alphabet;
    if (!(cin >> n >> alphabet))
        return 0;
    vector<vector<pair<int, int>>> transitions(n); // (cil, znak jako 0..alphabet-1)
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
            else
                transitions[u].push_back({stoi(token), c});
        }
    }
    string pattern;
    cin >> pattern;
    int length = static_cast<int>(pattern.size());
    vector<int> pi(length);
    for (int i = 1; i < length; ++i) {
        int j = pi[i - 1];
        while (j && pattern[i] != pattern[j])
            j = pi[j - 1];
        if (pattern[i] == pattern[j])
            ++j;
        pi[i] = j;
    }
    // Stav length je pohlcujici: vzor uz byl nekdy nalezen.
    vector<vector<int>> next_match(length + 1, vector<int>(alphabet, length));
    for (int matched = 0; matched < length; ++matched)
        for (int c = 0; c < alphabet; ++c) {
            int j = matched;
            while (j && pattern[j] != char('a' + c))
                j = pi[j - 1];
            if (pattern[j] == char('a' + c))
                ++j;
            next_match[matched][c] = j;
        }
    // Produktovy stav (u, matched) kodujeme jednim cislem.
    int width = length + 1, total = n * width;
    vector<vector<pair<int, int>>> graph(total);
    vector<vector<int>> reverse_graph(total);
    for (int u = 0; u < n; ++u)
        for (int matched = 0; matched <= length; ++matched)
            for (auto [v, c] : transitions[u]) {
                int from = u * width + matched, to = v * width + next_match[matched][c];
                graph[from].push_back({to, c});
                reverse_graph[to].push_back(from);
            }
    // BFS pozpatku da presnou vzdalenost ke kteremukoliv prijimajicimu stavu.
    vector<int> dist(total, -1);
    queue<int> q;
    for (int u = 0; u < n; ++u)
        if (final_state[u]) {
            int state = u * width + length;
            dist[state] = 0;
            q.push(state);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : reverse_graph[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
    }
    if (dist[0] == -1) {
        cerr << "Vstup porusuje zaruku existence reseni.\n";
        return 1;
    }
    // Po stejnem prefixu muze NFA byt ve VICE stavech. Nesmime vybrat jen jeden.
    vector<int> frontier{0}, stamp(total, -1);
    string answer;
    for (int remaining = dist[0]; remaining > 0; --remaining) {
        int best_char = alphabet;
        for (int u : frontier)
            for (auto [v, c] : graph[u])
                if (dist[v] == remaining - 1)
                    best_char = min(best_char, c);
        vector<int> next_frontier;
        for (int u : frontier)
            for (auto [v, c] : graph[u]) {
                if (c == best_char && dist[v] == remaining - 1 && stamp[v] != remaining) {
                    stamp[v] = remaining;
                    next_frontier.push_back(v);
                }
            }
        answer.push_back(char('a' + best_char));
        frontier = move(next_frontier);
    }
    cout << answer << '\n';
}
