#include "day06/solution.h"

#include <cstdint>
#include <ranges>
#include <string_view>
#include <vector>

#include "common/input.h"

namespace aoc::day06 {

namespace internal {

Instruction ParseInstruction(std::string_view raw_instruction) {
  const auto pos_dash = raw_instruction.find('-');
  return {
      .value = static_cast<int>(ParseInt(raw_instruction.substr(0, pos_dash))),
      .vertices = Split(raw_instruction.substr(pos_dash + 1), ',') |
                  std::views::transform(ParseInt) |
                  std::ranges::to<std::vector<int>>()};
}

std::vector<Instruction> ParseInstructions(std::string_view input) {
  return SplitLines(input) | std::views::transform(ParseInstruction) |
         std::ranges::to<std::vector>();
}

AdjacencyList BuildAdjacencyList(std::span<const Instruction> instructions) {
  AdjacencyList adjacency_list{};

  for (const auto& instruction : instructions) {
    adjacency_list[instruction.value].append_range(instruction.vertices);
    for (const auto vertex : instruction.vertices) {
      adjacency_list[vertex].push_back(instruction.value);
    }
  }

  return adjacency_list;
}

}  // namespace internal

std::int64_t Part1(std::string_view /*input*/) { return 0; }

std::int64_t Part2(std::string_view /*input*/) { return 0; }

}  // namespace aoc::day06
