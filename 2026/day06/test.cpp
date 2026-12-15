#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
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

// 22--14---7--23---3
//  |   |   |   |   |
// 17--15--19---5--24
//  |   |   |   |   |
// 16---1---9---8--13
//  |   |   |   |   |
//  6--18---4--20--21
//  |   |   |   |   |
// 11--12--10--25---2
constexpr std::string_view kFiveByFive =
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
      {1, {1680, 42}},      {1680, {1, 7, 2026}},        {7, {1680, 999}},
      {42, {1, 2026, 300}}, {2026, {1680, 42, 999, 12}}, {999, {7, 2026, 1500}},
      {300, {42, 12}},      {12, {300, 2026, 1500}},     {1500, {999, 12}}};
  EXPECT_EQ(FindMiddle(adjacency), 2026);
}

// Run only these with: task test FILTER='^UnrollTest'
// Which corner lands on (0, 0) and which way the rows run is Unroll's choice,
// so the tests only check what holds for every choice.

std::pair<int, int> RowColumn(Cell cell) { return {cell.row, cell.column}; }

// Every light gets its own cell of the size x size square.
void ExpectFillsSquare(const std::unordered_map<int, Cell>& cells, int size) {
  ASSERT_EQ(cells.size(), static_cast<std::size_t>(size * size));
  std::set<std::pair<int, int>> taken;
  for (const auto& [light, cell] : cells) {
    SCOPED_TRACE(light);
    EXPECT_TRUE(cell.row >= 0 && cell.row < size && cell.column >= 0 &&
                cell.column < size);
    EXPECT_TRUE(taken.insert(RowColumn(cell)).second) << "cell taken twice";
  }
}

// Every wire joins two cells side by side.
void ExpectWiresJoinNeighbors(const AdjacencyList& adjacency,
                              const std::unordered_map<int, Cell>& cells) {
  for (const auto& [light, neighbors] : adjacency) {
    for (const int neighbor : neighbors) {
      const CellOffset step = cells.at(neighbor) - cells.at(light);
      EXPECT_EQ(std::abs(step.rows) + std::abs(step.columns), 1)
          << "wire " << light << "--" << neighbor;
    }
  }
}

void ExpectUnrolledGrid(const AdjacencyList& adjacency, int size) {
  const auto cells = Unroll(adjacency);
  ExpectFillsSquare(cells, size);
  ExpectWiresJoinNeighbors(adjacency, cells);
}

TEST(UnrollTest, UnrollsExample) {
  ExpectUnrolledGrid(BuildAdjacencyList(ParseInstructions(kExample)), 3);
}

// Lights 1, 2 and 3 are scattered and some lights have no line of their own.
TEST(UnrollTest, UnrollsFiveByFiveGrid) {
  ExpectUnrolledGrid(BuildAdjacencyList(ParseInstructions(kFiveByFive)), 5);
}

TEST(UnrollTest, UnrollsGridAsLargeAsRealInput) {
  ExpectUnrolledGrid(GridAdjacency(41), 41);
}

// However the grid is turned, the middle stays in the middle.
TEST(UnrollTest, PlacesMiddleInCenter) {
  EXPECT_EQ(
      RowColumn(Unroll(BuildAdjacencyList(ParseInstructions(kExample))).at(6)),
      std::pair(1, 1));
  EXPECT_EQ(
      RowColumn(
          Unroll(BuildAdjacencyList(ParseInstructions(kFiveByFive))).at(9)),
      std::pair(2, 2));
}

// However the grid is turned, the corners stay on the corners.
TEST(UnrollTest, PlacesCornersOnCorners) {
  const auto cells = Unroll(BuildAdjacencyList(ParseInstructions(kExample)));
  const std::set<std::pair<int, int>> corners{
      RowColumn(cells.at(4)), RowColumn(cells.at(2)), RowColumn(cells.at(3)),
      RowColumn(cells.at(7))};
  EXPECT_EQ(corners,
            (std::set<std::pair<int, int>>{{0, 0}, {0, 2}, {2, 0}, {2, 2}}));
}

// gtest cannot print Point, so the tests compare it as an (x, y) pair.
std::pair<int, int> XY(Point point) { return {point.x, point.y}; }

// The anchors from the puzzle text for its example.
constexpr std::array<Anchor, 3> kExampleAnchors{
    {{.id = 1, .position = {.x = 11, .y = 20}},
     {.id = 2, .position = {.x = 10, .y = 22}},
     {.id = 3, .position = {.x = 12, .y = 20}}}};

// Run only these with: task test FILTER='^FitTransformTest'
// The cells are given by hand here, so these tests do not depend on Unroll.

void ExpectTransform(const Transform& actual, const Transform& expected) {
  EXPECT_EQ(XY(actual.origin), XY(expected.origin)) << "origin";
  EXPECT_EQ(XY(actual.row_step), XY(expected.row_step)) << "row_step";
  EXPECT_EQ(XY(actual.column_step), XY(expected.column_step))
      << "column_step";
}

// Cells and table agree: the sheet is the table.
TEST(FitTransformTest, FitsIdentity) {
  const std::unordered_map<int, Cell> cells{
      {1, {.row = 0, .column = 0}},
      {2, {.row = 0, .column = 1}},
      {3, {.row = 1, .column = 0}}};
  constexpr std::array<Anchor, 3> anchors{
      {{.id = 1, .position = {.x = 0, .y = 0}},
       {.id = 2, .position = {.x = 0, .y = 1}},
       {.id = 3, .position = {.x = 1, .y = 0}}}};
  ExpectTransform(FitTransform(anchors, cells),
                  {.origin = {.x = 0, .y = 0},
                   .row_step = {.x = 1, .y = 0},
                   .column_step = {.x = 0, .y = 1}});
}

// The cells of lights 1, 2 and 3 in the drawing above kExample. Anchors 1 and
// 3 share a column, so the base anchor alone fixes no step.
TEST(FitTransformTest, FitsPuzzleExample) {
  const std::unordered_map<int, Cell> cells{
      {1, {.row = 1, .column = 0}},
      {2, {.row = 0, .column = 2}},
      {3, {.row = 2, .column = 0}}};
  ExpectTransform(FitTransform(kExampleAnchors, cells),
                  {.origin = {.x = 10, .y = 20},
                   .row_step = {.x = 1, .y = 0},
                   .column_step = {.x = 0, .y = 1}});
}

// Rotated, two apart and away from (0, 0): x = 100 - 2 * column,
// y = 50 + 2 * row. No two anchors share a row or a column.
constexpr Transform kRotated{.origin = {.x = 100, .y = 50},
                             .row_step = {.x = 0, .y = 2},
                             .column_step = {.x = -2, .y = 0}};

const std::unordered_map<int, Cell>& RotatedCells() {
  static const std::unordered_map<int, Cell> kCells{
      {1, {.row = 2, .column = 1}},
      {2, {.row = 4, .column = 4}},
      {3, {.row = 0, .column = 4}},
      {4, {.row = 3, .column = 0}}};
  return kCells;
}

TEST(FitTransformTest, FitsRotatedSpreadOutGrid) {
  constexpr std::array<Anchor, 3> anchors{
      {{.id = 1, .position = {.x = 98, .y = 54}},
       {.id = 2, .position = {.x = 92, .y = 58}},
       {.id = 3, .position = {.x = 92, .y = 50}}}};
  ExpectTransform(FitTransform(anchors, RotatedCells()), kRotated);
}

// The first anchor serves as base; any other order must give the same result.
TEST(FitTransformTest, DoesNotDependOnAnchorOrder) {
  constexpr std::array<Anchor, 3> anchors{
      {{.id = 3, .position = {.x = 92, .y = 50}},
       {.id = 2, .position = {.x = 92, .y = 58}},
       {.id = 1, .position = {.x = 98, .y = 54}}}};
  ExpectTransform(FitTransform(anchors, RotatedCells()), kRotated);
}

// Light 4 is no anchor, so only the fitted transform knows where it lies.
TEST(FitTransformTest, MapsLightThatIsNoAnchor) {
  constexpr std::array<Anchor, 3> anchors{
      {{.id = 1, .position = {.x = 98, .y = 54}},
       {.id = 2, .position = {.x = 92, .y = 58}},
       {.id = 3, .position = {.x = 92, .y = 50}}}};
  const Transform transform = FitTransform(anchors, RotatedCells());
  EXPECT_EQ(XY(transform(RotatedCells().at(4))), std::pair(100, 56));
}

// Run only these with: task test FILTER='^LocateTest'

TEST(LocateTest, LocatesLightFromPuzzleExample) {
  const auto adjacency = BuildAdjacencyList(ParseInstructions(kExample));
  EXPECT_EQ(XY(Locate(adjacency, kExampleAnchors, 7)), std::pair(12, 22));
}

// With these anchors every light lands at x = 10 + row, y = 20 + column of the
// drawing above kExample.
TEST(LocateTest, LocatesEveryLightOfExample) {
  const auto adjacency = BuildAdjacencyList(ParseInstructions(kExample));
  const std::vector<std::pair<int, std::pair<int, int>>> expected{
      {4, {10, 20}}, {9, {10, 21}}, {2, {10, 22}}, {1, {11, 20}}, {6, {11, 21}},
      {5, {11, 22}}, {3, {12, 20}}, {8, {12, 21}}, {7, {12, 22}}};
  for (const auto& [light, position] : expected) {
    SCOPED_TRACE(light);
    EXPECT_EQ(XY(Locate(adjacency, kExampleAnchors, light)), position);
  }
}

// The grid can lie in any of 8 ways: 4 rotations, each mirrored or not. Which
// corner Locate starts from is its own choice, so only the anchors may decide.
// Neighbours are 2 apart here, so a step of 1 cannot be assumed either.
TEST(LocateTest, LocatesLightInEveryOrientation) {
  struct Orientation {
    Point column_step;
    Point row_step;
  };
  constexpr std::array<Orientation, 8> orientations{{
      {.column_step = {.x = 2, .y = 0}, .row_step = {.x = 0, .y = 2}},
      {.column_step = {.x = 0, .y = 2}, .row_step = {.x = -2, .y = 0}},
      {.column_step = {.x = -2, .y = 0}, .row_step = {.x = 0, .y = -2}},
      {.column_step = {.x = 0, .y = -2}, .row_step = {.x = 2, .y = 0}},
      {.column_step = {.x = 2, .y = 0}, .row_step = {.x = 0, .y = -2}},
      {.column_step = {.x = 0, .y = 2}, .row_step = {.x = 2, .y = 0}},
      {.column_step = {.x = -2, .y = 0}, .row_step = {.x = 0, .y = 2}},
      {.column_step = {.x = 0, .y = -2}, .row_step = {.x = -2, .y = 0}},
  }};
  const auto adjacency = BuildAdjacencyList(ParseInstructions(kExample));

  for (std::size_t i{0}; i < orientations.size(); ++i) {
    SCOPED_TRACE(i);
    const auto& [column_step, row_step] = orientations[i];
    // Row and column of a light in the drawing above kExample.
    const auto place = [&](int row, int column) {
      return Point{.x = 100 + (column * column_step.x) + (row * row_step.x),
                   .y = 100 + (column * column_step.y) + (row * row_step.y)};
    };
    const std::array<Anchor, 3> anchors{{{.id = 1, .position = place(1, 0)},
                                         {.id = 2, .position = place(0, 2)},
                                         {.id = 3, .position = place(2, 0)}}};
    EXPECT_EQ(XY(Locate(adjacency, anchors, 7)), XY(place(2, 2)));
  }
}

// Lights 1, 2 and 3 are scattered here (1 at row 2, column 1; 2 at row 4,
// column 4; 3 at row 0, column 4), so neither the step from 1 to 2 nor the one
// from 1 to 3 is a straight line. Anchors put each light at x = 50 + row,
// y = 30 - column.
TEST(LocateTest, LocatesLightWhenAnchorsAreScattered) {
  const auto adjacency = BuildAdjacencyList(ParseInstructions(kFiveByFive));
  constexpr std::array<Anchor, 3> anchors{
      {{.id = 1, .position = {.x = 52, .y = 29}},
       {.id = 2, .position = {.x = 54, .y = 26}},
       {.id = 3, .position = {.x = 50, .y = 26}}}};
  EXPECT_EQ(XY(Locate(adjacency, anchors, 11)), std::pair(54, 30));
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

// The grid is drawn above kFiveByFive. Nine lights have four wires here, so
// "the light with four wires" is not enough; only 9 is the same distance from
// every corner. The line for light 4 lists four lights, the most any line in
// the real input does.
TEST(Day06Test, Part1FindsMiddleOfLargerGrid) {
  EXPECT_EQ(Part1(kFiveByFive), 9);
}

// The example uses other anchors than the real input, so Part2, which always
// uses the real ones (1 at 47,30; 2 at 29,59; 3 at 56,35), needs a grid made
// to fit them. This one is 31 x 31 with the lights numbered 100, 101, ... row
// by row, except for:
//   1 at row 18, column  0
//   2 at row  0, column 29
//   3 at row 27, column  5
//   2026 at row 30, column 30
// The anchors then put every light at x = 29 + row, y = 30 + column.
constexpr int kRealAnchorsGridSize{31};

int RealAnchorsGridId(int row, int column) {
  struct Placed {
    int row;
    int column;
    int id;
  };
  constexpr std::array<Placed, 4> placed{
      {{.row = 18, .column = 0, .id = 1},
       {.row = 0, .column = 29, .id = 2},
       {.row = 27, .column = 5, .id = 3},
       {.row = 30, .column = 30, .id = 2026}}};
  const auto* const it = std::ranges::find_if(placed, [&](const Placed& light) {
    return light.row == row && light.column == column;
  });
  return it != placed.end() ? it->id
                            : 100 + (row * kRealAnchorsGridSize) + column;
}

// Each light lists its right and lower neighbour, so every wire is listed once
// and the bottom-right corner has no line of its own.
std::string RealAnchorsGrid() {
  constexpr int last{kRealAnchorsGridSize - 1};
  std::string input;
  for (int row{0}; row <= last; ++row) {
    for (int column{0}; column <= last; ++column) {
      const int id{RealAnchorsGridId(row, column)};
      if (column < last && row < last) {
        input +=
            std::format("{}-{},{}\n", id, RealAnchorsGridId(row, column + 1),
                        RealAnchorsGridId(row + 1, column));
      } else if (column < last) {
        input += std::format("{}-{}\n", id, RealAnchorsGridId(row, column + 1));
      } else if (row < last) {
        input += std::format("{}-{}\n", id, RealAnchorsGridId(row + 1, column));
      }
    }
  }
  return input;
}

TEST(Day06Test, Part2LocatesLight2026WithRealAnchors) {
  EXPECT_EQ(Part2(RealAnchorsGrid()), "59,60");
}

}  // namespace
}  // namespace aoc::day06
