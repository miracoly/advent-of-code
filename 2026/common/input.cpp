#include "common/input.h"

#include <charconv>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <system_error>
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

std::vector<std::string_view> Split(std::string_view text, char delimiter) {
  std::vector<std::string_view> split;
  while (true) {
    const auto end = text.find(delimiter);
    split.push_back(text.substr(0, end));
    if (end == std::string_view::npos) {
      break;
    }
    text.remove_prefix(end + 1);
  }
  return split;
}

std::int64_t ParseInt(std::string_view text) {
  std::int64_t value{};
  const auto* const begin = std::to_address(text.begin());
  const auto* const end = std::to_address(text.end());
  const auto [ptr, ec] = std::from_chars(begin, end, value);
  if (ec == std::errc::result_out_of_range) {
    throw std::out_of_range{"number too big"};
  }
  if (ec != std::errc{} || ptr != end) {
    throw std::invalid_argument{"not a number"};
  }
  return value;
}

std::vector<std::int64_t> ParseInts(std::string_view /*text*/) {
  throw std::logic_error("ParseInts: not implemented");
}

}  // namespace aoc
