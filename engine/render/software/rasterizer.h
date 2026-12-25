#pragma once

#include "framebuffer.h"

namespace engine::render {
enum class CullMode { None, Back, Front };
void rasterize_triangle(Framebuffer &fb, math::vec3 a, math::vec3 b,
                        math::vec3 c, RGB8 color,
                        CullMode mode = CullMode::Back);
} // namespace engine::render
