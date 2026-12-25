#pragma once
#include "math/mat.h"
namespace engine::render {
[[nodiscard]] constexpr math::vec3 viewport_transform(const math::vec3 &ndc,
                                                      std::size_t width,
                                                      std::size_t height) {
  math::vec3 result{};
  result.x = (ndc.x + 1) * 0.5f * width;
  result.y = (ndc.y + 1) * 0.5f * height;
  result.z = ndc.z;
  return result;
}
} // namespace engine::render
