#ifndef READ_INPUT_H
#define READ_INPUT_H

#include <fstream>
#include <string>

auto read_input(const std::string& year, const std::string& day, bool example) -> std::ifstream;

#endif  // READ_INPUT_H
