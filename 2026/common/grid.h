#ifndef COMMON_GRID_H_
#define COMMON_GRID_H_

#include <cstddef>
#include <stdexcept>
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
  explicit Grid(int width, int height, T fill = T{})
      : width_(width),
        height_(height),
        grid_(std::vector<std::vector<T>>(
            static_cast<std::size_t>(width),
            std::vector<T>(static_cast<std::size_t>(height), fill))) {}

  [[nodiscard]] int width() const noexcept { return width_; }
  [[nodiscard]] int height() const noexcept { return height_; }

  [[nodiscard]] bool InBounds(int x, int y) const {
    return 0 <= x && x < width_ && 0 <= y && y < height_;
  }

  template <typename Self>
  [[nodiscard]] auto& At(this Self& self, int x, int y) {
    if (!self.InBounds(x, y)) {
      throw std::out_of_range("Grid::At: Out of bounds");
    }
    return self[x, y];
  }

  template <typename Self>
  [[nodiscard]] auto& operator[](this Self& self, int x, int y) {
    return self.grid_[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)];
  }

 private:
  int width_;
  int height_;
  std::vector<std::vector<T>> grid_;
};

// One row per line, one cell per character. All lines have the same length.
// inline Grid<char> ToCharGrid(const std::vector<std::string_view>& /*lines*/)
// {
//   throw std::logic_error("ToCharGrid: not implemented");
// }

}  // namespace aoc

#endif  // COMMON_GRID_H_
