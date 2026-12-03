#include "day02/solution.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace aoc::day02 {

namespace {

constexpr std::string_view kWaypoints{"roygbv"};

}

std::int64_t Part1(std::string_view input) {
  std::int64_t distance{0};
  std::size_t index{0};
  for (const char c : input) {
    ++distance;
    ++index;
    if (index >= kWaypoints.size()) {
      index = 0;
    }
    while (c != kWaypoints[index] && c != '\n') {
      ++distance;
      ++index;
      if (index >= kWaypoints.size()) {
        index = 0;
      }
    }
    if (c == '\n') {
      --distance;
    }
  }

  return distance;
}

namespace {

constexpr std::size_t Distance(std::size_t curr_pos, std::size_t target) {
  if (curr_pos == target) return 6;
  return (target + kWaypoints.size() - curr_pos) % kWaypoints.size();
}

}  // namespace

std::int64_t Part2(std::string_view input) {
  constexpr std::string_view best_order{"rvbgyo"};

  std::array<std::int64_t, 'y' + 1> occurrences{};
  for (const char c : input) {
    ++occurrences[static_cast<unsigned char>(c)];
  }

  std::int64_t result{};
  std::size_t curr_pos{0};
  for (const char c : best_order) {
    const auto count = occurrences[static_cast<unsigned char>(c)];
    if (count == 0) continue;
    const auto target = kWaypoints.find(c);
    result += static_cast<std::int64_t>(Distance(curr_pos, target)) +
              ((count - 1) * 6);
    curr_pos = target;
  }

  return result;
}

}  // namespace aoc::day02
