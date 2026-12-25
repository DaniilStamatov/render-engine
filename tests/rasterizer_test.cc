#include "render/software/rasterizer.h"
#include <gtest/gtest.h>

namespace {
using namespace engine::render;
using engine::math::vec3;
constexpr RGB8 red{255, 0, 0}, green{0, 255, 0}, black{};
constexpr vec3 a{0, 0, .125f}, b{8, 0, .625f}, c{0, 8, .375f};

void pixel(const Framebuffer &fb, int x, int y, RGB8 color, float z) {
  SCOPED_TRACE(::testing::Message() << x << ", " << y);
  const auto actual = fb[x, y];
  EXPECT_EQ(actual.x, color.x);
  EXPECT_EQ(actual.y, color.y);
  EXPECT_EQ(actual.z, color.z);
  EXPECT_NEAR(fb.depth(x, y), z, 1e-6f);
}

void flat(Framebuffer &fb, float z, RGB8 color) {
  rasterize_triangle(fb, {0, 0, z}, {8, 0, z}, {0, 8, z}, color);
}

TEST(Rasterizer, SamplesDepthAtPixelCenters) {
  Framebuffer fb(8, 5);
  rasterize_triangle(fb, a, b, c, red);
  // z(x,y) = 1/8 + x/16 + y/32
  pixel(fb, 2, 1, red, .328125f);
  pixel(fb, 7, 4, black, 1);
}

TEST(Rasterizer, CullModesPreserveVertexDepths) {
  for (auto mode : {CullMode::None, CullMode::Back, CullMode::Front}) {
    for (bool cw : {false, true}) {
      SCOPED_TRACE(::testing::Message() << int(mode) << " cw=" << cw);
      Framebuffer fb(8, 5);
      rasterize_triangle(fb, a, cw ? c : b, cw ? b : c, red, mode);
      bool visible = mode == CullMode::None ||
                     mode == (cw ? CullMode::Front : CullMode::Back);
      if (visible)
        pixel(fb, 2, 1, red, .328125f);
      else
        pixel(fb, 2, 1, black, 1);
    }
  }
}

TEST(Rasterizer, DegenerateWritesNothing) {
  Framebuffer fb(4, 4);
  rasterize_triangle(fb, {0, 0, 0}, {2, 2, .5f}, {4, 4, 0}, red,
                     CullMode::None);
  for (int i = 0; i < 4; ++i)
    pixel(fb, i, i, black, 1);
}

TEST(Rasterizer, EqualAndFartherFragmentsKeepFirstColor) {
  Framebuffer fb(8, 8);
  flat(fb, .25f, red);
  flat(fb, .25f, green);
  flat(fb, .75f, green);
  pixel(fb, 1, 1, red, .25f);
}

TEST(Rasterizer, ClearResetsDepthBetweenFrames) {
  Framebuffer fb(8, 8);
  flat(fb, 0, red);
  pixel(fb, 1, 1, red, 0);
  fb.clear(black);
  pixel(fb, 1, 1, black, 1);
  flat(fb, .75f, green);
  pixel(fb, 1, 1, green, .75f);
}

TEST(Rasterizer, FarPlaneFailsStrictLess) {
  Framebuffer fb(7, 7);
  rasterize_triangle(fb, {0, 0, 1}, {7, 0, 1}, {0, 7, 1}, red);
  for (int y = 0; y < 7; ++y)
    for (int x = 0; x < 7; ++x)
      pixel(fb, x, y, black, 1);
}

TEST(Rasterizer, CrossingDepthPlanesAreOrderIndependent) {
  // At pixel centers x+0.5 the two planes never tie.
  for (bool reverse : {false, true}) {
    Framebuffer fb(8, 8);
    auto rising = [&] {
      rasterize_triangle(fb, {0, 0, 0}, {8, 0, 1}, {0, 8, 0}, red);
    };
    auto falling = [&] {
      rasterize_triangle(fb, {0, 0, 1}, {8, 0, 0}, {0, 8, 1}, green);
    };
    if (reverse) {
      falling();
      rising();
    } else {
      rising();
      falling();
    }
    for (int y = 0; y < 8; ++y)
      for (int x = 0; x < 8; ++x) {
        float z = (x + .5f) / 8;
        if (x + y >= 7)
          pixel(fb, x, y, black, 1);
        else if (z < .5f)
          pixel(fb, x, y, red, z);
        else
          pixel(fb, x, y, green, 1 - z);
      }
  }
}

TEST(Rasterizer, SharedDiagonalHasExactlyOneOwner) {
  // Separate buffers prevent depth testing from hiding double coverage.
  Framebuffer lower(4, 4), upper(4, 4);
  rasterize_triangle(lower, {0, 0, 0}, {4, 0, 0}, {4, 4, 0}, red);
  rasterize_triangle(upper, {4, 4, 0}, {0, 4, 0}, {0, 0, 0}, green);
  for (int y = 0; y < 4; ++y)
    for (int x = 0; x < 4; ++x) {
      pixel(lower, x, y, x >= y ? red : black, x >= y ? 0 : 1);
      pixel(upper, x, y, x < y ? green : black, x < y ? 0 : 1);
    }
}

TEST(Rasterizer, HorizontalTopEdgeIncludesBottomExcludes) {
  Framebuffer fb(5, 5);
  rasterize_triangle(fb, {0, .5f, 0}, {4, .5f, 0}, {2, 4, 0}, red);
  rasterize_triangle(fb, {0, .5f, 0}, {2, -3, 0}, {4, .5f, 0}, green);
  pixel(fb, 1, 0, green, 0);
}
} // namespace
