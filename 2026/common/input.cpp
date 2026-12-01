#include "common/input.h"

#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace aoc {

std::vector<std::string_view> SplitLines(std::string_view text) {
  std::vector<std::string_view> lines;
  while (!text.empty()) {
    const auto end = text.find('\n');
    lines.push_back(text.substr(0, end));
    if (end == std::string_view::npos) {
      break;
    }
    text.remove_prefix(end + 1);
  }
  return lines;
}

std::vector<std::string_view> Split(std::string_view /*text*/,
                                    char /*delimiter*/) {
  throw std::logic_error("Split: not implemented");
}

std::vector<std::int64_t> ParseInts(std::string_view /*text*/) {
  throw std::logic_error("ParseInts: not implemented");
}

}  // namespace aoc
