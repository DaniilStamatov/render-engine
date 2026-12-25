#pragma once
#include "math/vec.h"
#include <span>
namespace engine::render {

using Triangle = std::array<math::vec4, 3>;
inline constexpr std::array<math::vec4, 6> clip_planes{{
    {1, 0, 0, 1},  // left
    {-1, 0, 0, 1}, // right
    {0, 1, 0, 1},  // bottom
    {0, -1, 0, 1}, // top
    {0, 0, 1, 0},  // near
    {0, 0, -1, 1}, // far
}};

[[nodiscard]] constexpr math::vec4
intersect_edge(const math::vec4 &a, const math::vec4 &b, float da, float db) {
  const float t = da / (da - db);

  math::vec4 result = a + t * (b - a);

  return result;
}

[[nodiscard]] inline std::vector<math::vec4>
clip_against_plane(std::span<const math::vec4> vertices,
                   const math::vec4 &plane) {
  std::vector<math::vec4> result{};
  for (std::size_t i = 0; i < vertices.size(); ++i) {
    const auto &a = vertices[i];
    const auto &b = vertices[(i + 1) % vertices.size()];

    const auto da = dot(plane, a);
    const auto db = dot(plane, b);

    if (da < 0 && db > 0 || da > 0 && db < 0) {
      result.push_back(intersect_edge(a, b, da, db));
    }
    if (db >= 0) {
      result.push_back(b);
    }
  }
  return result;
}

[[nodiscard]] inline std::vector<math::vec4>
clip_triangle(const math::vec4 &a, const math::vec4 &b, const math::vec4 &c) {
  std::vector<math::vec4> polygon = {a, b, c};
  for (const auto &plane : clip_planes) {
    polygon = clip_against_plane(polygon, plane);
    if (polygon.size() < 3)
      return {};
  }

  return polygon;
}

[[nodiscard]] inline std::vector<Triangle>
triangulate_fan(std::span<const math::vec4> polygon) {
  if (polygon.size() < 3)
    return {};

  std::vector<Triangle> result{};
  result.reserve(polygon.size() - 2);
  for (std::size_t i = 1; i + 1 < polygon.size(); ++i) {
    Triangle triangle = {polygon[0], polygon[i], polygon[i + 1]};
    result.push_back(triangle);
  }

  return result;
}

} // namespace engine::render
