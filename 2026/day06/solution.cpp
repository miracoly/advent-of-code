#include "day06/solution.h"

#include <cstdint>
#include <ranges>
#include <span>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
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

int FindMiddle(const AdjacencyList& adjacency_list) {
  const auto& al = adjacency_list;

  std::unordered_set<int> current_ring;
  const auto is_outer_ring = [](const AdjacencyList::value_type& p) {
    return p.second.size() < 4;
  };
  current_ring.insert_range(std::views::filter(al, is_outer_ring) |
                            std::views::keys);

  std::unordered_set<int> visited(current_ring);
  const auto neighbors_of = [&al](int id) -> decltype(auto) {
    return al.at(id);
  };

  while (current_ring.size() > 1) {
    std::unordered_set<int> next_ring;

    auto all_neighbors =
        current_ring | std::views::transform(neighbors_of) | std::views::join;

    for (const int neighbor : all_neighbors) {
      if (visited.insert(neighbor).second) {
        next_ring.insert(neighbor);
      }
    }

    current_ring = std::move(next_ring);
  }

  return *current_ring.begin();
}

}  // namespace internal

std::int64_t Part1(std::string_view input) {
  using namespace internal;  // NOLINT
  return FindMiddle(BuildAdjacencyList(ParseInstructions(input)));
}

std::int64_t Part2(std::string_view /*input*/) { return 0; }

}  // namespace aoc::day06
