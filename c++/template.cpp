#include <chrono>
#include <ranges>
#include <iostream>
#include <string>

#include "aoc_shared.h"

using namespace std;
using namespace std::chrono;

auto main() -> int {
    const auto start = steady_clock::now();

    // read and parse file
    const string input = read_input("2026", "1", true);
    for (const auto line : views::split(input, '\n')) {
        if (line.empty()) continue;
    }
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    const auto part1_result = 0;
    const auto part1_time = steady_clock::now() - start;

    // part 2
    const auto part2_result = 0;
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    cout << part1_result << '\n';
    cout << part2_result << '\n';
    report_times(file_read_time, part1_time, part2_time);
}
