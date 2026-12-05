#!/usr/bin/env python3
"""Překlad ukázek C++17 a deterministické porovnání s referencí."""

import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
FLAGS = ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2",
         "-fsanitize=undefined", "-fno-sanitize-recover=all"]

SET_CHECK = r"""
template<class Key, class Structure>
void over_mnozinu(Structure strom) {
    std::set<Key> ref;
    std::mt19937 rnd(987123);
    const Key low = std::numeric_limits<Key>::min();
    const Key high = std::numeric_limits<Key>::max();
    assert(!strom.obsahuje(low) && !strom.obsahuje(high));
    for (Key k : {low, high, Key(0), low, high}) {
        strom.vloz(k);
        ref.insert(k);
    }
    for (int i = 0; i < 10'000; ++i) {
        Key x = (i % 5 == 0) ? static_cast<Key>(rnd())
                             : static_cast<Key>(static_cast<int>(rnd() % 1001) - 500);
        assert(strom.obsahuje(x) == (ref.count(x) != 0));
        if (rnd() % 3 != 0) {
            strom.vloz(x);
            ref.insert(x);
            assert(strom.obsahuje(x));
        }
    }
    for (Key x : ref)
        assert(strom.obsahuje(x));
}
"""

CHECKS = {
    "avl": SET_CHECK + r"""
int main() {
    over_mnozinu<int>(AVL{});
    AVL strom;
    for (int x = 0; x < 10'000; ++x)
        strom.vloz(x);
    assert(strom.vyskaStromu() <= 20);
    for (int x = 0; x < 10'000; ++x)
        assert(strom.obsahuje(x));
}
""",
    "rb_splay": SET_CHECK + r"""
int main() {
    over_mnozinu<int>(Splay{});
    Splay strom;
    assert(!strom.klicKorene());
    for (int x : {3, 10, 4, -5, 4}) {
        strom.vloz(x);
        assert(strom.klicKorene() == x);
    }
    assert(strom.obsahuje(10));
    assert(strom.klicKorene() == 10);
    assert(!strom.obsahuje(11));
    assert(strom.klicKorene() == 10);
    assert(!strom.obsahuje(-6));
    assert(strom.klicKorene() == -5);
}
""",
    "bstrom": SET_CHECK + r"""
int main() {
    for (int t : {2, 3, 16, INT_MAX})
        over_mnozinu<int>(BStrom(t));
    bool spatny_stupen = false;
    try {
        BStrom strom(1);
    } catch (const std::invalid_argument&) {
        spatny_stupen = true;
    }
    assert(spatny_stupen);
}
""",
    "skip": SET_CHECK + r"""
int main() {
    over_mnozinu<int>(SkipList{});
}
""",
    "patricia": SET_CHECK + r"""
int main() {
    over_mnozinu<uint32_t>(BitovaTrie{});
}
""",
    "kd": r"""
std::optional<std::pair<long long, int>> brute(
    const std::vector<Bod>& body, long long x, long long y) {
    std::optional<std::pair<long long, int>> nej;
    for (const Bod& b : body) {
        const long long dx = x - b.x, dy = y - b.y;
        const auto kandidat = std::make_pair(dx * dx + dy * dy, b.id);
        if (!nej || kandidat < *nej)
            nej = kandidat;
    }
    return nej;
}

int main() {
    constexpr long long limit = 1'000'000'000;
    const KDStrom prazdny({});
    assert(!prazdny.nejblizsi(0, 0));
    const KDStrom krajni({{-limit, -limit, 7}});
    assert(krajni.nejblizsi(limit, limit) == std::make_pair(8 * limit * limit, 7));
    const KDStrom shoda({{1, 0, 8}, {-1, 0, -2}, {1, 0, 4}, {0, 1, 5}});
    assert(shoda.nejblizsi(0, 0) == std::make_pair(1LL, -2));
    assert(shoda.nejblizsi(1, 0) == std::make_pair(0LL, 4));

    std::mt19937 rnd(123987);
    for (int i = 0; i < 250; ++i) {
        const int n = rnd() % 121;
        const long long rozsah = (i % 2 == 0) ? 5 : limit;
        std::uniform_int_distribution<long long> coord(-rozsah, rozsah);
        std::vector<Bod> body;
        for (int id = 0; id < n; ++id)
            body.push_back({coord(rnd), coord(rnd), id - 50});
        const KDStrom strom(body);
        for (int j = 0; j < 80; ++j) {
            const long long x = coord(rnd), y = coord(rnd);
            assert(strom.nejblizsi(x, y) == brute(body, x, y));
        }
    }
}
""",
}
DEMO_OUTPUTS = {
    "avl": "1 0 2\n",
    "rb_splay": "1 1\n",
    "bstrom": "1 0\n",
    "skip": "1 0\n",
    "patricia": "1 0\n",
    "kd": "1 1\n",
}


def main():
    with TemporaryDirectory(prefix="pal-struktury-") as directory:
        tmp = Path(directory)
        for name, check in CHECKS.items():
            source = ROOT / "postupy" / f"{name}.cpp"
            demo = tmp / f"{name}_demo"
            subprocess.run([*FLAGS, str(source), "-o", str(demo)], check=True)
            result = subprocess.run([str(demo)], check=True, capture_output=True, text=True)
            if result.stdout != DEMO_OUTPUTS[name]:
                raise RuntimeError(f"{name}: výstup ukázky {result.stdout!r}")
            harness = tmp / f"{name}_test.cpp"
            harness.write_text(
                f"#include <cassert>\n#define main demo_main\n"
                f"#include {json.dumps(str(source), ensure_ascii=False)}\n#undef main\n"
                f"{check}", encoding="utf-8"
            )
            executable = tmp / f"{name}_test"
            subprocess.run([*FLAGS, str(harness), "-o", str(executable)], check=True)
            subprocess.run([str(executable)], check=True, timeout=30)
            print(f"{name}: ukázka i referenční test OK", flush=True)


if __name__ == "__main__":
    main()
