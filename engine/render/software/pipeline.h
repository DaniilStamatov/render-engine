#pragma once

#include "math/mat.h"
#include "math/transform.h"
#include "math/vec.h"
#include "render/software/clipping.h"
#include "render/software/framebuffer.h"
#include "render/software/rasterizer.h"
#include "render/software/viewport.h"

namespace engine::render {
inline void draw_triangle(Framebuffer &fb, math::vec3 a, math::vec3 b,
                          math::vec3 c, const math::mat4 &mvp, RGB8 color,
                          CullMode mode = CullMode::Back) {
  const auto a_clip = mvp * math::vec4::from_vec3(a, 1.0f);
  const auto b_clip = mvp * math::vec4::from_vec3(b, 1.0f);
  const auto c_clip = mvp * math::vec4::from_vec3(c, 1.0f);
  const auto polygon = clip_triangle(a_clip, b_clip, c_clip);
  const auto triangles = triangulate_fan(polygon);
  for (const auto &[v0, v1, v2] : triangles) {
    const auto a_ndc = math::perspective_divide(v0);
    const auto b_ndc = math::perspective_divide(v1);
    const auto c_ndc = math::perspective_divide(v2);

    const auto a_viewport = viewport_transform(a_ndc, fb.width(), fb.height());
    const auto b_viewport = viewport_transform(b_ndc, fb.width(), fb.height());
    const auto c_viewport = viewport_transform(c_ndc, fb.width(), fb.height());

    rasterize_triangle(fb, a_viewport, b_viewport, c_viewport, color, mode);
  }
}
} // namespace engine::render
