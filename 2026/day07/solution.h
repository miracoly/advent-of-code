#ifndef DAY07_SOLUTION_H_
#define DAY07_SOLUTION_H_

#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

namespace aoc::day07::internal {

struct Location {
  std::string name;

  auto operator<=>(const Location&) const = default;
};

struct Point {
  int x{};
  int y{};

  bool operator==(const Point&) const = default;

  friend Point operator+(Point a, Point b) {
    return {.x = a.x + b.x, .y = a.y + b.y};
  }
};

[[nodiscard]] std::string ToString(Point p);

struct Exact {
  Point at;
};

struct Relative {
  Location from;
  Point offset;
};

struct Between {
  Location a;
  Location b;
};

using Instruction = std::variant<Exact, Relative, Between>;

struct Description {
  Location target;
  Instruction instruction;
};

}  // namespace aoc::day07::internal

template <>
struct std::hash<aoc::day07::internal::Location> {
  std::size_t operator()(
      const aoc::day07::internal::Location& l) const noexcept {
    return std::hash<std::string>{}(l.name);
  }
};

namespace aoc::day07::internal {

using LocationMap = std::unordered_map<Location, std::vector<Instruction>>;

[[nodiscard]] Description ParseDescription(std::string_view line);

[[nodiscard]] LocationMap BuildLocationMap(
    std::span<const Description> descriptions);

[[nodiscard]] std::optional<Point> ResolveLocation(const LocationMap& locations,
                                                   const Location& target);

}  // namespace aoc::day07::internal

namespace aoc::day07 {

// Both parts take the whole puzzle input, exactly as it came in on stdin.
std::string Part1(std::string_view input);
std::string Part2(std::string_view input);

}  // namespace aoc::day07

#endif  // DAY07_SOLUTION_H_
