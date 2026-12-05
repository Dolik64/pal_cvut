#!/usr/bin/env python3
"""Ověř izomorfismus. Spusť python3 tools/test_postupy_graf_iso.py."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

POSTUPY = Path(__file__).resolve().parents[1] / "postupy"
HARNESS = r"""
bool valid_embedding(const Matrix &pattern, const Matrix &host,
                     bool induced, const std::vector<int> &image) {
    if (image.size() != pattern.size()) return false;
    std::set<int> used;
    for (int v : image)
        if (v < 0 || v >= static_cast<int>(host.size()) || !used.insert(v).second)
            return false;
    for (size_t u = 0; u < pattern.size(); ++u)
        for (size_t v = u + 1; v < pattern.size(); ++v)
            if ((induced || pattern[u][v]) && pattern[u][v] != host[image[u]][image[v]])
                return false;
    return true;
}

bool exhaustive_reference(const Matrix &pattern, const Matrix &host, bool induced) {
    if (pattern.size() > host.size()) return false;
    std::vector<int> permutation(host.size());
    std::iota(permutation.begin(), permutation.end(), 0);
    do {
        std::vector<int> prefix(permutation.begin(), permutation.begin() + pattern.size());
        if (valid_embedding(pattern, host, induced, prefix)) return true;
    } while (std::next_permutation(permutation.begin(), permutation.end()));
    return false;
}

std::vector<Matrix> small_graphs() {
    std::vector<Matrix> graphs;
    for (int n = 0; n <= 4; ++n) {
        int edge_count = n * (n - 1) / 2;
        for (int mask = 0; mask < (1 << edge_count); ++mask) {
            Matrix graph(n, std::vector<bool>(n));
            int bit = 0;
            for (int u = 0; u < n; ++u)
                for (int v = u + 1; v < n; ++v)
                    graph[u][v] = graph[v][u] = (mask & (1 << bit++)) != 0;
            graphs.push_back(graph);
        }
    }
    return graphs;
}

int main() {
    auto graphs = small_graphs();
    int checks = 0;
    for (const auto &pattern : graphs)
        for (const auto &host : graphs)
            for (bool induced : {false, true}) {
                auto result = najdi_vzor(pattern, host, induced);
                assert(result.has_value() == exhaustive_reference(pattern, host, induced));
                assert(!result || valid_embedding(pattern, host, induced, *result));
                ++checks;
            }
    std::cout << checks << " induced/non-induced graph cases passed\n";
}
"""


def main():
    source = (POSTUPY / "graf_iso.cpp").read_text(encoding="utf-8").split("int main()", 1)[0]
    with TemporaryDirectory(prefix="pal-postupy-graf-iso-") as workdir:
        directory = Path(workdir)
        test_source = directory / "verify.cpp"
        binary = directory / "verify"
        test_source.write_text(source + HARNESS, encoding="utf-8")
        subprocess.run(
            ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2",
             str(test_source), "-o", str(binary)],
            check=True,
        )
        subprocess.run([binary], check=True)


if __name__ == "__main__":
    main()
