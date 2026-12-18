#include "day07/solution.h"

#include <cassert>
#include <format>
#include <numeric>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include "common/input.h"

namespace aoc::day07 {

namespace internal {

namespace {

Exact ParseExact(std::span<const std::string_view> words) {
  const auto coords = Split(words[3], ',');
  const auto point = Point{
      .x = static_cast<int>(ParseInt(coords[0])),
      .y = static_cast<int>(ParseInt(coords[1])),
  };
  return Exact{.at = point};
}

int ParseOffset(std::string_view text) {
  if (text.starts_with('+')) {
    text.remove_prefix(1);
  }
  return static_cast<int>(ParseInt(text));
}

Relative ParseRelative(std::span<const std::string_view> words) {
  const auto coords = Split(words[2], ',');
  const auto offset = Point{
      .x = ParseOffset(coords[0]),
      .y = ParseOffset(coords[1]),
  };
  auto from = Location{.name = std::string{words[4]}};
  return Relative{.from = std::move(from), .offset = offset};
}

Between ParseBetween(std::span<const std::string_view> words) {
  return Between{.a = Location{.name = std::string{words[3]}},
                 .b = Location{.name = std::string{words[5]}}};
}

Instruction ParseInstruction(std::span<const std::string_view> words) {
  if (words[2] == "at") return ParseExact(words);
  if (words[2] == "between") return ParseBetween(words);
  return ParseRelative(words);
}

constexpr Point Midpoint(Point a, Point b) {
  assert((a.x + b.x) % 2 == 0 &&  // NOLINT(misc-static-assert)
         (a.y + b.y) % 2 == 0);
  return Point{.x = std::midpoint(a.x, b.x), .y = std::midpoint(a.y, b.y)};
}

}  // namespace

std::string ToString(Point p) { return std::format("{},{}", p.x, p.y); }

Description ParseDescription(std::string_view line) {
  const auto words = Split(line, ' ');
  auto target = Location{.name = std::string{words[0]}};
  auto instruction = ParseInstruction(words);

  return Description{.target = std::move(target),
                     .instruction = std::move(instruction)};
}

LocationMap BuildLocationMap(std::span<const Description> descriptions) {
  LocationMap location_map;
  for (const auto& description : descriptions) {
    location_map[description.target].push_back(description.instruction);
  }
  return location_map;
}

std::optional<Point> ResolveLocation(const LocationMap& locations,
                                     const Location& target) {
  std::unordered_map<Location, Point> known;
  std::unordered_set<Location> in_progress;
  const auto resolve = [&](this const auto& self,
                           const Location& name) -> std::optional<Point> {
    const auto it_location = locations.find(name);
    if (it_location == locations.end()) return {};
    if (const auto it_known = known.find(name); it_known != known.end())
      return it_known->second;
    if (in_progress.contains(name)) return {};
    in_progress.insert(name);

    for (const auto& instruction : it_location->second) {
      const auto point = std::visit(
          [&]<typename T>(const T& instr) -> std::optional<Point> {
            if constexpr (std::is_same_v<T, Exact>) {
              return instr.at;
            } else if constexpr (std::is_same_v<T, Relative>) {
              return self(instr.from).transform([&instr](const auto& l) {
                return l + instr.offset;
              });
            } else {
              const auto a = self(instr.a);
              const auto b = self(instr.b);
              if (!(a && b)) return {};
              return Midpoint(a.value(), b.value());
            }
          },
          instruction);
      if (point) {
        known.emplace(name, *point);
        in_progress.erase(name);
        return point;
      }
    }
    in_progress.erase(name);
    return {};
  };
  return resolve(target);
}

}  // namespace internal

std::string Part1(std::string_view input) {
  using namespace internal;  // NOLINT

  const auto descriptions = SplitLines(input) |
                            std::views::transform(internal::ParseDescription) |
                            std::ranges::to<std::vector<Description>>();
  const auto locations = BuildLocationMap(descriptions);
  return ToString(
      ResolveLocation(locations, Location{.name = "SHOVEL"}).value());
}

std::string Part2(std::string_view /*input*/) { return ""; }

}  // namespace aoc::day07
