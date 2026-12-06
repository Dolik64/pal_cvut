#pragma once
#include <bits/stdc++.h>

namespace pal {
// Pomocná tabulka faktoriálů. pal::factorials(4) vrátí {1,1,2,6,24}.
// Hodnota f[i] říká, kolika způsoby jde seřadit i různých prvků. Mez n <= 20 chrání typ.
inline std::vector<unsigned long long> factorials(int n) {
    if (n < 0 || n > 20)
        throw std::invalid_argument("n mimo 0..20");
    std::vector<unsigned long long> f(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i;
    return f;
}

// Zjisti pořadí permutace v lexikografickém seznamu bez generování předchozích možností.
// pal::perm_rank({1,0,2}) vrátí 2. Číslujeme od nuly, klíče jsou 0..n-1 bez opakování, n <= 20.
inline unsigned long long perm_rank(const std::vector<int> &p) {
    int n = p.size();
    auto f = factorials(n);
    std::vector<char> used(n);
    unsigned long long r = 0;
    for (int i = 0; i < n; ++i) {
        int x = p[i];
        if (x < 0 || x >= n || used[x])
            throw std::invalid_argument("neni permutace");
        int less = 0;
        for (int v = 0; v < x; ++v)
            less += !used[v];
        // Každá menší dosud volná volba přeskočí celý blok se všemi pořadími zbytku.
        r += less * f[n - 1 - i];
        used[x] = 1;
    }
    return r;
}

// Najdi permutaci s daným pořadím od nuly. pal::perm_unrank(3,2) vrátí {1,0,2}.
// Pokud zadání chce druhou možnost od jedničky, předej r=1. Platí 0 <= r < n! a n <= 20.
inline std::vector<int> perm_unrank(int n, unsigned long long r) {
    auto f = factorials(n);
    if (r >= f[n])
        throw std::invalid_argument("rank");
    std::vector<int> rem(n), p;
    std::iota(rem.begin(), rem.end(), 0);
    for (int i = n; i > 0; --i) {
        // Podíl určí, kterou volnou hodnotu vzít. Zbytek je pořadí uvnitř jejího bloku.
        int k = r / f[i - 1];
        r %= f[i - 1];
        p.push_back(rem[k]);
        rem.erase(rem.begin() + k);
    }
    return p;
}

// Počet výběrů k různých prvků z n, pokud pořadí uvnitř výběru nehraje roli.
// pal::choose(5,2) vrátí 10. Pro k mimo [0,n] vrátí 0. Podporuje n od 0 do 60.
inline unsigned long long choose(int n, int k) {
    if (n < 0 || n > 60)
        throw std::invalid_argument("n mimo 0..60");
    if (k < 0 || k > n)
        return 0;
    k = std::min(k, n - k);
    unsigned long long r = 1;
    for (int i = 1; i <= k; ++i)
        r = r * (n - k + i) / i;
    return r;
}

// Pořadí vybrané k-prvkové podmnožiny mezi vzestupnými seznamy délky k.
// pal::subset_rank(4,{0,2}) vrátí 1, protože před ní je {0,1}. Prvky jsou z 0..n-1 a n <= 60.
inline unsigned long long subset_rank(int n, const std::vector<int> &s) {
    choose(n, 0);
    unsigned long long r = 0;
    int prev = -1, k = s.size();
    for (int i = 0; i < k; ++i) {
        if (s[i] <= prev || s[i] >= n)
            throw std::invalid_argument("podmnozina");
        // Pro každou přeskočenou hodnotu v lze zbytek doplnit z hodnot větších než v.
        for (int v = prev + 1; v < s[i]; ++v)
            r += choose(n - v - 1, k - i - 1);
        prev = s[i];
    }
    return r;
}

// Najdi k-prvkový výběr pořadí r v lexikografickém pořadí seznamů.
// pal::subset_unrank(4,2,1) vrátí {0,2}. Vstup n <= 60 a 0 <= r < choose(n,k).
inline std::vector<int> subset_unrank(int n, int k, unsigned long long r) {
    if (k < 0 || k > n || r >= choose(n, k))
        throw std::invalid_argument("rank/k");
    std::vector<int> s;
    int v = 0;
    for (int i = 0; i < k; ++i) {
        while (true) {
            auto block = choose(n - v - 1, k - i - 1);
            // Pokud hledané pořadí padne do tohoto bloku, vyber v a pokračuj dalším místem.
            if (r < block)
                break;
            r -= block;
            ++v;
        }
        s.push_back(v++);
    }
    return s;
}

// Použij, když chceš procházet masky a měnit právě jeden bit mezi sousedními kroky.
// Pro rank 0,1,2,3 dá pal::gray postupně 0,1,3,2.
inline std::uint64_t gray(std::uint64_t rank) { return rank ^ (rank >> 1); }

// Opačný převod. pal::gray_rank(3) vrátí 2. XOR posunů obnoví původní bity pořadí.
inline std::uint64_t gray_rank(std::uint64_t g) {
    std::uint64_t r = 0;
    for (; g; g >>= 1)
        r ^= g;
    return r;
}

} // namespace pal
