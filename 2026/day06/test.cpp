#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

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

}  // namespace

namespace internal {
namespace {

// Run only these with: task test FILTER='^ParseInstructionTest'
// Every line is taken from the real input. A raw instruction is one line
// without its '\n', as SplitLines leaves it.

TEST(ParseInstructionTest, ParsesSingleEdge) {
  const auto instruction = ParseInstruction("1094-1252");
  EXPECT_EQ(instruction.value, 1094);
  EXPECT_EQ(instruction.vertices, std::vector<int>{1252});
}

// "-93" would also parse, as minus 93, so the dash has to be skipped.
TEST(ParseInstructionTest, DoesNotReadDashAsMinusSign) {
  const auto instruction = ParseInstruction("861-93,765,996,1430");
  EXPECT_EQ(instruction.vertices.front(), 93);
}

TEST(ParseInstructionTest, ParsesSeveralEdgesInOrder) {
  const auto instruction = ParseInstruction("1398-350,107,1481");
  EXPECT_EQ(instruction.value, 1398);
  EXPECT_EQ(instruction.vertices, (std::vector<int>{350, 107, 1481}));
}

// Four edges is the most any line in the real input has.
TEST(ParseInstructionTest, ParsesFourEdges) {
  const auto instruction = ParseInstruction("861-93,765,996,1430");
  EXPECT_EQ(instruction.value, 861);
  EXPECT_EQ(instruction.vertices, (std::vector<int>{93, 765, 996, 1430}));
}

// The smallest and largest IDs in the real input, on either side of the dash.
TEST(ParseInstructionTest, ParsesSmallestAndLargestIds) {
  const auto smallest = ParseInstruction("1-241,510");
  EXPECT_EQ(smallest.value, 1);
  EXPECT_EQ(smallest.vertices, (std::vector<int>{241, 510}));

  const auto largest = ParseInstruction("2026-1132,1329");
  EXPECT_EQ(largest.value, 2026);
  EXPECT_EQ(largest.vertices, (std::vector<int>{1132, 1329}));

  const auto as_vertex = ParseInstruction("545-2026,319");
  EXPECT_EQ(as_vertex.value, 545);
  EXPECT_EQ(as_vertex.vertices, (std::vector<int>{2026, 319}));
}

// One-digit IDs: the dash sits right after the first character.
TEST(ParseInstructionTest, ParsesSingleDigitIds) {
  const auto instruction = ParseInstruction("2-661,527");
  EXPECT_EQ(instruction.value, 2);
  EXPECT_EQ(instruction.vertices, (std::vector<int>{661, 527}));

  const auto as_vertex = ParseInstruction("839-1470,1,1186,1086");
  EXPECT_EQ(as_vertex.vertices, (std::vector<int>{1470, 1, 1186, 1086}));
}

// Run only these with: task test FILTER='^ParseInstructionsTest'
// Instruction has no operator==, so value and vertices are compared one by one.

TEST(ParseInstructionsTest, ParsesEveryLineInOrder) {
  const auto instructions = ParseInstructions(kExample);
  ASSERT_EQ(instructions.size(), 7);

  const std::vector<int> values{7, 6, 1, 5, 9, 3, 8};
  const std::vector<std::vector<int>> vertices{
      {8}, {9, 8}, {4, 6}, {7, 6, 2}, {2, 4}, {1}, {3}};
  for (std::size_t i{0}; i < instructions.size(); ++i) {
    SCOPED_TRACE(i);
    EXPECT_EQ(instructions[i].value, values[i]);
    EXPECT_EQ(instructions[i].vertices, vertices[i]);
  }
}

TEST(ParseInstructionsTest, ReadsLastLineWithoutNewline) {
  const auto instructions = ParseInstructions("7-8\n6-9,8\n8-3");
  ASSERT_EQ(instructions.size(), 3);
  EXPECT_EQ(instructions.back().value, 8);
  EXPECT_EQ(instructions.back().vertices, std::vector<int>{3});
}

TEST(ParseInstructionsTest, EmptyInputGivesNoInstructions) {
  EXPECT_TRUE(ParseInstructions("").empty());
}

// Run only these with: task test FILTER='^BuildAdjacencyListTest'
// The order of a light's neighbours depends on the order of the lines, which
// the puzzle does not fix, so the tests compare them sorted.
std::vector<int> SortedNeighbors(const AdjacencyList& adjacency, int light) {
  auto neighbors = adjacency.at(light);
  std::ranges::sort(neighbors);
  return neighbors;
}

TEST(BuildAdjacencyListTest, AddsWireInBothDirections) {
  const std::vector<Instruction> instructions{{.value = 5, .vertices = {7}}};
  const auto adjacency = BuildAdjacencyList(instructions);
  EXPECT_EQ(adjacency.size(), 2);
  EXPECT_EQ(SortedNeighbors(adjacency, 5), std::vector<int>{7});
  EXPECT_EQ(SortedNeighbors(adjacency, 7), std::vector<int>{5});
}

// Light 2 has no line of its own, like 116 lights in the real input.
TEST(BuildAdjacencyListTest, CollectsWiresOfLightWithoutOwnLine) {
  const std::vector<Instruction> instructions{{.value = 1, .vertices = {2}},
                                              {.value = 3, .vertices = {2}}};
  const auto adjacency = BuildAdjacencyList(instructions);
  EXPECT_EQ(SortedNeighbors(adjacency, 2), (std::vector<int>{1, 3}));
}

// 4--9--2
// |  |  |
// 1--6--5
// |  |  |
// 3--8--7
TEST(BuildAdjacencyListTest, BuildsExampleGrid) {
  const auto adjacency = BuildAdjacencyList(ParseInstructions(kExample));
  ASSERT_EQ(adjacency.size(), 9);
  EXPECT_EQ(SortedNeighbors(adjacency, 4), (std::vector<int>{1, 9}));
  EXPECT_EQ(SortedNeighbors(adjacency, 9), (std::vector<int>{2, 4, 6}));
  EXPECT_EQ(SortedNeighbors(adjacency, 2), (std::vector<int>{5, 9}));
  EXPECT_EQ(SortedNeighbors(adjacency, 1), (std::vector<int>{3, 4, 6}));
  EXPECT_EQ(SortedNeighbors(adjacency, 6), (std::vector<int>{1, 5, 8, 9}));
  EXPECT_EQ(SortedNeighbors(adjacency, 5), (std::vector<int>{2, 6, 7}));
  EXPECT_EQ(SortedNeighbors(adjacency, 3), (std::vector<int>{1, 8}));
  EXPECT_EQ(SortedNeighbors(adjacency, 8), (std::vector<int>{3, 6, 7}));
  EXPECT_EQ(SortedNeighbors(adjacency, 7), (std::vector<int>{5, 8}));
}

TEST(BuildAdjacencyListTest, NoInstructionsGiveEmptyList) {
  EXPECT_TRUE(BuildAdjacencyList({}).empty());
}

// Run only these with: task test FILTER='^FindMiddleTest'

// A size x size grid numbered row by row from 1:
// 1--2--3
// |  |  |
// 4--5--6
// |  |  |
// 7--8--9
AdjacencyList GridAdjacency(int size) {
  AdjacencyList adjacency{};
  for (int row{0}; row < size; ++row) {
    for (int col{0}; col < size; ++col) {
      const int light{(row * size) + col + 1};
      auto& neighbors = adjacency[light];
      if (row > 0) neighbors.push_back(light - size);
      if (row < size - 1) neighbors.push_back(light + size);
      if (col > 0) neighbors.push_back(light - 1);
      if (col < size - 1) neighbors.push_back(light + 1);
    }
  }
  return adjacency;
}

TEST(FindMiddleTest, FindsMiddleOfExample) {
  EXPECT_EQ(FindMiddle(BuildAdjacencyList(ParseInstructions(kExample))), 6);
}

TEST(FindMiddleTest, FindsMiddleOfThreeByThreeGrid) {
  EXPECT_EQ(FindMiddle(GridAdjacency(3)), 5);
}

//  1-- 2-- 3-- 4-- 5
//  |   |   |   |   |
//  6-- 7-- 8-- 9--10
//  |   |   |   |   |
// 11--12--13--14--15
//  |   |   |   |   |
// 16--17--18--19--20
//  |   |   |   |   |
// 21--22--23--24--25
// Nine lights have four wires; the middle is two steps from the border.
TEST(FindMiddleTest, FindsMiddleOfFiveByFiveGrid) {
  EXPECT_EQ(FindMiddle(GridAdjacency(5)), 13);
}

// The real input is 41 x 41, so the middle is 20 steps from the border.
TEST(FindMiddleTest, FindsMiddleOfGridAsLargeAsRealInput) {
  EXPECT_EQ(FindMiddle(GridAdjacency(41)), 841);
}

//    1--1680----7
//    |    |     |
//   42--2026--999
//    |    |     |
//  300---12--1500
// IDs are not 1..n, so the middle cannot be computed from the number of lights.
TEST(FindMiddleTest, FindsMiddleWithSparseIds) {
  const AdjacencyList adjacency{
      {1, {1680, 42}},          {1680, {1, 7, 2026}},
      {7, {1680, 999}},         {42, {1, 2026, 300}},
      {2026, {1680, 42, 999, 12}}, {999, {7, 2026, 1500}},
      {300, {42, 12}},          {12, {300, 2026, 1500}},
      {1500, {999, 12}}};
  EXPECT_EQ(FindMiddle(adjacency), 2026);
}

}  // namespace
}  // namespace internal

namespace {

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
