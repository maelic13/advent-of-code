#include <chrono>
#include <fstream>
#include <iostream>
#include <print>
#include <string>

#include "aoc_shared.h"

using namespace std;
using namespace std::chrono;

auto main() -> int {
    constexpr bool use_example = false;
    const auto start = steady_clock::now();

    // read and parse file
    ifstream file = read_input("2026", "1", use_example);
    string line;
    while (getline(file, line)) {
        // Parse each line here, including blank lines if the puzzle uses them.
    }
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    auto part1_result = 0;
    const auto part1_time = steady_clock::now() - start;

    // part 2
    auto part2_result = 0;
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    std::println(std::cout, "{}\n{}", part1_result, part2_result);
    report_times(file_read_time, part1_time, part2_time);
}
