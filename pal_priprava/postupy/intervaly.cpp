#include <algorithm>
#include <iostream>
#include <vector>

struct Interval {
    int start;
    int end;
    long long weight;
    int id;
};

void sort_by_end(std::vector<Interval> &intervals) {
    std::stable_sort(intervals.begin(), intervals.end(), [](const Interval &a, const Interval &b) {
        return a.end < b.end;
    });
}

std::vector<int> max_count(std::vector<Interval> intervals) {
    sort_by_end(intervals);
    std::vector<int> selected;
    int last_end = 0;
    for (const auto &interval : intervals) {
        if (selected.empty() || interval.start >= last_end) {
            selected.push_back(interval.id);
            last_end = interval.end;
        }
    }
    return selected;
}

struct WeightedSelection {
    long long weight;
    std::vector<int> ids;
};

WeightedSelection max_weight(std::vector<Interval> intervals) {
    sort_by_end(intervals);
    const int n = static_cast<int>(intervals.size());
    std::vector<int> ends;
    for (const auto &interval : intervals)
        ends.push_back(interval.end);

    // best[i] je nejlepší váha v prefixu prvních i intervalů.
    std::vector<long long> best(n + 1);
    std::vector<int> previous(n + 1);
    std::vector<bool> take(n + 1);
    for (int i = 1; i <= n; ++i) {
        const auto &interval = intervals[i - 1];
        // Počet dřívějších intervalů s koncem <= začátku tohoto intervalu.
        int compatible = std::upper_bound(ends.begin(), ends.begin() + i - 1,
                                          interval.start) - ends.begin();
        long long with_interval = best[compatible] + interval.weight;
        if (with_interval > best[i - 1]) {
            best[i] = with_interval;
            previous[i] = compatible;
            take[i] = true;
        } else {
            best[i] = best[i - 1];
            previous[i] = i - 1;
        }
    }

    WeightedSelection result{best[n], {}};
    for (int i = n; i > 0; i = previous[i])
        if (take[i])
            result.ids.push_back(intervals[i - 1].id);
    std::reverse(result.ids.begin(), result.ids.end());
    return result;
}

// Ukázka volání. Tuto funkci main nahraď načtením dat a výpisem podle zadání.
int main() {
    const std::vector<Interval> intervals = {{0, 3, 1, 0}, {2, 4, 100, 1}, {3, 5, 1, 2}};
    auto most = max_count(intervals);
    std::cout << most.size() << '\n';
    for (int id : most)
        std::cout << id << '\n';
    auto heaviest = max_weight(intervals);
    std::cout << heaviest.weight << '\n';
    for (int id : heaviest.ids)
        std::cout << id << '\n';
    return 0;
}
