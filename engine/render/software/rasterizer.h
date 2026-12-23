#pragma once

#include "framebuffer.h"

namespace engine::render {
void rasterize_triangle(Framebuffer &fb, math::vec2 a, math::vec2 b,
                        math::vec2 c, RGB8 color);
}
