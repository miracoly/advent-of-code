#include "common/grid.h"

#include <gtest/gtest.h>

namespace aoc {
namespace {

TEST(GridTest, HasGivenSizeAndFill) {
  const Grid grid(3, 2, 7);
  EXPECT_EQ(grid.width(), 3);
  EXPECT_EQ(grid.height(), 2);
  EXPECT_EQ(grid.At(0, 0), 7);
  EXPECT_EQ(grid.At(2, 1), 7);
}

TEST(GridTest, DefaultFillIsValueInitialised) {
  const Grid<int> grid(2, 2);  // NOSONAR
  EXPECT_EQ(grid.At(1, 1), 0);
}

TEST(GridTest, AtWritesOnlyTheAddressedCell) {
  Grid<int> grid(2, 2);  // NOSONAR

  grid.At(1, 0) = 5;
  EXPECT_EQ(grid.At(1, 0), 5);
  EXPECT_EQ(grid.At(0, 1), 0);
}

// 3 x 2 on purpose: on a square grid, swapping x and y would go unnoticed.
TEST(GridTest, SubscriptReadsSameCellAsAt) {
  Grid<int> grid(3, 2);  // NOSONAR
  for (int y{0}; y < grid.height(); ++y) {
    for (int x{0}; x < grid.width(); ++x) {
      grid.At(x, y) = (10 * y) + x;
    }
  }

  for (int y{0}; y < grid.height(); ++y) {
    for (int x{0}; x < grid.width(); ++x) {
      SCOPED_TRACE(testing::Message() << "x=" << x << " y=" << y);
      EXPECT_EQ((grid[x, y]), (10 * y) + x);
    }
  }
}

TEST(GridTest, SubscriptWritesOnlyTheAddressedCell) {
  Grid<int> grid(3, 2);  // NOSONAR
  grid[2, 0] = 5;
  EXPECT_EQ(grid.At(2, 0), 5);
  EXPECT_EQ(grid.At(0, 1), 0);
  EXPECT_EQ(grid.At(1, 1), 0);
}

TEST(GridTest, SubscriptReadsConstGrid) {
  const Grid grid(3, 2, 7);
  EXPECT_EQ((grid[2, 1]), 7);
}

TEST(GridTest, InBoundsAcceptsEveryCornerAndRejectsOutside) {
  const Grid<char> grid(3, 2);  // NOSONAR

  EXPECT_TRUE(grid.InBounds(0, 0));
  EXPECT_TRUE(grid.InBounds(2, 0));
  EXPECT_TRUE(grid.InBounds(0, 1));
  EXPECT_TRUE(grid.InBounds(2, 1));
  EXPECT_FALSE(grid.InBounds(3, 0));
  EXPECT_FALSE(grid.InBounds(0, 2));
  EXPECT_FALSE(grid.InBounds(-1, 0));
  EXPECT_FALSE(grid.InBounds(0, -1));
}

// TEST(ToCharGridTest, MapsLinesToRowsAndCharactersToColumns) {
//   const Grid<char> grid = ToCharGrid({"ab", "cd", "ef"});
//   EXPECT_EQ(grid.width(), 2);
//   EXPECT_EQ(grid.height(), 3);
//   EXPECT_EQ(grid.At(1, 0), 'b');
//   EXPECT_EQ(grid.At(0, 2), 'e');
// }

}  // namespace
}  // namespace aoc
