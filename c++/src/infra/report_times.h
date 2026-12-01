#ifndef REPORT_TIMES_H
#define REPORT_TIMES_H

#include <chrono>

auto report_times(const std::chrono::steady_clock::duration& file_parse_time,
                  const std::chrono::steady_clock::duration& part1_time,
                  const std::chrono::steady_clock::duration& part2_time) -> void;

#endif  // REPORT_TIMES_H
