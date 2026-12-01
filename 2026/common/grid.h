#ifndef COMMON_GRID_H_
#define COMMON_GRID_H_

#include <stdexcept>
#include <string_view>
#include <vector>

namespace aoc {

// A width x height grid of T. At(x, y) addresses column x of row y, with (0, 0)
// in the top-left corner. Coordinates are int so that neighbour arithmetic may
// step outside the grid and be caught by InBounds.
//
// Being a template, the whole implementation lives in this header.
template <typename T>
class Grid {
 public:
  // Every cell starts as `fill`.
  Grid(int /*width*/, int /*height*/, T /*fill*/ = T{}) {
    throw std::logic_error("Grid: not implemented");
  }

  [[nodiscard]] int width() const {
    throw std::logic_error("Grid::width: not implemented");
  }
  [[nodiscard]] int height() const {
    throw std::logic_error("Grid::height: not implemented");
  }

  [[nodiscard]] bool InBounds(int /*x*/, int /*y*/) const {
    throw std::logic_error("Grid::InBounds: not implemented");
  }

  [[nodiscard]] T& At(int /*x*/, int /*y*/) {
    throw std::logic_error("Grid::At: not implemented");
  }
  [[nodiscard]] const T& At(int /*x*/, int /*y*/) const {
    throw std::logic_error("Grid::At: not implemented");
  }
};

// One row per line, one cell per character. All lines have the same length.
inline Grid<char> ToCharGrid(const std::vector<std::string_view>& /*lines*/) {
  throw std::logic_error("ToCharGrid: not implemented");
}

}  // namespace aoc

#endif  // COMMON_GRID_H_
