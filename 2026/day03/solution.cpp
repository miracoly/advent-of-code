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
          const auto in_bounds =
              rotation <= row && col + diff + rotation < lines.size();
          if (!in_bounds) continue;

          const auto is_square =
              lines[row - rotation][col + diff] == '#' &&
              lines[row + diff][col + rotation] == '#' &&
              lines[row + diff - rotation][col + diff + rotation] == '#';
          if (is_square) {
            ++count;
          }
        }
      }
    }
  }
  return count;
}

}  // namespace aoc::day03
