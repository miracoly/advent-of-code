#include <gtest/gtest.h>

#include <string_view>
#include <variant>
#include <vector>

#include "day07/solution.h"

namespace aoc::day07 {

namespace {

using internal::Between;
using internal::BuildLocationMap;
using internal::Description;
using internal::Exact;
using internal::Location;
using internal::LocationMap;
using internal::ParseDescription;
using internal::Relative;

constexpr std::string_view kExample =
    "A is at 10606,13707\n"
    "B is +17,-161 from A\n"
    "C is -91,+60 from D\n"
    "E is at 10379,13888\n"
    "G is +0,-0 from H\n"
    "SHOVEL is between F and C\n"
    "F is at 9960,13817\n"
    "D is between E and B\n";

TEST(ParseDescriptionTest, ParsesExactLocation) {
  const Description description = ParseDescription("A is at 10606,13707");

  EXPECT_EQ(description.target.name, "A");
  const auto* exact = std::get_if<Exact>(&description.instruction);
  ASSERT_NE(exact, nullptr);
  EXPECT_EQ(exact->at.x, 10606);
  EXPECT_EQ(exact->at.y, 13707);
}

TEST(ParseDescriptionTest, ParsesRelativeLocationWithPositiveAndNegative) {
  const Description description = ParseDescription("B is +17,-161 from A");

  EXPECT_EQ(description.target.name, "B");
  const auto* relative = std::get_if<Relative>(&description.instruction);
  ASSERT_NE(relative, nullptr);
  EXPECT_EQ(relative->from.name, "A");
  EXPECT_EQ(relative->offset.x, 17);
  EXPECT_EQ(relative->offset.y, -161);
}

TEST(ParseDescriptionTest, ParsesRelativeLocationWithNegativeAndPositive) {
  const Description description = ParseDescription("C is -91,+60 from D");

  EXPECT_EQ(description.target.name, "C");
  const auto* relative = std::get_if<Relative>(&description.instruction);
  ASSERT_NE(relative, nullptr);
  EXPECT_EQ(relative->from.name, "D");
  EXPECT_EQ(relative->offset.x, -91);
  EXPECT_EQ(relative->offset.y, 60);
}

TEST(ParseDescriptionTest, ParsesSignedZeroOffset) {
  const Description description = ParseDescription("G is +0,-0 from H");

  const auto* relative = std::get_if<Relative>(&description.instruction);
  ASSERT_NE(relative, nullptr);
  EXPECT_EQ(relative->offset.x, 0);
  EXPECT_EQ(relative->offset.y, 0);
}

TEST(ParseDescriptionTest, ParsesMultiLetterNames) {
  const Description description = ParseDescription("BP is +131,-198 from SWTV");

  EXPECT_EQ(description.target.name, "BP");
  const auto* relative = std::get_if<Relative>(&description.instruction);
  ASSERT_NE(relative, nullptr);
  EXPECT_EQ(relative->from.name, "SWTV");
  EXPECT_EQ(relative->offset.x, 131);
  EXPECT_EQ(relative->offset.y, -198);
}

TEST(ParseDescriptionTest, ParsesBetween) {
  const Description description = ParseDescription("SHOVEL is between F and C");

  EXPECT_EQ(description.target.name, "SHOVEL");
  const auto* between = std::get_if<Between>(&description.instruction);
  ASSERT_NE(between, nullptr);
  EXPECT_EQ(between->a.name, "F");
  EXPECT_EQ(between->b.name, "C");
}

// BP has three descriptions in the puzzle input, all leading to one point.
TEST(BuildLocationMapTest, GroupsDescriptionsOfOneTargetInOrder) {
  const std::vector<Description> descriptions{
      {.target = {.name = "BP"},
       .instruction =
           Relative{.from = {.name = "HJCDC"}, .offset = {.x = 79, .y = -268}}},
      {.target = {.name = "BP"},
       .instruction =
           Relative{.from = {.name = "KK"}, .offset = {.x = 79, .y = -268}}},
      {.target = {.name = "BP"},
       .instruction = Relative{.from = {.name = "SWTV"},
                               .offset = {.x = 131, .y = -198}}}};

  const LocationMap locations = BuildLocationMap(descriptions);

  ASSERT_TRUE(locations.contains(Location{.name = "BP"}));
  const auto& instructions = locations.at(Location{.name = "BP"});
  ASSERT_EQ(instructions.size(), 3);
  const auto* first = std::get_if<Relative>(&instructions.front());
  const auto* second = std::get_if<Relative>(&instructions[1]);
  const auto* third = std::get_if<Relative>(&instructions[2]);
  ASSERT_NE(first, nullptr);
  ASSERT_NE(second, nullptr);
  ASSERT_NE(third, nullptr);
  EXPECT_EQ(first->from.name, "HJCDC");
  EXPECT_EQ(second->from.name, "KK");
  EXPECT_EQ(third->from.name, "SWTV");
}

TEST(BuildLocationMapTest, KeepsSingleDescription) {
  const std::vector<Description> descriptions{
      {.target = {.name = "A"},
       .instruction = Exact{.at = {.x = 10606, .y = 13707}}}};

  const LocationMap locations = BuildLocationMap(descriptions);

  ASSERT_TRUE(locations.contains(Location{.name = "A"}));
  const auto& instructions = locations.at(Location{.name = "A"});
  ASSERT_EQ(instructions.size(), 1);
  const auto* exact = std::get_if<Exact>(&instructions.front());
  ASSERT_NE(exact, nullptr);
  EXPECT_EQ(exact->at.x, 10606);
  EXPECT_EQ(exact->at.y, 13707);
}

// Only targets become keys. H is referenced but never described, like in the
// example, so resolving it has to cope with a missing entry.
TEST(BuildLocationMapTest, HasOneKeyPerTarget) {
  const LocationMap locations = BuildLocationMap(
      std::vector<Description>{ParseDescription("A is at 10606,13707"),
                               ParseDescription("G is +0,-0 from H"),
                               ParseDescription("D is between E and B"),
                               ParseDescription("D is +3,+4 from A")});

  EXPECT_EQ(locations.size(), 3);
  EXPECT_TRUE(locations.contains(Location{.name = "A"}));
  EXPECT_TRUE(locations.contains(Location{.name = "G"}));
  EXPECT_TRUE(locations.contains(Location{.name = "D"}));
  EXPECT_FALSE(locations.contains(Location{.name = "H"}));
}

TEST(Day07Test, Part1SolvesExample) {
  EXPECT_EQ(Part1(kExample), "10185,13797");
}

// Replace "" with the answer the puzzle gives for the example.
TEST(Day07Test, Part2SolvesExample) { EXPECT_EQ(Part2(kExample), ""); }

}  // namespace

}  // namespace aoc::day07
