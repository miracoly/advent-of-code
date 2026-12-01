#include "common/input.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <string_view>
#include <vector>

namespace aoc {
namespace {

using Parts = std::vector<std::string_view>;
using Ints = std::vector<std::int64_t>;

TEST(SplitLinesTest, SplitsOnNewlines) {
  EXPECT_EQ(SplitLines("abc\ndef\n"), (Parts{"abc", "def"}));
}

TEST(SplitLinesTest, KeepsEmptyLinesInBetween) {
  EXPECT_EQ(SplitLines("a\n\nb\n"), (Parts{"a", "", "b"}));
}

TEST(SplitLinesTest, ReadsLastLineWithoutNewline) {
  EXPECT_EQ(SplitLines("a\nb"), (Parts{"a", "b"}));
}

TEST(SplitLinesTest, EmptyInputGivesNoLines) {
  EXPECT_EQ(SplitLines(""), Parts{});
}

// TEST(SplitTest, SplitsOnDelimiter) {
//   EXPECT_EQ(Split("1,2,3", ','), (Parts{"1", "2", "3"}));
// }
//
// TEST(SplitTest, KeepsEmptyParts) {
//   EXPECT_EQ(Split("a,,b,", ','), (Parts{"a", "", "b", ""}));
// }
//
// TEST(SplitTest, WithoutDelimiterGivesWholeText) {
//   EXPECT_EQ(Split("abc", ','), (Parts{"abc"}));
// }
//
// TEST(ParseIntsTest, FindsAllNumbers) {
//   EXPECT_EQ(ParseInts("Game 12: 3 red, 45 blue"), (Ints{12, 3, 45}));
// }
//
// TEST(ParseIntsTest, ReadsNegativeNumbers) {
//   EXPECT_EQ(ParseInts("x=-3, y=7"), (Ints{-3, 7}));
// }
//
// TEST(ParseIntsTest, DashBetweenDigitsIsNotASign) {
//   EXPECT_EQ(ParseInts("3-5,10-12"), (Ints{3, 5, 10, 12}));
// }
//
// TEST(ParseIntsTest, ReadsNumbersBeyondInt32) {
//   EXPECT_EQ(ParseInts("123456789012"), (Ints{123456789012}));
// }
//
// TEST(ParseIntsTest, TextWithoutDigitsGivesNothing) {
//   EXPECT_EQ(ParseInts("no numbers - here"), Ints{});
// }

}  // namespace
}  // namespace aoc
