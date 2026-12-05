#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct NFA {
    int start = 0;
    vector<vector<vector<int>>> go;
    vector<vector<int>> eps;
    vector<char> final;
};
vector<char> closure(const NFA &a, vector<char> active) {
    vector<int> st;
    for (int u = 0; u < (int)active.size(); ++u)
        if (active[u])
            st.push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : a.eps[u])
            if (!active[v]) {
                active[v] = 1;
                st.push_back(v);
            }
    }
    return active;
}
bool accepts(const NFA &a, const vector<int> &word) {
    vector<char> active(a.go.size());
    active.at(a.start) = 1;
    active = closure(a, active);
    for (int c : word) {
        vector<char> next(a.go.size());
        for (int u = 0; u < (int)a.go.size(); ++u)
            if (active[u])
                for (int v : a.go[u].at(c))
                    next[v] = 1;
        active = closure(a, next);
    }
    for (int u = 0; u < (int)a.go.size(); ++u)
        if (active[u] && a.final[u])
            return true;
    return false;
}

struct Fragment {
    int first, last;
};

// Syntaxe ukázky: znaky abecedy, @ pro epsilon, (...), *, +.
// Zřetězení vzniká sousedstvím, např. ab. Mezery nemají zvláštní význam.
class Thompson {
    const string pattern;
    const string alphabet;
    size_t pos = 0;
    NFA a;

    int new_state() {
        int u = a.go.size();
        a.go.emplace_back(alphabet.size());
        a.eps.emplace_back();
        a.final.push_back(0);
        return u;
    }

    bool take(char token) {
        if (pos == pattern.size() || pattern[pos] != token) return false;
        ++pos;
        return true;
    }

    Fragment atom() {
        if (take('(')) {
            Fragment x = expression();
            if (!take(')')) throw invalid_argument("chybi )");
            return x;
        }

        if (pos == pattern.size()) throw invalid_argument("chybi operand");
        char token = pattern[pos++];
        int first = new_state(), last = new_state();
        if (token == '@') a.eps[first].push_back(last);
        else {
            auto c = alphabet.find(token);
            if (c == string::npos) throw invalid_argument("neznamy znak");
            a.go[first][c].push_back(last);
        }
        return {first, last};
    }

    Fragment repetition() {
        Fragment x = atom();
        while (take('*')) {
            int first = new_state(), last = new_state();
            a.eps[first] = {x.first, last};
            a.eps[x.last] = {x.first, last};
            x = {first, last};
        }
        return x;
    }

    Fragment concatenation() {
        Fragment x = repetition();
        while (pos < pattern.size() && pattern[pos] != '+' && pattern[pos] != ')') {
            Fragment y = repetition();
            a.eps[x.last].push_back(y.first);
            x.last = y.last;
        }
        return x;
    }

    Fragment expression() {
        Fragment x = concatenation();
        while (take('+')) {
            Fragment y = concatenation();
            int first = new_state(), last = new_state();
            a.eps[first] = {x.first, y.first};
            a.eps[x.last].push_back(last);
            a.eps[y.last].push_back(last);
            x = {first, last};
        }
        return x;
    }

public:
    Thompson(const string &pattern, const string &alphabet)
        : pattern(pattern), alphabet(alphabet) {}

    NFA build() {
        Fragment x = expression();
        if (pos != pattern.size()) throw invalid_argument("prebytecny znak");
        a.start = x.first;
        a.final[x.last] = 1;
        return a;
    }
};

int main() {
    // Ukázkové načítání. První řádek je výraz, druhý je celé slovo.
    // Například (ab+c)* a pak abc. Prázdný druhý řádek je epsilon.
    string pattern, input;
    if (!getline(cin, pattern) || !getline(cin, input)) return 0;
    const string alphabet = "abc";
    try {
        NFA a = Thompson(pattern, alphabet).build();
        vector<int> word;
        for (char token : input) {
            auto c = alphabet.find(token);
            if (c == string::npos) {
                cout << "NE\n";
                return 0;
            }
            word.push_back(c);
        }
        cout << (accepts(a, word) ? "ANO" : "NE") << '\n';
    } catch (const invalid_argument &error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
