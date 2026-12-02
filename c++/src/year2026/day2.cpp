#include <chrono>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>

#include "aoc_shared.h"

using namespace std;
using namespace std::chrono;

static auto measure_travelled_distance(const string& program) -> int {
    constexpr string checkpoints = "roygbvroygbv";
    int current_position = 0;
    int distance_travelled = 0;
    for (int i = 0; i < program.length(); i++) {
        int distance = 0;
        for (int j = current_position; checkpoints[j] != program[i] || distance == 0; j++) {
            current_position++;
            distance++;
        }
        current_position = current_position % 6;
        distance_travelled += distance;
    }
    return distance_travelled;
}

static auto find_max_travel_distance(const string& program) -> int {
    constexpr string checkpoints = "roygbv";
    int travel_distance = 0;

    std::unordered_map<char, int> checkpoint_counts;
    for (int i = 0; i < program.length(); i++) {
        checkpoint_counts[program[i]]++;
    }

    for (int i = 0; i < checkpoints.length(); i++) {
        if (checkpoint_counts[checkpoints[i]] > 0) {
            travel_distance += (checkpoint_counts[checkpoints[i]] - 1) * 6 + 5;
        }
    }

    return travel_distance;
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
    auto part2_result = find_max_travel_distance(program);
    const auto part2_time = steady_clock::now() - start;

    // report results and times
    cout << part1_result << '\n';
    cout << part2_result << '\n';
    report_times(file_read_time, part1_time, part2_time);
}
