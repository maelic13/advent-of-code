#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>

#include "aoc_shared.h"

using namespace std;
using namespace std::chrono;

static auto measure_travelled_distance(const string& program) -> int {
    int current_position = 0;
    int distance_travelled = 0;

    for (const char target : program) {
        int position;
        switch (target) {
            case 'r': position = 0; break;
            case 'o': position = 1; break;
            case 'y': position = 2; break;
            case 'g': position = 3; break;
            case 'b': position = 4; break;
            case 'v': position = 5; break;
            default: throw invalid_argument("No matching checkpoint");
        }

        const int wrap_offset = position <= current_position ? 6 : 0;
        const int distance = wrap_offset + position - current_position;
        current_position = position;
        distance_travelled += distance;
    }

    return distance_travelled;
}

auto main() -> int {
    const auto start = steady_clock::now();

    // read and parse file
    const string program = read_input("2026", "2", false);
    const auto file_read_time = steady_clock::now() - start;

    // part 1
    const auto part1_result = measure_travelled_distance(program);
    const auto part1_time = steady_clock::now() - start;

    // part 2
    const auto part2_result = 6 * program.length() - 5;
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    cout << part1_result << '\n';
    cout << part2_result << '\n';
    report_times(file_read_time, part1_time, part2_time);
}
