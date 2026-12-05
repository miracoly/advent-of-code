#include "common/input.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <stdexcept>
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

TEST(SplitTest, SplitsOnDelimiter) {
  EXPECT_EQ(Split("1,2,3", ','), (Parts{"1", "2", "3"}));
}

TEST(SplitTest, KeepsEmptyParts) {
  EXPECT_EQ(Split("a,,b,", ','), (Parts{"a", "", "b", ""}));
}

TEST(SplitTest, WithoutDelimiterGivesWholeText) {
  EXPECT_EQ(Split("abc", ','), (Parts{"abc"}));
}

// Like Python's "".split(","): the empty text is one empty part.
TEST(SplitTest, EmptyTextGivesOneEmptyPart) {
  EXPECT_EQ(Split("", ','), (Parts{""}));
}

TEST(ParseIntTest, ParsesNumbers) {
  EXPECT_EQ(ParseInt("0"), 0);
  EXPECT_EQ(ParseInt("123"), 123);
  EXPECT_EQ(ParseInt("-42"), -42);
}

TEST(ParseIntTest, ReadsWholeInt64Range) {
  EXPECT_EQ(ParseInt("123456789012"), 123456789012);
  EXPECT_EQ(ParseInt("9223372036854775807"),
            std::numeric_limits<std::int64_t>::max());
  EXPECT_EQ(ParseInt("-9223372036854775808"),
            std::numeric_limits<std::int64_t>::min());
}

TEST(ParseIntTest, ThrowsOnTextThatIsNoNumber) {
  EXPECT_THROW(ParseInt(""), std::invalid_argument);
  EXPECT_THROW(ParseInt("abc"), std::invalid_argument);
  EXPECT_THROW(ParseInt("-"), std::invalid_argument);
}

// A leftover character usually means the caller cut the text wrong, e.g. kept
// the ']' of "[42]".
TEST(ParseIntTest, ThrowsOnCharactersAroundNumber) {
  EXPECT_THROW(ParseInt("42]"), std::invalid_argument);
  EXPECT_THROW(ParseInt("42\n"), std::invalid_argument);
  EXPECT_THROW(ParseInt(" 42"), std::invalid_argument);
  EXPECT_THROW(ParseInt("+42"), std::invalid_argument);
}

TEST(ParseIntTest, ThrowsOnNumberBeyondInt64) {
  EXPECT_THROW(ParseInt("9223372036854775808"), std::out_of_range);
  EXPECT_THROW(ParseInt("-9223372036854775809"), std::out_of_range);
}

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
