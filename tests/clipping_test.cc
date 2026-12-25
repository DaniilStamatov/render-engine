#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <gtest/gtest.h>
#include <vector>

#include "render/software/clipping.h"

namespace {
using engine::math::vec4;
using namespace engine::render;

constexpr vec4 right_plane{-1, 0, 0, 1};
constexpr vec4 a{0, 0, .5f, 1}, b{2, 0, .5f, 1}, c{0, 1, .5f, 1};
constexpr vec4 ab{1, 0, .5f, 1}, bc{1, .5f, .5f, 1};

void expect_point(const vec4 &actual, const vec4 &expected) {
  for (std::size_t i = 0; i < 4; ++i)
    EXPECT_NEAR(actual[i], expected[i], 1e-6f) << "component " << i;
}

// Clipping may rotate the starting vertex but must preserve winding.
void expect_polygon(const std::vector<vec4> &actual,
                    const std::vector<vec4> &expected) {
  ASSERT_EQ(actual.size(), expected.size());
  if (actual.empty())
    return;
  std::size_t start = 0;
  for (; start < actual.size(); ++start) {
    auto delta = actual[start] - expected.front();
    if (dot(delta, delta) < 1e-12f)
      break;
  }
  ASSERT_LT(start, actual.size());
  for (std::size_t i = 0; i < actual.size(); ++i)
    expect_point(actual[(start + i) % actual.size()], expected[i]);
}

TEST(Clipping, InwardNormalsForAllSixPlanes) {
  constexpr std::array<vec4, 6> boundary{{{-2, 0, 1, 2},
                                          {2, 0, 1, 2},
                                          {0, -2, 1, 2},
                                          {0, 2, 1, 2},
                                          {0, 0, 0, 2},
                                          {0, 0, 2, 2}}};
  constexpr vec4 center{0, 0, 1, 2};
  for (std::size_t i = 0; i < boundary.size(); ++i) {
    SCOPED_TRACE(i);
    const auto &plane = clip_planes[i];
    EXPECT_GT(dot(plane, center), 0);
    EXPECT_FLOAT_EQ(dot(plane, boundary[i]), 0);
    EXPECT_LT(dot(plane, boundary[i] + (boundary[i] - center)), 0);
  }
}

TEST(Clipping, IntersectionInterpolatesWInBothDirections) {
  constexpr vec4 p{0, 0, 0, 1}, q{6, 3, 3, 4};
  constexpr vec4 hit{2, 1, 1, 2}; // w-x = 1 and -2, t = 1/3
  expect_point(intersect_edge(p, q, 1, -2), hit);
  expect_point(intersect_edge(q, p, -2, 1), hit);
}

TEST(Clipping, InsidePreservesWinding) {
  expect_polygon(clip_triangle(a, ab, c), {a, ab, c});
}

TEST(Clipping, CompletelyOutside) {
  EXPECT_TRUE(clip_triangle(b, {3, 0, .5f, 1}, {2, 1, .5f, 1}).empty());
}

TEST(Clipping, OneOutsideProducesQuad) {
  expect_polygon(clip_against_plane(Triangle{a, b, c}, right_plane),
                 {a, ab, bc, c});
  expect_polygon(clip_triangle(a, b, c), {a, ab, bc, c});
}

TEST(Clipping, TwoOutsideProduceTriangle) {
  expect_polygon(clip_triangle(a, b, {2, 1, .5f, 1}), {a, ab, bc});
}

TEST(Clipping, BoundaryVertexAppearsOnce) {
  expect_polygon(clip_triangle(ab, b, c), {ab, bc, c});
}

TEST(Clipping, TouchingOnlyAnEdgeIsDiscarded) {
  EXPECT_TRUE(clip_triangle(ab, b, bc).empty());
}

TEST(Clipping, NearPlaneIsAtZero) {
  expect_polygon(clip_triangle({0, 0, -1, 1}, {1, 0, 1, 1}, {0, 1, 1, 1}),
                 {{.5f, 0, 0, 1}, {1, 0, 1, 1}, {0, 1, 1, 1}, {0, .5f, 0, 1}});
}

TEST(Clipping, AllVerticesOutsideButTriangleCoversViewport) {
  expect_polygon(
      clip_triangle({-4, -2, .5f, 1}, {4, -2, .5f, 1}, {0, 4, .5f, 1}),
      {{-1, -1, .5f, 1}, {1, -1, .5f, 1}, {1, 1, .5f, 1}, {-1, 1, .5f, 1}});
}

TEST(Clipping, FanSharesDiagonalAndPreservesOrder) {
  const std::array polygon{a, ab, bc, c};
  const auto triangles = triangulate_fan(polygon);
  ASSERT_EQ(triangles.size(), 2u);
  for (std::size_t i = 0; i < 2; ++i) {
    expect_point(triangles[i][0], a);
    expect_point(triangles[i][1], polygon[i + 1]);
    expect_point(triangles[i][2], polygon[i + 2]);
  }
}

TEST(Clipping, EmptyAndShortInputs) {
  EXPECT_TRUE(clip_against_plane({}, right_plane).empty());
  EXPECT_TRUE(triangulate_fan({}).empty());
  EXPECT_TRUE(triangulate_fan(std::array{a, b}).empty());
}
} // namespace
