#ifndef DAY06_SOLUTION_H_
#define DAY06_SOLUTION_H_

#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace aoc::day06 {

// Both parts take the whole puzzle input, exactly as it came in on stdin.
std::int64_t Part1(std::string_view input);
std::string Part2(std::string_view input);

namespace internal {

struct Instruction {
  int value;
  std::vector<int> vertices;
};

struct Point {
  int x;
  int y;
  friend constexpr bool operator==(Point, Point) = default;
  friend constexpr Point operator+(Point a, Point b) {
    return {.x = a.x + b.x, .y = a.y + b.y};
  }
  friend constexpr Point operator-(Point a, Point b) {
    return {.x = a.x - b.x, .y = a.y - b.y};
  }
  friend constexpr Point operator*(int factor, Point point) {
    return {.x = factor * point.x, .y = factor * point.y};
  }
  friend constexpr Point operator*(Point point, int factor) {
    return factor * point;
  }
  friend constexpr Point operator/(Point point, int divisor) {
    return {.x = point.x / divisor, .y = point.y / divisor};
  }
};

struct Anchor {
  int id;
  Point position;
};

struct CellOffset {
  int rows;
  int columns;
};

struct Cell {
  int row;
  int column;
  friend constexpr bool operator==(Cell, Cell) = default;
  friend constexpr CellOffset operator-(Cell a, Cell b) {
    return {.rows = a.row - b.row, .columns = a.column - b.column};
  }
};

struct Transform {
  Point origin;
  Point row_step;
  Point column_step;

  [[nodiscard]] constexpr Point operator()(Cell cell) const {
    return origin + (cell.row * row_step) + (cell.column * column_step);
  }
};

Instruction ParseInstruction(std::string_view raw_instruction);

using AdjacencyList = std::unordered_map<int, std::vector<int>>;

std::vector<Instruction> ParseInstructions(std::string_view input);

AdjacencyList BuildAdjacencyList(std::span<const Instruction> instructions);

int FindMiddle(const AdjacencyList& adjacency_list);

std::unordered_map<int, Cell> Unroll(const AdjacencyList& adjacency_list);

Transform FitTransform(std::span<const Anchor, 3> anchors,
                       const std::unordered_map<int, Cell>& cells);

Point Locate(const AdjacencyList& adjacency_list,
             std::span<const Anchor, 3> anchors, int id);

}  // namespace internal

}  // namespace aoc::day06

#endif  // DAY06_SOLUTION_H_
