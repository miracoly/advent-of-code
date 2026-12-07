#ifndef DAY05_SOLUTION_H_
#define DAY05_SOLUTION_H_

#include <cstdint>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace aoc::day05 {

std::int64_t Part1(std::string_view input);
std::int64_t Part2(std::string_view input);

namespace internal {

struct AppendBtn {
  int value;
  bool operator==(const AppendBtn&) const = default;
};

struct MultiplyBtn {
  int value;
  bool operator==(const MultiplyBtn&) const = default;
};

struct DivideBtn {
  int value;
  bool operator==(const DivideBtn&) const = default;
};

struct ReplaceBtn {
  char from;
  char to;
  bool operator==(const ReplaceBtn&) const = default;
};

struct OctalBtn {
  bool operator==(const OctalBtn&) const = default;
};

struct BackspaceBtn {
  bool operator==(const BackspaceBtn&) const = default;
};

using Button = std::variant<AppendBtn, MultiplyBtn, DivideBtn, ReplaceBtn,
                            OctalBtn, BackspaceBtn>;

Button ParseButton(std::string_view raw_button);

std::vector<Button> ParseButtons(std::string_view input);

std::int64_t PressButton(std::int64_t current_value, const Button& button);

}  // namespace internal

}  // namespace aoc::day05

#endif  // DAY05_SOLUTION_H_
