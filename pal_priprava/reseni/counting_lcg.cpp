// M je squarefree: A=1 (mod M), gcd(C,M)=1.
// Posledni prvocinitel scitame po intervalech stejnych celociselnych podilu.
// Pocty prvocisel v intervalech poskytuje presny Lehmeruv prime-counting algoritmus.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
class PrimeCounter {
    static constexpr int LIMIT = 1000000, X = 32768, S = 100;
    vector<int> pi, primes;
    vector<uint32_t> small_phi;
    unordered_map<ll, ll> cache;
    ll phi(ll x, int s) {
        if (!s)
            return x;
        if (s < S && x < X)
            return small_phi[s * X + static_cast<int>(x)];
        if (x < LIMIT && s >= pi[x])
            return 1;
        if (x < LIMIT && 1LL * primes[s - 1] * primes[s - 1] > x)
            return pi[x] - s + 1;
        return phi(x, s - 1) - phi(x / primes[s - 1], s - 1);
    }
    static ll square_root(ll x) {
        ll r = static_cast<ll>(sqrtl(x));
        while ((r + 1) * (r + 1) <= x)
            ++r;
        while (r * r > x)
            --r;
        return r;
    }
    static ll cube_root(ll x) {
        ll r = static_cast<ll>(cbrtl(x));
        while ((r + 1) * (r + 1) * (r + 1) <= x)
            ++r;
        while (r * r * r > x)
            --r;
        return r;
    }

  public:
    PrimeCounter() : pi(LIMIT), small_phi(X * S) {
        vector<char> composite(LIMIT);
        for (int p = 2; p < LIMIT; ++p) {
            if (!composite[p]) {
                primes.push_back(p);
                if (1LL * p * p < LIMIT)
                    for (int j = p * p; j < LIMIT; j += p)
                        composite[j] = true;
            }
            pi[p] = static_cast<int>(primes.size());
        }
        for (int x = 0; x < X; ++x)
            small_phi[x] = x;
        for (int s = 1; s < S; ++s)
            for (int x = 0; x < X; ++x)
                small_phi[s * X + x] =
                    small_phi[(s - 1) * X + x] - small_phi[(s - 1) * X + x / primes[s - 1]];
    }
    const vector<int> &list() const {
        return primes;
    }
    ll count(ll x) {
        if (x < 2)
            return 0;
        if (x < LIMIT)
            return pi[x];
        auto found = cache.find(x);
        if (found != cache.end())
            return found->second;
        ll a = count(square_root(square_root(x))), b = count(square_root(x)),
           c = count(cube_root(x));
        ll result = phi(x, static_cast<int>(a)) + (b + a - 2) * (b - a + 1) / 2;
        for (ll i = a; i < b; ++i) {
            ll w = x / primes[i];
            result -= count(w);
            if (i < c) {
                ll end = count(square_root(w));
                for (ll j = i; j < end; ++j)
                    result -= count(w / primes[j]) - j;
            }
        }
        cache[x] = result;
        return result;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll amin, amax, cmin, cmax, mmin, mmax;
    int wanted;
    if (!(cin >> amin >> amax >> cmin >> cmax >> mmin >> mmax >> wanted))
        return 0;
    PrimeCounter pc;
    const auto &primes = pc.list();
    ll answer = 0;
    // Divisory predpony modulu s koeficienty Mobiusovy funkce.
    function<void(int, int, ll, const vector<pair<ll, int>> &)> generate;
    generate = [&](int first, int remaining, ll product, const vector<pair<ll, int>> &divisors) {
        if (remaining == 1) {
            ll low = max<ll>(primes[first], (mmin + product - 1) / product), high = mmax / product;
            if (low > high)
                return;
            ll base = 0;
            for (auto [d, sign] : divisors)
                base += sign * (cmax / d - (cmin - 1) / d);
            ll au = (amax - 1) / product, al = (amin >= 2 ? (amin - 2) / product : -1);
            // Soucty floor(K/q) jsou konstantni mezi dvema zmenami podilu.
            auto end_of = [&](ll value, ll q) {
                ll quotient = value / q;
                return quotient ? value / quotient : high;
            };
            for (ll q = low; q <= high;) {
                ll end = min(high, end_of(au, q));
                if (al >= 0)
                    end = min(end, end_of(al, q));
                ll ways_a = au / q - (al >= 0 ? al / q : -1);
                if (!ways_a) {
                    q = end + 1;
                    continue;
                }
                ll divisible = 0;
                for (auto [d, sign] : divisors) {
                    ll upper = cmax / d, lower = (cmin - 1) / d;
                    divisible += sign * (upper / q - lower / q);
                    end = min(end, end_of(upper, q));
                    end = min(end, end_of(lower, q));
                }
                ll amount = pc.count(end) - pc.count(q - 1);
                answer += amount * ways_a * (base - divisible);
                q = end + 1;
            }
            return;
        }
        for (int i = first; i < static_cast<int>(primes.size()); ++i) {
            // I nejmensi dalsi ruzne prvocinitele se musi vejit do Mmax.
            ll minimum = product;
            bool fits = true;
            for (int j = 0; j < remaining; ++j) {
                if (i + j >= static_cast<int>(primes.size()) || minimum > mmax / primes[i + j]) {
                    fits = false;
                    break;
                }
                minimum *= primes[i + j];
            }
            if (!fits)
                break;
            vector<pair<ll, int>> next = divisors;
            for (auto [d, sign] : divisors)
                next.push_back({d * primes[i], -sign});
            generate(i + 1, remaining - 1, product * primes[i], next);
        }
    };
    generate(0, wanted, 1, {{1, 1}});
    cout << answer << '\n';
}
