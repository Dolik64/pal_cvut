// Překlad a spuštění z kořene balíčku:
// g++ -std=c++17 -Wall -Wextra -Werror tools/test_postupy_text.cpp -o /tmp/test_postupy_text
// /tmp/test_postupy_text
#include <cassert>
#include <numeric>
#include <random>
#include <set>

#define main demo_bity
#include "../postupy/bity.cpp"
#undef main
#define main demo_kombinace
#include "../postupy/kombinace.cpp"
#undef main
#define main demo_intervaly
#include "../postupy/intervaly.cpp"
#undef main

void check_matches(const std::string &text, const std::string &pattern) {
    std::vector<std::size_t> expected;
    for (std::size_t start = 0; start + pattern.size() <= text.size(); ++start)
        if (text.compare(start, pattern.size(), pattern) == 0)
            expected.push_back(start);
    assert(shift_and(text, pattern) == expected);
}

std::string binary_word(int length, unsigned mask) {
    std::string word(length, 'a');
    for (int i = 0; i < length; ++i)
        if ((mask >> i) & 1u)
            word[i] = 'b';
    return word;
}

void test_shift_and() {
    for (int n = 0; n <= 8; ++n)
        for (unsigned text = 0; text < (1u << n); ++text)
            for (int m = 1; m <= 5; ++m)
                for (unsigned pattern = 0; pattern < (1u << m); ++pattern)
                    check_matches(binary_word(n, text), binary_word(m, pattern));

    check_matches(std::string(66, 'x'), std::string(64, 'x'));
    check_matches(std::string(63, 'x') + 'y' + std::string(63, 'x'),
                  'y' + std::string(63, 'x'));
    const std::string byte_pattern = {char(255), '\0'};
    check_matches(byte_pattern + byte_pattern, byte_pattern);
    for (const std::string &pattern : {std::string(), std::string(65, 'x')}) {
        bool rejected = false;
        try {
            shift_and("x", pattern);
        } catch (const std::invalid_argument &) {
            rejected = true;
        }
        assert(rejected);
    }
}

using Lists = std::vector<std::vector<int>>;

void collect_permutations(const std::vector<int> &values, unsigned used,
                          std::vector<int> &prefix, std::set<std::vector<int>> &expected) {
    if (prefix.size() == values.size()) {
        expected.insert(prefix);
        return;
    }
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (used & (1u << i))
            continue;
        prefix.push_back(values[i]);
        collect_permutations(values, used | (1u << i), prefix, expected);
        prefix.pop_back();
    }
}

void test_enumeration() {
    for (int n = 0; n <= 9; ++n) {
        for (int k = 0; k <= n; ++k) {
            Lists expected;
            for (unsigned mask = 0; mask < (1u << n); ++mask) {
                std::vector<int> subset;
                for (int i = 0; i < n; ++i)
                    if ((mask >> i) & 1u)
                        subset.push_back(i);
                if (static_cast<int>(subset.size()) == k)
                    expected.push_back(subset);
            }
            std::sort(expected.begin(), expected.end());

            Lists actual;
            for_subsets(n, k, [&](const std::vector<int> &items) { actual.push_back(items); });
            assert(actual == expected);
        }
    }

    for (const auto &values : Lists{{}, {5}, {2, -1, 0}, {2, 1, 2, 1}, {3, 3, 3}}) {
        std::set<std::vector<int>> expected;
        std::vector<int> prefix;
        collect_permutations(values, 0, prefix, expected);
        Lists actual;
        for_permutations(values, [&](const std::vector<int> &items) { actual.push_back(items); });
        assert(actual == Lists(expected.begin(), expected.end()));
    }
}

bool pairwise_disjoint(const std::vector<Interval> &intervals) {
    for (std::size_t i = 0; i < intervals.size(); ++i)
        for (std::size_t j = 0; j < i; ++j)
            if (intervals[i].start < intervals[j].end && intervals[j].start < intervals[i].end)
                return false;
    return true;
}

std::vector<Interval> resolve_ids(const std::vector<Interval> &all, const std::vector<int> &ids) {
    std::vector<Interval> selected;
    std::set<int> seen;
    for (int id : ids) {
        auto interval = std::find_if(all.begin(), all.end(),
                                     [id](const Interval &item) { return item.id == id; });
        assert(interval != all.end());
        assert(seen.insert(id).second);
        selected.push_back(*interval);
    }
    return selected;
}

long long total_weight(const std::vector<Interval> &intervals) {
    return std::accumulate(intervals.begin(), intervals.end(), 0LL,
                           [](long long total, const Interval &item) { return total + item.weight; });
}

void check_intervals(const std::vector<Interval> &intervals) {
    std::size_t best_count = 0;
    long long best_weight = 0;
    for (unsigned mask = 0; mask < (1u << intervals.size()); ++mask) {
        std::vector<Interval> candidate;
        for (std::size_t i = 0; i < intervals.size(); ++i)
            if ((mask >> i) & 1u)
                candidate.push_back(intervals[i]);
        if (pairwise_disjoint(candidate)) {
            best_count = std::max(best_count, candidate.size());
            best_weight = std::max(best_weight, total_weight(candidate));
        }
    }

    auto by_count = resolve_ids(intervals, max_count(intervals));
    assert(pairwise_disjoint(by_count));
    assert(by_count.size() == best_count);

    auto answer = max_weight(intervals);
    auto by_weight = resolve_ids(intervals, answer.ids);
    assert(pairwise_disjoint(by_weight));
    assert(total_weight(by_weight) == answer.weight);
    assert(answer.weight == best_weight);
}

void test_intervals() {
    check_intervals({});
    check_intervals({{-5, -2, 4, 84}});
    check_intervals({{-5, -2, -4, 84}});

    const std::vector<Interval> touching = {{2, 3, 4, 70}, {-3, 2, 5, 14}};
    check_intervals(touching);
    assert(max_count(touching) == std::vector<int>({14, 70}));
    assert(max_weight(touching).ids == std::vector<int>({14, 70}));
    assert(max_weight(touching).weight == 9);

    const auto same_end = std::vector<Interval>{{0, 3, 3, 10}, {1, 3, 6, 12}, {3, 5, 1, 14}};
    check_intervals(same_end);

    std::mt19937 generator(32023);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<Interval> intervals;
        const int n = int(generator() % 9);
        for (int i = 0; i < n; ++i) {
            int start = int(generator() % 11) - 5;
            int end = start + 1 + int(generator() % 5);
            long long weight = int(generator() % 19) - 9;
            intervals.push_back({start, end, weight, 4 * i + 12});
        }
        check_intervals(intervals);
    }
}

int main() {
    test_shift_and();
    test_enumeration();
    test_intervals();
    std::cout << "Shift-And, výčty a intervaly: OK\n";
}
