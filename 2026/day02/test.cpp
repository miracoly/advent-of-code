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

// rybryb is rearranged into rrbbyy, as walked through in the puzzle.
TEST(Day02Test, Part2SolvesWalkthroughExample) {
  EXPECT_EQ(Part2("rybryb"), 32);
}

// vrvbvg is rearranged into rvvvbg.
TEST(Day02Test, Part2PrefersPreviousColorWhenCurrentIsUsedUp) {
  EXPECT_EQ(Part2("vrvbvg"), 33);
}

TEST(Day02Test, Part2SolvesExampleWithoutRed) {
  EXPECT_EQ(Part2("groovyyoyo"), 55);
}

TEST(Day02Test, Part2SolvesExampleWithEveryColorThreeTimes) {
  EXPECT_EQ(Part2("roygbvroygbvroygbv"), 103);
}

TEST(Day02Test, Part2IgnoresTrailingNewline) {
  EXPECT_EQ(Part2("rybryb\n"), 32);
}

}  // namespace
}  // namespace aoc::day02
