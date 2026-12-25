#include "io/ppm_writer.h"
#include "render/software/pipeline.h"
#include <array>
#include <cstddef>

int main() {
  using namespace engine;
  render::Framebuffer fb(800, 600);
  fb.clear({16, 23, 38});

  constexpr std::array<math::vec3, 8> vertices{{
      {-1, -1, -1},
      {1, -1, -1},
      {1, 1, -1},
      {-1, 1, -1},
      {-1, -1, 1},
      {1, -1, 1},
      {1, 1, 1},
      {-1, 1, 1},
  }};
  // Two outward-facing CCW triangles per face.
  constexpr std::array<int, 36> indices{
      4, 5, 6, 4, 6, 7, // +Z
      1, 0, 3, 1, 3, 2, // -Z
      0, 4, 7, 0, 7, 3, // -X
      5, 1, 2, 5, 2, 6, // +X
      3, 7, 6, 3, 6, 2, // +Y
      0, 1, 5, 0, 5, 4  // -Y
  };
  constexpr std::array<render::RGB8, 6> colors{{
      {42, 190, 175},
      {228, 90, 90},
      {142, 110, 220},
      {40, 98, 173},
      {255, 195, 87},
      {245, 127, 64},
  }};

  const auto model = math::rotate_y(-0.2f);
  const auto view = math::look_at({3, 3, 5}, {0, 0, 0}, {0, 1, 0});
  const float aspect = static_cast<float>(fb.width()) / fb.height();
  const float top = 0.4f;
  const float right = top * aspect;
  const auto projection = math::projection({-right, right, -top, top, 1, 50});
  const auto mvp = projection * view * model;

  for (std::size_t i = 0; i < indices.size(); i += 3) {
    render::draw_triangle(fb, vertices[indices[i]], vertices[indices[i + 1]],
                          vertices[indices[i + 2]], mvp, colors[i / 6]);
  }
  return io::write_ppm("cube.ppm", fb) ? 0 : 1;
}
