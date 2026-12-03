#include "day03/solution.h"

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

std::int64_t Part2(std::string_view /*input*/) { return 0; }

}  // namespace aoc::day03
