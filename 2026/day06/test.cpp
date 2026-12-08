#include <gtest/gtest.h>

#include <string_view>

#include "day06/solution.h"

namespace aoc::day06 {
namespace {

// 4--9--2
// |  |  |
// 1--6--5
// |  |  |
// 3--8--7
constexpr std::string_view kExample =
    "7-8\n"
    "6-9,8\n"
    "1-4,6\n"
    "5-7,6,2\n"
    "9-2,4\n"
    "3-1\n"
    "8-3\n";

// Run only these with: task test FILTER='^Day06Test'

TEST(Day06Test, Part1SolvesExample) { EXPECT_EQ(Part1(kExample), 6); }

// The tests below are not from the puzzle. Each one mirrors something the real
// input does; the grid it encodes is drawn in the comment above it.

TEST(Day06Test, Part1AcceptsMissingTrailingNewline) {
  constexpr std::string_view input =
      "7-8\n6-9,8\n1-4,6\n5-7,6,2\n9-2,4\n3-1\n8-3";
  EXPECT_EQ(Part1(input), 6);
}

// 1--2--3
// |  |  |
// 4--5--6
// |  |  |
// 7--8--9
// Light 5 has no line of its own: all four of its wires are listed by its
// neighbours. The real input has 116 lights like that.
TEST(Day06Test, Part1FindsMiddleThatOnlyAppearsAsTarget) {
  constexpr std::string_view input =
      "1-2,4\n"
      "2-3,5\n"
      "3-6\n"
      "4-5,7\n"
      "6-5,9\n"
      "7-8\n"
      "8-5,9\n";
  EXPECT_EQ(Part1(input), 5);
}

//    1--1680----7
//    |    |     |
//   42--2026--999
//    |    |     |
//  300---12--1500
// IDs are not 1..n: the real input goes up to 2026 with only 1681 lights.
TEST(Day06Test, Part1HandlesSparseIds) {
  constexpr std::string_view input =
      "12-2026,1500\n"
      "999-2026,1500\n"
      "42-300\n"
      "300-12\n"
      "1-1680,42\n"
      "7-1680,999\n"
      "2026-1680,42\n";
  EXPECT_EQ(Part1(input), 2026);
}

// 22--14---7--23---3
//  |   |   |   |   |
// 17--15--19---5--24
//  |   |   |   |   |
// 16---1---9---8--13
//  |   |   |   |   |
//  6--18---4--20--21
//  |   |   |   |   |
// 11--12--10--25---2
// Nine lights have four wires here, so "the light with four wires" is not
// enough; only 9 is the same distance from every corner. The line for light 4
// lists four lights, the most any line in the real input does.
TEST(Day06Test, Part1FindsMiddleOfLargerGrid) {
  constexpr std::string_view input =
      "13-8,21\n"
      "3-23,24\n"
      "23-7,5\n"
      "2-21\n"
      "6-18,11\n"
      "9-1,8\n"
      "19-7,5,9\n"
      "14-22,7\n"
      "25-20,10,2\n"
      "8-5,20\n"
      "12-18,11,10\n"
      "4-9,18,20,10\n"
      "15-14,19\n"
      "1-15,18\n"
      "17-22,15\n"
      "16-17,1,6\n"
      "21-20\n"
      "24-5,13\n";
  EXPECT_EQ(Part1(input), 9);
}

TEST(Day06Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), 0); }

}  // namespace
}  // namespace aoc::day06
