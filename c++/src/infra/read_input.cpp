#include "read_input.h"

#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {

auto get_input_path() -> fs::path {
    const auto start = fs::current_path();
    for (auto current = start;; current = current.parent_path()) {
        if (const auto inputs = current / "inputs"; fs::is_directory(inputs)) return inputs;
        if (current == current.root_path()) break;
    }
    throw std::runtime_error("Inputs directory not found from: " + start.string());
}

}  // namespace

auto read_input(const std::string& year, const std::string& day, const bool example)
    -> std::ifstream {
    const auto suffix = example ? "_ex" : "";
    const auto file_path = get_input_path() / year / ("day" + day + suffix + ".txt");

    std::ifstream file(file_path);
    if (!file) throw std::runtime_error("Failed to open file: " + file_path.string());
    return file;
}
