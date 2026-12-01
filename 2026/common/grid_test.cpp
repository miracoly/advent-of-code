#include "common/grid.h"

#include <gtest/gtest.h>

namespace aoc {
namespace {

// TEST(GridTest, HasGivenSizeAndFill) {
//   const Grid<int> grid(3, 2, 7);
//   EXPECT_EQ(grid.width(), 3);
//   EXPECT_EQ(grid.height(), 2);
//   EXPECT_EQ(grid.At(0, 0), 7);
//   EXPECT_EQ(grid.At(2, 1), 7);
// }
//
// TEST(GridTest, DefaultFillIsValueInitialised) {
//   const Grid<int> grid(2, 2);
//   EXPECT_EQ(grid.At(1, 1), 0);
// }
//
// TEST(GridTest, AtWritesOnlyTheAddressedCell) {
//   Grid<int> grid(2, 2);
//   grid.At(1, 0) = 5;
//   EXPECT_EQ(grid.At(1, 0), 5);
//   EXPECT_EQ(grid.At(0, 1), 0);
// }
//
// TEST(GridTest, InBoundsAcceptsEveryCornerAndRejectsOutside) {
//   const Grid<char> grid(3, 2);
//   EXPECT_TRUE(grid.InBounds(0, 0));
//   EXPECT_TRUE(grid.InBounds(2, 0));
//   EXPECT_TRUE(grid.InBounds(0, 1));
//   EXPECT_TRUE(grid.InBounds(2, 1));
//   EXPECT_FALSE(grid.InBounds(3, 0));
//   EXPECT_FALSE(grid.InBounds(0, 2));
//   EXPECT_FALSE(grid.InBounds(-1, 0));
//   EXPECT_FALSE(grid.InBounds(0, -1));
// }
//
// TEST(ToCharGridTest, MapsLinesToRowsAndCharactersToColumns) {
//   const Grid<char> grid = ToCharGrid({"ab", "cd", "ef"});
//   EXPECT_EQ(grid.width(), 2);
//   EXPECT_EQ(grid.height(), 3);
//   EXPECT_EQ(grid.At(1, 0), 'b');
//   EXPECT_EQ(grid.At(0, 2), 'e');
// }

}  // namespace
}  // namespace aoc
