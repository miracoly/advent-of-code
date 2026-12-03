#include <gtest/gtest.h>

#include <string_view>

#include "day03/solution.h"

namespace aoc::day03 {
namespace {

// The example maps from the puzzle description. Each ends with a newline, as
// the real input does.

TEST(Day03Test, Part1FindsOneSquareInEachMap) {
  // Corners of the whole map.
  EXPECT_EQ(Part1("#...#\n"
                  ".....\n"
                  ".....\n"
                  ".....\n"
                  "#...#\n"),
            1);
  // Square away from the edges, rows below it empty.
  EXPECT_EQ(Part1(".#..#\n"
                  ".....\n"
                  ".....\n"
                  ".#..#\n"
                  ".....\n"),
            1);
  // Smallest square: four neighbouring trees.
  EXPECT_EQ(Part1(".....\n"
                  ".....\n"
                  ".##..\n"
                  ".##..\n"
                  ".....\n"),
            1);
  // Many trees, but only one complete square.
  EXPECT_EQ(Part1("#.###\n"
                  ".##.#\n"
                  "##.##\n"
                  ".#.#.\n"
                  ".##.#\n"),
            1);
}

TEST(Day03Test, Part1FindsTwoSquaresInEachMap) {
  // One square nested inside another.
  EXPECT_EQ(Part1("#..#\n"
                  ".##.\n"
                  ".##.\n"
                  "#..#\n"),
            2);
  // Two squares share a corner.
  EXPECT_EQ(Part1("#...#\n"
                  ".....\n"
                  "..#.#\n"
                  ".....\n"
                  "#.#.#\n"),
            2);
  // Two overlapping squares of side 4.
  EXPECT_EQ(Part1("#...#..\n"
                  ".......\n"
                  "..#...#\n"
                  ".......\n"
                  "#...#..\n"
                  ".......\n"
                  "..#...#\n"),
            2);
  EXPECT_EQ(Part1(".##..\n"
                  ".##.#\n"
                  ".....\n"
                  "#.##.\n"
                  "..##.\n"),
            2);
}

TEST(Day03Test, Part1CountsSmallAndLargeSquares) {
  EXPECT_EQ(Part1("#.#.#\n"
                  ".....\n"
                  "#.#.#\n"
                  ".....\n"
                  "#.#.#\n"),
            5);
}

// 16 squares of side 1, 9 of side 2, 4 of side 3 and 1 of side 4.
TEST(Day03Test, Part1CountsEverySquareInFullForest) {
  EXPECT_EQ(Part1("#####\n"
                  "#####\n"
                  "#####\n"
                  "#####\n"
                  "#####\n"),
            30);
}

TEST(Day03Test, Part2FindsOneSquareInEachMap) {
  // Grid-aligned squares still count.
  EXPECT_EQ(Part2("#...#\n"
                  ".....\n"
                  ".....\n"
                  ".....\n"
                  "#...#\n"),
            1);
  // Tilted, edges step 3 across and 1 down.
  EXPECT_EQ(Part2(".#...\n"
                  "....#\n"
                  ".....\n"
                  "#....\n"
                  "...#.\n"),
            1);
  // Diamond, rotated by 45 degrees.
  EXPECT_EQ(Part2("..#..\n"
                  ".....\n"
                  "#...#\n"
                  ".....\n"
                  "..#..\n"),
            1);
  // Tilted, edges step 4 across and 2 up.
  EXPECT_EQ(Part2("....#..\n"
                  ".......\n"
                  "#......\n"
                  ".......\n"
                  "......#\n"
                  ".......\n"
                  "..#....\n"),
            1);
}

// Four small squares, a medium square and a large square.
TEST(Day03Test, Part2FindsSixSquaresInEachMap) {
  EXPECT_EQ(Part2("#..#..#\n"
                  ".......\n"
                  ".......\n"
                  "#..#..#\n"
                  ".......\n"
                  ".......\n"
                  "#..#..#\n"),
            6);
  EXPECT_EQ(Part2("..#....\n"
                  "....#..\n"
                  ".#....#\n"
                  "...#...\n"
                  "#....#.\n"
                  "..#....\n"
                  "....#..\n"),
            6);
}

// The same map has a single grid-aligned square in part 1.
TEST(Day03Test, Part2CountsRotatedSquaresInDenseMap) {
  EXPECT_EQ(Part2("#.###\n"
                  ".##.#\n"
                  "##.##\n"
                  ".#.#.\n"
                  ".##.#\n"),
            5);
}

TEST(Day03Test, Part2CountsEverySquareInFullForest) {
  EXPECT_EQ(Part2("#######\n"
                  "#######\n"
                  "#######\n"
                  "#######\n"
                  "#######\n"
                  "#######\n"
                  "#######\n"),
            196);
}

}  // namespace
}  // namespace aoc::day03
