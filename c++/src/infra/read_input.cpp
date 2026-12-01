#include "read_input.h"

#include <cstdio>
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {

auto get_input_path() -> fs::path { return INPUTS_DIR; }

}  // namespace

auto read_input(const std::string& year, const std::string& day, const bool example)
    -> std::string {
    const auto suffix = example ? "_ex" : "";
    const auto file_path = (get_input_path() / year / ("day" + day + suffix + ".txt")).string();

    std::string content(fs::file_size(file_path), '\0');

    std::FILE* file = std::fopen(file_path.c_str(), "rb");
    if (!file) throw std::runtime_error("Failed to open file: " + file_path);
    const auto bytes_read = std::fread(content.data(), 1, content.size(), file);
    std::fclose(file);

    content.resize(bytes_read);
    return content;
}
