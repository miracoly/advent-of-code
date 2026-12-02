#include <gtest/gtest.h>

#include <string_view>

#include "day02/solution.h"

namespace aoc::day02 {
namespace {

// The program walked through step by step in the puzzle description.
constexpr std::string_view kExample = "obbvb";

TEST(Day02Test, Part1SolvesWalkthroughExample) {
  EXPECT_EQ(Part1(kExample), 16);
}

TEST(Day02Test, Part1SameColorAsCurrentTravelsFullCycle) {
  EXPECT_EQ(Part1("roygbv"), 11);
}

TEST(Day02Test, Part1PreviousColorTravelsFiveEachTime) {
  EXPECT_EQ(Part1("vbgyor"), 30);
}

TEST(Day02Test, Part1RepeatedColorTravelsFullCycleEachTime) {
  EXPECT_EQ(Part1("vvvvvv"), 35);
}

// The real input arrives with a final newline, which is not an instruction.
TEST(Day02Test, Part1IgnoresTrailingNewline) {
  EXPECT_EQ(Part1("obbvb\n"), 16);
}

// Replace 0 with the example answer once part 2 is unlocked.
TEST(Day02Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), 0); }

}  // namespace
}  // namespace aoc::day02
