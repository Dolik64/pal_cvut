#include <bits/stdc++.h>
using namespace std;
// Sloučí sousední hromádky do jedné; cena kroku = velikost sloučené hromady.
// Nezáporné velikosti, jejich součty a výsledná cena musí vejít pod LLONG_MAX/4.
long long nejlevnejsiSlouceni(const vector<long long>& velikost) {
    int n = velikost.size();
    if (n == 0) return 0;
    vector<long long> prefix(n + 1);
    for (int i = 0; i < n; ++i) prefix[i+1] = prefix[i] + velikost[i];
    // dp[l][r] = nejnižší cena sloučení intervalu od l do r včetně.
    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    for (int delka = 2; delka <= n; ++delka) {
        for (int l = 0; l + delka <= n; ++l) {
            int r = l + delka - 1;
            dp[l][r] = LLONG_MAX / 4;
            for (int k = l; k < r; ++k) {
                long long cena = dp[l][k] + dp[k+1][r] + prefix[r+1] - prefix[l];
                dp[l][r] = min(dp[l][r], cena);
            }
        }
    }
    return dp[0][n-1];
}
int main() {
    // ZMĚŇ: nahraď načtenými velikostmi; nesmíš přeházet jejich pořadí.
    cout << nejlevnejsiSlouceni({1, 2, 3}) << '\n'; // 9: (1+2) + (3+3)
}
