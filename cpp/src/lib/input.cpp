#include "input.hpp"
#include <fstream>
#include <stdexcept>

namespace aoc {
std::string read_file(const std::string &path) {
  std::ifstream file(path);
  if (!file)
    throw std::runtime_error("cannot open " + path);
  return {std::istreambuf_iterator<char>(file), {}};
}
} // namespace aoc
