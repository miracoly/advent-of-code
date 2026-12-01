#include <gtest/gtest.h>

#include <string_view>

#include "day01/solution.h"

namespace aoc::day01 {
namespace {

constexpr std::string_view kExample = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

TEST(Day01Test, Part1SolvesExample) { EXPECT_EQ(Part1(kExample), 186276); }

// Replace 0 with the example answer once part 2 is unlocked.
TEST(Day01Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), 0); }

}  // namespace
}  // namespace aoc::day01
