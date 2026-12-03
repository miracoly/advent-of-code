#include "day03/solution.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "common/input.h"

namespace aoc::day03 {

std::int64_t Part1(std::string_view input) {
  const auto lines{SplitLines(input)};
  std::int64_t count{0};

  for (std::size_t row{0}; row < lines.size(); ++row) {
    for (std::size_t col{0}; col < lines.size(); ++col) {
      if (lines[row][col] != '#') continue;

      const std::size_t dimension{
          std::min(lines.size() - row, lines.size() - col)};
      for (std::size_t diff{1}; diff < dimension; ++diff) {
        const auto is_square = [&]() {
          return lines[row][col + diff] == '#' &&
                 lines[row + diff][col] == '#' &&
                 lines[row + diff][col + diff] == '#';
        };
        if (is_square()) {
          ++count;
        }
      }
    }
  }

  return count;
}

std::int64_t Part2(std::string_view input) {
  const auto lines{SplitLines(input)};
  std::int64_t count{0};

  for (std::size_t row{0}; row < lines.size(); ++row) {
    for (std::size_t col{0}; col < lines.size(); ++col) {
      if (lines[row][col] != '#') continue;

      const std::size_t dimension{
          std::min(lines.size() - row, lines.size() - col)};
      for (std::size_t diff{1}; diff < dimension; ++diff) {
        for (std::size_t rotation{0}; rotation < lines.size(); ++rotation) {
          const auto in_bounds = [&]() {
            const auto sr = static_cast<std::int64_t>(row);
            const auto sc = static_cast<std::int64_t>(col);
            const auto srot = static_cast<std::int64_t>(rotation);
            const auto sdiff = static_cast<std::int64_t>(diff);
            const auto one = sr - srot;
            const auto two = sc + srot;
            const auto three = sr + sdiff - srot;
            const auto four = sc + sdiff + srot;
            const auto size = static_cast<std::int64_t>(lines.size());
            return 0 <= one && one < size && 0 <= two && two < size &&
                   0 <= three && three < size && 0 <= four && four < size;
          };
          const auto is_square = [&]() {
            return lines[row - rotation][col + diff] == '#' &&
                   lines[row + diff][col + rotation] == '#' &&
                   lines[row + diff - rotation][col + diff + rotation] == '#';
          };
          if (!in_bounds()) continue;
          if (is_square()) {
            ++count;
          }
        }
      }
    }
  }
  return count;
}

}  // namespace aoc::day03
