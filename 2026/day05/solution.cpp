#include "day05/solution.h"

#include <algorithm>
#include <cstdint>
#include <format>
#include <ranges>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "common/input.h"

namespace aoc::day05 {

namespace internal {

Button ParseButton(std::string_view raw_button) {
  raw_button.remove_prefix(1);
  raw_button.remove_suffix(1);

  if (raw_button == "oct") return OctalBtn{};
  if (raw_button == "bksp") return BackspaceBtn{};
  if (raw_button.starts_with('*'))
    return MultiplyBtn{static_cast<int>(ParseInt(raw_button.substr(1)))};
  if (raw_button.starts_with('/'))
    return DivideBtn{static_cast<int>(ParseInt(raw_button.substr(1)))};
  if (const auto pos = raw_button.find("->"); pos != std::string_view::npos) {
    return ReplaceBtn{.from = raw_button.front(), .to = raw_button.back()};
  }
  return AppendBtn{static_cast<int>(ParseInt(raw_button))};
}

std::vector<Button> ParseButtons(std::string_view input) {
  if (input.ends_with('\n')) {
    input.remove_suffix(1);
  }
  if (input.empty()) return {};
  return Split(input, ' ') | std::views::transform(ParseButton) |
         std::ranges::to<std::vector>();
}

namespace {

struct ButtonPresser {
  std::int64_t value;

  std::int64_t operator()(const AppendBtn& button) const {
    return ParseInt(std::format("{}{}", std::to_string(value),
                                std::to_string(button.value)));
  }

  std::int64_t operator()(const MultiplyBtn& button) const {
    return value * button.value;
  }

  std::int64_t operator()(const DivideBtn& button) const {
    return value / button.value;
  }

  std::int64_t operator()(const ReplaceBtn& button) const {
    auto number = std::to_string(value);
    std::ranges::replace(number, button.from, button.to);
    return ParseInt(number);
  }

  std::int64_t operator()(const OctalBtn& /*button*/) const {
    return ParseInt(std::format("{:o}", value));
  }

  std::int64_t operator()(const BackspaceBtn& /*button*/) const {
    return value / 10 == 0 ? 0 : value / 10;
  }
};

}  // namespace

std::int64_t PressButton(std::int64_t current_value, const Button& button) {
  return std::visit(ButtonPresser{current_value}, button);
}

}  // namespace internal

std::int64_t Part1(std::string_view input) {
  (void)input;
  return 0;
}

std::int64_t Part2(std::string_view /*input*/) { return 0; }

}  // namespace aoc::day05
