#include "render/software/rasterizer.h"

namespace engine::render {

namespace {
using Point2d = math::vec2;
[[nodiscard]] constexpr float edge_function(Point2d a, Point2d b, Point2d p) {
  return det(b - a, p - a);
}

[[nodiscard]] constexpr bool is_top_left(Point2d a, Point2d b) {
  return ((b.y == a.y && b.x < a.x) || b.y < a.y);
}

[[nodiscard]] constexpr bool passes_edge_test(Point2d a, Point2d b, Point2d p) {
  float ef = edge_function(a, b, p);
  return ef > 0 || ef == 0 && is_top_left(a, b);
}
} // namespace

void rasterize_triangle(Framebuffer &fb, math::vec2 a, math::vec2 b,
                        math::vec2 c, RGB8 color) {

  const auto area = edge_function(a, b, c);
  if (area == 0)
    return;

  if (area < 0)
    std::swap(b, c);

  for (std::size_t i = 0; i < fb.height(); ++i) {
    for (std::size_t j = 0; j < fb.width(); ++j) {
      math::vec2 p = {j + 0.5f, i + 0.5f};
      if (passes_edge_test(a, b, p) && passes_edge_test(b, c, p) &&
          passes_edge_test(c, a, p)) {
        fb[j, i] = color;
      }
    }
  }
}
} // namespace engine::render
