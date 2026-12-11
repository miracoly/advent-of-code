#ifndef DAY06_SOLUTION_H_
#define DAY06_SOLUTION_H_

#include <cstdint>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace aoc::day06 {

// Both parts take the whole puzzle input, exactly as it came in on stdin.
std::int64_t Part1(std::string_view input);
std::int64_t Part2(std::string_view input);

namespace internal {

struct Instruction {
  int value;
  std::vector<int> vertices;
};

Instruction ParseInstruction(std::string_view raw_instruction);

using AdjacencyList = std::unordered_map<int, std::vector<int>>;

std::vector<Instruction> ParseInstructions(std::string_view input);

AdjacencyList BuildAdjacencyList(std::span<const Instruction> instructions);

int FindMiddle(const AdjacencyList& adjacency_list);

}  // namespace internal

}  // namespace aoc::day06

#endif  // DAY06_SOLUTION_H_
