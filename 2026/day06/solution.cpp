#include "day06/solution.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <format>
#include <iterator>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "common/input.h"

namespace aoc::day06 {

namespace internal {

namespace {

auto IsBorder(const AdjacencyList& adjacency_list) {
  return [&adjacency_list](int id) { return adjacency_list.at(id).size() < 4; };
}
auto IsBorder(const AdjacencyList&& adjacency_list) = delete;

auto IsCorner(const AdjacencyList& adjacency_list) {
  return
      [&adjacency_list](int id) { return adjacency_list.at(id).size() == 2; };
}
auto IsCorner(const AdjacencyList&& adjacency_list) = delete;

}  // namespace

Instruction ParseInstruction(std::string_view raw_instruction) {
  const auto pos_dash = raw_instruction.find('-');
  return {
      .value = static_cast<int>(ParseInt(raw_instruction.substr(0, pos_dash))),
      .vertices = Split(raw_instruction.substr(pos_dash + 1), ',') |
                  std::views::transform(ParseInt) |
                  std::ranges::to<std::vector<int>>()};
}

std::vector<Instruction> ParseInstructions(std::string_view input) {
  return SplitLines(input) | std::views::transform(ParseInstruction) |
         std::ranges::to<std::vector>();
}

AdjacencyList BuildAdjacencyList(std::span<const Instruction> instructions) {
  AdjacencyList adjacency_list{};

  for (const auto& instruction : instructions) {
    adjacency_list[instruction.value].append_range(instruction.vertices);
    for (const auto vertex : instruction.vertices) {
      adjacency_list[vertex].push_back(instruction.value);
    }
  }

  return adjacency_list;
}

int FindMiddle(const AdjacencyList& adjacency_list) {
  const auto& al = adjacency_list;

  std::unordered_set<int> current_ring;
  current_ring.insert_range(al | std::views::keys |
                            std::views::filter(IsBorder(adjacency_list)));

  std::unordered_set<int> visited(current_ring);
  const auto neighbors_of = [&al](int id) -> decltype(auto) {
    return al.at(id);
  };

  while (current_ring.size() > 1) {
    std::unordered_set<int> next_ring;

    auto all_neighbors =
        current_ring | std::views::transform(neighbors_of) | std::views::join;

    for (const int neighbor : all_neighbors) {
      if (visited.insert(neighbor).second) {
        next_ring.insert(neighbor);
      }
    }

    current_ring = std::move(next_ring);
  }

  return *current_ring.begin();
}

std::unordered_map<int, Cell> Unroll(const AdjacencyList& adjacency_list) {
  std::unordered_map<int, Cell> cells;
  cells.reserve(adjacency_list.size());

  const auto is_corner = IsCorner(adjacency_list);
  const auto is_border = IsBorder(adjacency_list);

  const auto corner_it = std::ranges::find_if(
      adjacency_list, is_corner, &AdjacencyList::value_type::first);
  cells[corner_it->first] = Cell{.row = 0, .column = 0};
  auto first_row = std::vector<int>{corner_it->first};

  int current{corner_it->second[0]};
  while (true) {
    cells[current] =
        Cell{.row = 0, .column = static_cast<int>(first_row.size())};
    first_row.push_back(current);
    if (is_corner(current)) break;
    current =
        *std::ranges::find_if(adjacency_list.at(current), [&](int neighbor) {
          return !cells.contains(neighbor) && is_border(neighbor);
        });
  }

  const auto size = std::ssize(first_row);
  auto previous = std::move(first_row);
  for (int row{1}; row < size; ++row) {
    std::vector<int> next;
    next.reserve(previous.size());
    for (const auto [column, above_id] : std::views::enumerate(previous)) {
      const auto below_id = *std::ranges::find_if(
          adjacency_list.at(above_id),
          [&](int neighbor) { return !cells.contains(neighbor); });
      cells[below_id] = Cell{.row = row, .column = static_cast<int>(column)};
      next.push_back(below_id);
    }
    previous = std::move(next);
  }
  return cells;
}

Transform FitTransform(std::span<const Anchor, 3> anchors,
                       const std::unordered_map<int, Cell>& cells) {
  const auto& base = anchors[0];
  const auto& base_cell = cells.at(base.id);

  const auto cell_diff_1 = cells.at(anchors[1].id) - base_cell;
  const auto cell_diff_2 = cells.at(anchors[2].id) - base_cell;
  const auto point_diff_1 = anchors[1].position - base.position;
  const auto point_diff_2 = anchors[2].position - base.position;

  const auto diff = (cell_diff_1.rows * cell_diff_2.columns) -
                    (cell_diff_2.rows * cell_diff_1.columns);
  const auto row_step = ((cell_diff_2.columns * point_diff_1) -
                         (cell_diff_1.columns * point_diff_2)) /
                        diff;
  const auto column_step =
      ((cell_diff_1.rows * point_diff_2) - (cell_diff_2.rows * point_diff_1)) /
      diff;
  const auto origin = base.position - (base_cell.row * row_step) -
                      (base_cell.column * column_step);
  return Transform{
      .origin = origin, .row_step = row_step, .column_step = column_step};
}

Point Locate(const AdjacencyList& adjacency_list,
             std::span<const Anchor, 3> anchors, int id) {
  const auto cells = Unroll(adjacency_list);
  const auto transform = FitTransform(anchors, cells);
  return transform(cells.at(id));
}

namespace {

constexpr std::array kAnchors{
    Anchor{
        .id = 1,
        .position = Point{.x = 47, .y = 30},
    },
    Anchor{
        .id = 2,
        .position = Point{.x = 29, .y = 59},
    },
    Anchor{
        .id = 3,
        .position = Point{.x = 56, .y = 35},
    },
};

constexpr int kTarget = 2026;

}  // namespace

}  // namespace internal

std::int64_t Part1(std::string_view input) {
  using namespace internal;  // NOLINT
  return FindMiddle(BuildAdjacencyList(ParseInstructions(input)));
}

std::string Part2(std::string_view input) {
  using namespace internal;  // NOLINT
  const auto adjacency_list = BuildAdjacencyList(ParseInstructions(input));
  const auto point = Locate(adjacency_list, kAnchors, kTarget);
  return std::format("{},{}", point.x, point.y);
}

}  // namespace aoc::day06
