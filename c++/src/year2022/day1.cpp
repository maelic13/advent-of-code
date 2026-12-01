#include <algorithm>
#include <charconv>
#include <chrono>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

#include "aoc_shared.h"

using namespace std;
using namespace std::chrono;

auto main() -> int {
    const auto start = steady_clock::now();

    // read and parse file
    const string input = read_input("2022", "1", false);
    vector<int> sums = {};
    int sum = 0;

    for (const auto line : views::split(input, '\n')) {
        if (line.empty()) {
            sums.push_back(sum);
            sum = 0;
            continue;
        }
        int value;
        from_chars(line.data(), line.data() + line.size(), value);
        sum += value;
    }
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    const auto part1_result = *ranges::max_element(sums);
    const auto part1_time = steady_clock::now() - start;

    // part 2
    ranges::sort(sums);
    const auto part2_result = reduce(sums.end() - 3, sums.end());
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    cout << part1_result << endl;
    cout << part2_result << endl;
    report_times(file_read_time, part1_time, part2_time);
}
