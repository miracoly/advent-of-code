#include "day01/solution.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

#include "common/input.h"

namespace aoc::day01 {

namespace {

constexpr std::size_t kMaxNumber{1000};

constexpr std::vector<std::pair<int, std::int64_t>> Occurrences(
    std::span<const int, kMaxNumber> bucket) {
  std::vector<std::pair<int, std::int64_t>> occurrences;
  for (const auto [id, count] : std::views::enumerate(bucket)) {
    if (count > 0) {
      occurrences.emplace_back(count, id);
    }
  }
  return occurrences;
}

constexpr auto CountInBucket(std::string_view input) {
  std::array<int, kMaxNumber> bucket{};
  const auto lines{SplitLines(input)};
  for (auto line : lines) {
    std::size_t id{};
    const auto [ptr, ec] = std::from_chars(std::to_address(line.begin()),
                                           std::to_address(line.end()), id);
    if (ec != std::errc{} || ptr != std::to_address(line.end())) {
      throw std::invalid_argument("input contains non-numbers");
    }
    ++bucket[id];
  }
  return bucket;
}

}  // namespace

std::int64_t Part1(std::string_view input) {
  const std::array<int, kMaxNumber> bucket{CountInBucket(input)};
  auto occurrences{Occurrences(bucket)};
  std::ranges::partial_sort(occurrences, occurrences.begin() + 3,
                            std::ranges::greater{});
  std::int64_t result =
      occurrences[0].second * occurrences[1].second * occurrences[2].second;

  return result;
}

std::int64_t Part2(std::string_view input) {
  const std::array<int, kMaxNumber> bucket{CountInBucket(input)};
  auto occurrences{Occurrences(bucket)};
  std::ranges::partial_sort(occurrences, occurrences.begin() + 3,
                            std::ranges::less{});
  std::int64_t result =
      occurrences[0].second * occurrences[1].second * occurrences[2].second;

  return result;
}

}  // namespace aoc::day01
