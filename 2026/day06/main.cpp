#include <iostream>
#include <iterator>
#include <print>
#include <string>

#include "day06/solution.h"

// An uncaught exception ends the program with its message, which is all a
// puzzle solver needs.
int main() {  // NOLINT(bugprone-exception-escape)
  const std::string input{std::istreambuf_iterator<char>(std::cin), {}};
  std::println("Part 1: {}", aoc::day06::Part1(input));
  std::println("Part 2: {}", aoc::day06::Part2(input));
}
