#include "day04/solution.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "common/input.h"

namespace aoc::day04 {

namespace {

constexpr std::vector<std::string_view> SplitIntoInstructions(
    std::size_t size, std::string_view barcode) {
  std::vector<std::string_view> res;
  for (std::size_t i{0}; i < barcode.size(); i += size) {
    res.push_back(barcode.substr(i, std::min(size, barcode.size() - i)));
  }
  return res;
}

constexpr bool CoversBarcode(std::size_t instruction_size,
                             std::string_view barcode) {
  const auto instructions = SplitIntoInstructions(instruction_size, barcode);
  for (std::size_t c{0}; c < instruction_size; ++c) {
    char last{'?'};
    for (std::size_t r{0}; r < instructions.size(); ++r) {
      if (instructions[r].size() <= c) continue;
      const auto curr = instructions[r][c];
      if (r == 0) {
        last = curr;
        continue;
      }

      if (curr != '?' && last != '?' && last != curr) return false;
      last = curr == '?' ? last : curr;
    }
  }
  return true;
}

constexpr int MinInstructions(std::string_view barcode) {
  for (std::size_t size{1}; size <= barcode.size(); ++size) {
    if (CoversBarcode(size, barcode)) return static_cast<int>(size);
  }
  return static_cast<int>(barcode.size());
}

}  // namespace

std::int64_t Part1(std::string_view input) {
  const auto barcodes = SplitLines(input);

  std::int64_t count_instructions{0};
  for (const auto barcode : barcodes) {
    count_instructions += MinInstructions(barcode);
  }

  return count_instructions;
}

std::int64_t Part2(std::string_view input) {
  std::string barcode(input);
  std::erase(barcode, '\n');
  return MinInstructions(barcode);
}

}  // namespace aoc::day04
