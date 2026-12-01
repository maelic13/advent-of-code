#include <aoc_shared.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;
using namespace std::chrono;

auto main() -> int {
    const auto start = steady_clock::now();

    // read and parse file
    ifstream file = read_input("2026", "1", false);
    unordered_map<int, size_t> items;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        int value;
        from_chars(line.data(), line.data() + line.size(), value);
        ++items[value];
    }
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    vector<pair<int, size_t>> items_sorted(items.begin(), items.end());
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
