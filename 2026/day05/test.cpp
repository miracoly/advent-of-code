#include <gtest/gtest.h>

#include <ostream>
#include <string_view>
#include <vector>

#include "day05/solution.h"

namespace aoc::day05 {

namespace internal {

// Without these, a failing ParseButtons test prints each button as raw bytes.
// They have to sit in the buttons' own namespace for GoogleTest to find them,
// and need external linkage: lookup through the arguments' namespace (ADL)
// does not see into an anonymous namespace.
// NOLINTBEGIN(misc-use-internal-linkage)
void PrintTo(const AppendBtn& b, std::ostream* os) {
  *os << '[' << b.value << ']';
}
void PrintTo(const MultiplyBtn& b, std::ostream* os) {
  *os << "[*" << b.value << ']';
}
void PrintTo(const DivideBtn& b, std::ostream* os) {
  *os << "[/" << b.value << ']';
}
void PrintTo(const ReplaceBtn& b, std::ostream* os) {
  *os << '[' << b.from << "->" << b.to << ']';
}
void PrintTo(const OctalBtn& /*b*/, std::ostream* os) { *os << "[oct]"; }
void PrintTo(const BackspaceBtn& /*b*/, std::ostream* os) { *os << "[bksp]"; }
// NOLINTEND(misc-use-internal-linkage)

namespace {

// Run only these with: task test FILTER='^ParseButtonTest'
// The brackets are part of the raw button, as Split(input, ' ') leaves them.

TEST(ParseButtonTest, ParsesAppend) {
  EXPECT_EQ(ParseButton("[9]"), Button{AppendBtn{9}});
  EXPECT_EQ(ParseButton("[123]"), Button{AppendBtn{123}});
}

TEST(ParseButtonTest, ParsesMultiply) {
  EXPECT_EQ(ParseButton("[*9]"), Button{MultiplyBtn{9}});
  EXPECT_EQ(ParseButton("[*11]"), Button{MultiplyBtn{11}});
}

TEST(ParseButtonTest, ParsesDivide) {
  EXPECT_EQ(ParseButton("[/2]"), Button{DivideBtn{2}});
  EXPECT_EQ(ParseButton("[/17]"), Button{DivideBtn{17}});
}

TEST(ParseButtonTest, ParsesReplace) {
  EXPECT_EQ(ParseButton("[1->9]"),
            (Button{ReplaceBtn{.from = '1', .to = '9'}}));
  EXPECT_EQ(ParseButton("[0->8]"),
            (Button{ReplaceBtn{.from = '0', .to = '8'}}));
  EXPECT_EQ(ParseButton("[1->5]"),
            (Button{ReplaceBtn{.from = '1', .to = '5'}}));
}

// Both start with a digit, so the first character alone cannot tell them
// apart.
TEST(ParseButtonTest, TellsAppendFromReplace) {
  EXPECT_EQ(ParseButton("[1]"), Button{AppendBtn{1}});
  EXPECT_EQ(ParseButton("[1->2]"),
            (Button{ReplaceBtn{.from = '1', .to = '2'}}));
}

TEST(ParseButtonTest, ParsesOctalAndBackspace) {
  EXPECT_EQ(ParseButton("[oct]"), Button{OctalBtn{}});
  EXPECT_EQ(ParseButton("[bksp]"), Button{BackspaceBtn{}});
}

// Which exception is up to you; it must not silently become some button.
TEST(ParseButtonTest, RejectsUnknownButton) {
  EXPECT_ANY_THROW(ParseButton("[x]"));
  EXPECT_ANY_THROW(ParseButton("[*]"));
}

// Run only these with: task test FILTER='^ParseButtonsTest'

TEST(ParseButtonsTest, ParsesEveryKindOfButton) {
  const std::vector<Button> expected{
      AppendBtn{9}, MultiplyBtn{9},
      DivideBtn{2}, ReplaceBtn{.from = '1', .to = '9'},
      OctalBtn{},   BackspaceBtn{}};
  EXPECT_EQ(ParseButtons("[9] [*9] [/2] [1->9] [oct] [bksp]\n"), expected);
}

TEST(ParseButtonsTest, ParsesMultiDigitNumbers) {
  const std::vector<Button> expected{AppendBtn{123}, MultiplyBtn{11},
                                     DivideBtn{7}};
  EXPECT_EQ(ParseButtons("[123] [*11] [/7]\n"), expected);
}

// A and B of [A->B] stay text: they are replaced digit by digit, and a number
// would lose leading zeros.
TEST(ParseButtonsTest, KeepsReplaceDigitsAsText) {
  const std::vector<Button> expected{ReplaceBtn{.from = '0', .to = '8'},
                                     ReplaceBtn{.from = '1', .to = '3'}};
  EXPECT_EQ(ParseButtons("[0->8] [1->3]\n"), expected);
}

TEST(ParseButtonsTest, KeepsOrderOfRepeatedButtons) {
  const std::vector<Button> expected{BackspaceBtn{}, AppendBtn{1},
                                     BackspaceBtn{}, OctalBtn{}};
  EXPECT_EQ(ParseButtons("[bksp] [1] [bksp] [oct]\n"), expected);
}

TEST(ParseButtonsTest, AcceptsMissingTrailingNewline) {
  const std::vector<Button> expected{OctalBtn{}};
  EXPECT_EQ(ParseButtons("[oct]"), expected);
}

TEST(ParseButtonsTest, ReturnsNothingForEmptyInput) {
  EXPECT_TRUE(ParseButtons("").empty());
  EXPECT_TRUE(ParseButtons("\n").empty());
}

// Run only these with: task test FILTER='^PressButtonTest'
// The values come from the button descriptions in the puzzle.

TEST(PressButtonTest, AppendsDigits) {
  EXPECT_EQ(PressButton(3, AppendBtn{3}), 33);
  EXPECT_EQ(PressButton(12, AppendBtn{345}), 12345);
}

TEST(PressButtonTest, AppendReplacesZero) {
  EXPECT_EQ(PressButton(0, AppendBtn{3}), 3);
}

TEST(PressButtonTest, Multiplies) {
  EXPECT_EQ(PressButton(123, MultiplyBtn{11}), 1353);
  EXPECT_EQ(PressButton(0, MultiplyBtn{11}), 0);
}

TEST(PressButtonTest, DividesRoundingDown) {
  EXPECT_EQ(PressButton(118, DivideBtn{7}), 16);
  EXPECT_EQ(PressButton(16, DivideBtn{7}), 2);
}

TEST(PressButtonTest, ReplacesEveryOccurrence) {
  EXPECT_EQ(PressButton(101, (ReplaceBtn{.from = '1', .to = '8'})), 808);
}

TEST(PressButtonTest, ReplacesZeroOnScreen) {
  EXPECT_EQ(PressButton(0, (ReplaceBtn{.from = '0', .to = '8'})), 8);
}

TEST(PressButtonTest, ReplaceWithoutOccurrenceKeepsValue) {
  EXPECT_EQ(PressButton(123, (ReplaceBtn{.from = '9', .to = '1'})), 123);
}

TEST(PressButtonTest, ConvertsToOctalDigits) {
  EXPECT_EQ(PressButton(123, OctalBtn{}), 173);
  EXPECT_EQ(PressButton(173, OctalBtn{}), 255);
  EXPECT_EQ(PressButton(9, OctalBtn{}), 11);
  EXPECT_EQ(PressButton(0, OctalBtn{}), 0);
}

TEST(PressButtonTest, BackspaceRemovesLastDigit) {
  EXPECT_EQ(PressButton(26, BackspaceBtn{}), 2);
}

// One digit left becomes 0, and 0 stays 0.
TEST(PressButtonTest, BackspaceEndsAtZero) {
  EXPECT_EQ(PressButton(2, BackspaceBtn{}), 0);
  EXPECT_EQ(PressButton(0, BackspaceBtn{}), 0);
}

}  // namespace
}  // namespace internal

namespace {

// The buttons from the puzzle description, assumed to arrive on one line with
// a final newline. Adjust once the real input.txt shows its format.
constexpr std::string_view kExample = "[9] [*9] [/2] [1->9] [oct] [bksp]\n";

// 0 1 2 4 5 8 9 11 13 36 40 49 81 89 99 119 121 143 729 819 891 999
TEST(Day05Test, Part1SolvesExample) { EXPECT_EQ(Part1(kExample), 4268); }

// The tests below are not from the puzzle. Each uses one or two buttons, so
// the reachable numbers can be listed by hand; they are in the comments.

// 0 3 33 333: appending to 0 replaces it.
TEST(Day05Test, Part1AppendsDigits) { EXPECT_EQ(Part1("[3]\n"), 369); }

// 0: neither multiplying nor deleting a digit moves the screen away from 0.
TEST(Day05Test, Part1StaysAtZeroWithoutAppendButton) {
  EXPECT_EQ(Part1("[*11] [bksp]\n"), 0);
}

// 0 8: the 0 on the screen counts as a digit that can be replaced.
TEST(Day05Test, Part1ReplacesInitialZero) { EXPECT_EQ(Part1("[0->8]\n"), 8); }

// 0 101 808 101101 808101 808808 101101101: every 1 is replaced, not only the
// first one.
TEST(Day05Test, Part1ReplacesEveryOccurrence) {
  EXPECT_EQ(Part1("[101] [1->8]\n"), 102820020);
}

// 0 2 16 118 16118 16874 118118 118118118: division rounds down.
TEST(Day05Test, Part1DividesRoundingDown) {
  EXPECT_EQ(Part1("[118] [/7]\n"), 118269364);
}

// 0 9 11 13 99 119 143 999: 9 is 11 in octal, 11 is 13 and 99 is 143.
TEST(Day05Test, Part1ConvertsToOctalDigits) {
  EXPECT_EQ(Part1("[9] [oct]\n"), 1393);
}

// 0 2 26 226 262 2626 262626: 262 reaches 26 again, which counts once.
TEST(Day05Test, Part1CountsEachNumberOnce) {
  EXPECT_EQ(Part1("[26] [bksp]\n"), 265768);
}

// Part 2 presses until nothing new appears, but a button that would show more
// than four digits does nothing. Most tests below use buttons from input.txt
// and sit right at that limit; the reachable numbers are in the comments.

TEST(Day05Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), 35332647); }

// 0 3 33 333 3333: 33333 has five digits, so pressing [3] on 3333 does nothing.
TEST(Day05Test, Part2AppendsUpToFourDigits) {
  EXPECT_EQ(Part2("[3]\n"), 3702);
}

// 0 1111 9999: 9999 still fits, it is the largest number the screen shows.
TEST(Day05Test, Part2AllowsExactlyFourDigits) {
  EXPECT_EQ(Part2("[1111] [*9]\n"), 11110);
}

// 0 1999 9995 with [*5]; 2000 * 5 = 10000 has five digits and does nothing.
TEST(Day05Test, Part2BlocksMultiplyBeyondFourDigits) {
  EXPECT_EQ(Part2("[1999] [*5]\n"), 11994);
  EXPECT_EQ(Part2("[2000] [*5]\n"), 2000);
}

// 0 4095 7777: 4095 is 7777 in octal, but 4096 is 10000, and 7777 is 17141.
TEST(Day05Test, Part2BlocksOctalBeyondFourDigits) {
  EXPECT_EQ(Part2("[4095] [oct]\n"), 11872);
  EXPECT_EQ(Part2("[4096] [oct]\n"), 4096);
}

// 0 2 22 26 222 226 262 2226 2626: [bksp] leads back to numbers already seen,
// so the search must stop once a round adds nothing new.
TEST(Day05Test, Part2StopsWhenNothingNewAppears) {
  EXPECT_EQ(Part2("[26] [bksp]\n"), 5612);
}

// 0 2 10 22 50 102 110 222 250 502 510 550 1022 1102 1110 1250 2222 2502 2510
// 2550 2750 5022 5102 5110 5502 5510 5550 6250: needs more than three presses,
// and both buttons hit the limit along the way.
TEST(Day05Test, Part2CombinesAppendAndMultiply) {
  EXPECT_EQ(Part2("[2] [*5]\n"), 57394);
}

// 49 numbers, 0 9 11 13 15 17 21 ... up to 6757: replacing keeps the number of
// digits, octal adds digits until the next one would be the fifth.
TEST(Day05Test, Part2CombinesReplaceAndOctal) {
  EXPECT_EQ(Part2("[0->9] [oct]\n"), 78596);
}

}  // namespace
}  // namespace aoc::day05
