#include "render/software/rasterizer.h"
#include "math/vec.h"

namespace engine::render {

namespace {
using Point2d = math::vec2;
using Point3d = math::vec3;
[[nodiscard]] constexpr float edge_function(Point2d a, Point2d b, Point2d p) {
  return det(b - a, p - a);
}

[[nodiscard]] constexpr bool is_top_left(Point2d a, Point2d b) {
  return ((b.y == a.y && b.x < a.x) || b.y < a.y);
}

[[nodiscard]] constexpr bool passes_edge_test(float ef, bool is_top_left) {
  return ef > 0 || ef == 0 && is_top_left;
}

struct Edge {
  math::vec2 a, b;
  bool top_left;

  constexpr Edge(math::vec2 a, math::vec2 b)
      : a(a), b(b), top_left(is_top_left(a, b)) {}

  [[nodiscard]] constexpr float evaluate(math::vec2 p) const {
    return edge_function(a, b, p);
  }

  [[nodiscard]] constexpr bool accepts(float value) const {
    return value > 0 || value == 0 && top_left;
  }
};
} // namespace

void rasterize_triangle(Framebuffer &fb, math::vec3 a, math::vec3 b,
                        math::vec3 c, RGB8 color, CullMode mode) {

  auto area = edge_function(a.xy(), b.xy(), c.xy());
  if (area == 0)
    return;

  if (area < 0 && mode == CullMode::Back)
    return;
  if (area > 0 && mode == CullMode::Front)
    return;
  if (area < 0) {
    std::swap(b, c);
    area = -area;
  }

  const Edge ab{a.xy(), b.xy()};
  const Edge bc{b.xy(), c.xy()};
  const Edge ca{c.xy(), a.xy()};
  const float inv_area = 1.0f / area;

  for (std::size_t i = 0; i < fb.height(); ++i) {
    for (std::size_t j = 0; j < fb.width(); ++j) {
      math::vec2 p = {j + 0.5f, i + 0.5f};
      const auto eab = ab.evaluate(p);
      const auto ebc = bc.evaluate(p);
      const auto eca = ca.evaluate(p);
      if (!ab.accepts(eab) || !bc.accepts(ebc) || !ca.accepts(eca)) {
        continue;
      }

      const float beta = eca * inv_area;
      const float gamma = eab * inv_area;

      const float zp = a.z + beta * (b.z - a.z) + gamma * (c.z - a.z);
      if (zp < fb.depth(j, i)) {
        fb.depth(j, i) = zp;
        fb[j, i] = color;
      }
    }
  }
}
} // namespace engine::render
