#include <gtest/gtest.h>

#include <string_view>

#include "day04/solution.h"

namespace aoc::day04 {
namespace {

// Paste the example input from the puzzle description here.
constexpr std::string_view kExample;

// Replace 0 with the answers the puzzle gives for the example.
TEST(Day04Test, Part1SolvesExample) { EXPECT_EQ(Part1(kExample), 0); }

TEST(Day04Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), 0); }

}  // namespace
}  // namespace aoc::day04
