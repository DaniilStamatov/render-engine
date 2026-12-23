#include "io/ppm_writer.h"
#include "math/format.h"
#include "math/mat.h"
#include "render/software/framebuffer.h"
#include "render/software/rasterizer.h"
#include <print>

constexpr bool test_matrix_multiplication() {
  using namespace engine::math;

  mat<2, 3, float> a{};
  mat<3, 2, float> b{};

  a[0, 0] = 1;
  a[0, 1] = 2;
  a[0, 2] = 3;
  a[1, 0] = 4;
  a[1, 1] = 5;
  a[1, 2] = 6;

  b[0, 0] = 7;
  b[0, 1] = 8;
  b[1, 0] = 9;
  b[1, 1] = 10;
  b[2, 0] = 11;
  b[2, 1] = 12;

  const auto c = a * b;

  return c[0, 0] == 58 && c[0, 1] == 64 && c[1, 0] == 139 && c[1, 1] == 154;
}
constexpr bool test_identity() {
  using namespace engine::math;

  constexpr auto I = mat<4, 4, float>::identity();
  constexpr vec4 v{1, 2, 3, 4};

  constexpr auto result = I * v;

  return result.x == 1 && result.y == 2 && result.z == 3 && result.w == 4;
}

static_assert(test_identity());
static_assert(test_matrix_multiplication());
int main() {
  engine::render::Framebuffer fb(800, 600);

  fb.clear({0, 0, 0});
  engine::math::vec2 d = {100, 500};
  engine::math::vec2 c = {700, 500};
  engine::math::vec2 b = {700, 100};
  engine::math::vec2 a = {100, 100};
  engine::render::rasterize_triangle(fb, a, b, c, {246, 100, 0});
  engine::render::rasterize_triangle(fb, c, d, a, {0, 255, 0});
  auto g = a + b;
  auto f = a - b;
  auto j = 3 * f;
  engine::math::vec4 k = {100, 200, 300, 400};
  std::println("{}", -k * 3);
  std::println("{}", g);
  std::println("{}", f);
  if (!engine::io::write_ppm("triangle.ppm", fb)) {
    std::println("Failed to save framebuffer");
  }
}
