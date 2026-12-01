#include <aoc_shared.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <iostream>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using namespace std::chrono;

auto main() -> int {
    const auto start = steady_clock::now();

    // read and parse file
    const string input = read_input("2026", "1", false);
    array<size_t, 1000> items{};

    for (const auto line : views::split(input, '\n')) {
        if (line.empty()) continue;

        int value;
        from_chars(line.data(), line.data() + line.size(), value);
        ++items[value];
    }
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    vector<pair<int, size_t>> items_sorted;
    for (size_t value = 0; value < items.size(); ++value) {
        if (items[value] > 0) items_sorted.emplace_back(value, items[value]);
    }
    ranges::sort(items_sorted, greater{}, &pair<int, size_t>::second);
    const int part1_result = items_sorted[0].first * items_sorted[1].first * items_sorted[2].first;
    const auto part1_time = steady_clock::now() - start;

    // part 2
    const auto n = items_sorted.size();
    const int part2_result =
        items_sorted[n - 1].first * items_sorted[n - 2].first * items_sorted[n - 3].first;
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    cout << part1_result << '\n';
    cout << part2_result << '\n';
    report_times(file_read_time, part1_time, part2_time);
}
