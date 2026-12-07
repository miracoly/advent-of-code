#include "day05/solution.h"

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string_view>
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
    return ReplaceBtn{.from = std::string{raw_button.substr(0, pos)},
                      .to = std::string{raw_button.substr(pos + 2)}};
  }
  return AppendBtn{static_cast<int>(ParseInt(raw_button))};
}

std::vector<Button> ParseButtons(std::string_view input) {
  const auto raw_buttons = Split(input, ' ');
  return {};
}

}  // namespace internal

std::int64_t Part1(std::string_view input) {
  (void)input;
  return 0;
}

std::int64_t Part2(std::string_view /*input*/) { return 0; }

}  // namespace aoc::day05
