#include <gtest/gtest.h>

#include <string_view>

#include "day04/solution.h"

namespace aoc::day04 {
namespace {

// The barcode list from the puzzle description, with a final newline as the
// real input has.
constexpr std::string_view kExample =
    "rgbrgbrgbr\n"
    "?rv\n"
    "o??v???y\n"
    "??bg?v??\n"
    "??b?????\n"
    "???\n";

TEST(Day04Test, Part1SolvesExample) { EXPECT_EQ(Part1(kExample), 16); }

// Each barcode on its own line is the whole input, so Part1 returns the
// fewest instructions for that one barcode.

TEST(Day04Test, Part1RepeatsShortestPattern) {
  // rgb, the trailing gb is cut off.
  EXPECT_EQ(Part1("rgbrgbrgbr\n"), 3);
}

TEST(Day04Test, Part1FillsUnknownColorsFreely) {
  // vr, producing vrv.
  EXPECT_EQ(Part1("?rv\n"), 2);
}

// Not from the puzzle. Every position i % length must agree with all others,
// not only with the first chunk or with its direct neighbour.
TEST(Day04Test, Part1DetectsConflictsBehindUnknowns) {
  // With length 2, "gb" and "rb" each fit the unknown prefix "??", but g and
  // r collide. Length 3 collides too (g and b), so the answer is 4.
  EXPECT_EQ(Part1("??gbrb\n"), 4);
  // With length 1, r and b collide although the ? between them fits both.
  EXPECT_EQ(Part1("r?b\n"), 3);
}

TEST(Day04Test, Part1FindsShortestPatternAroundUnknowns) {
  // ovyvo, producing ovyvoovy.
  EXPECT_EQ(Part1("o??v???y\n"), 5);
  // bvbg, producing bvbgbvbg.
  EXPECT_EQ(Part1("??bg?v??\n"), 4);
}

TEST(Day04Test, Part1NeedsOneInstructionForSingleKnownColor) {
  // b, producing bbbbbbbb.
  EXPECT_EQ(Part1("??b?????\n"), 1);
}

TEST(Day04Test, Part1NeedsOneInstructionForIllegibleBarcode) {
  // Any single color, e.g. r producing rrr.
  EXPECT_EQ(Part1("???\n"), 1);
}

// The document from part 2. Without its newlines it is the single barcode
// rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r.
constexpr std::string_view kPart2Example =
    "rro??\n"
    "?g\n"
    "?g???\n"
    "??r?????\n"
    "??g?\n"
    "??\n"
    "yy?v?o\n"
    "???v\n"
    "b?g??\n"
    "?y??v?or\n"
    "????r?o\n"
    "??\n"
    "?????\n"
    "?r??v?r\n";

TEST(Day04Test, Part2SolvesExample) {
  // rrovbrgogryybvro, for example.
  EXPECT_EQ(Part2(kPart2Example), 16);
}

TEST(Day04Test, Part2TreatsJoinedLineLikeDocument) {
  EXPECT_EQ(Part2("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o"
                  "????????r??v?r\n"),
            16);
}

// The newline splits the pattern: per line it would be rg (2) plus brgb (3),
// but the joined barcode rgbrgb needs only rgb.
TEST(Day04Test, Part2JoinsLinesBeforeSearching) {
  EXPECT_EQ(Part2("rg\n"
                  "brgb\n"),
            3);
}

// Not from the puzzle: the example list from part 1 read as one barcode.
TEST(Day04Test, Part2SolvesPart1ExampleAsOneBarcode) {
  EXPECT_EQ(Part2(kExample), 29);
}

}  // namespace
}  // namespace aoc::day04
