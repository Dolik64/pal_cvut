// Levenshteinuv automat spojeny s vyberem neprekryvajicich se intervalu.
// Presne reseni O(|T|*|P|*(D+1)), pamet O(|P|*(D+1)).
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string text, pattern;
    int limit;
    if (!(cin >> text >> pattern >> limit))
        return 0;
    int n = static_cast<int>(text.size()), m = static_cast<int>(pattern.size()), width = m + 1;
    const long long NEG = -(1LL << 60), BASE = n + 1;
    // Skore = pocet HOTOVYCH intervalu * BASE + pocet dosud pokrytych znaku.
    // V rozpracovanem intervalu se zapocitavaji uz spotrebovane znaky textu.
    vector<long long> previous((limit + 1) * width, NEG), current(previous.size(), NEG);
    for (int d = 0; d <= limit; ++d)
        for (int i = 0; i <= min(d, m); ++i)
            previous[d * width + i] = 0;
    long long best = 0;
    for (char letter : text) {
        current[0] = best;
        for (int i = 1; i <= m; ++i)
            current[i] = (letter == pattern[i - 1] ? previous[i - 1] + 1 : NEG);
        for (int d = 1; d <= limit; ++d) {
            int row = d * width, less = (d - 1) * width;
            current[row] = max(best, previous[less] + 1); // Vlozeni znaku pred zacatek vzoru.
            for (int i = 1; i <= m; ++i) {
                long long match = previous[(letter == pattern[i - 1] ? row : less) + i - 1] + 1;
                long long insertion = previous[less + i] + 1;
                long long deletion = current[less + i - 1];
                current[row + i] = max(match, max(insertion, deletion));
            }
        }
        // Ukonceni intervalu. D<|P| zajistuje, ze nebyl prazdny.
        for (int d = 0; d <= limit; ++d)
            if (current[d * width + m] >= 0)
                best = max(best, current[d * width + m] + BASE);
        // Novy interval muze zacit hned ZA prave zpracovanym znakem.
        // Mozne jsou i pocatecni delece znaku vzoru.
        for (int d = 0; d <= limit; ++d)
            for (int i = 0; i <= min(d, m); ++i)
                current[d * width + i] = max(current[d * width + i], best);
        previous.swap(current);
    }
    cout << best / BASE << ' ' << n - best % BASE << '\n';
}
