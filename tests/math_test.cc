#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <gtest/gtest.h>

#include "math/transform.h"

namespace {
using namespace engine::math;

constexpr float eps = 1e-6f;

TEST(Matrix, IdentityPreservesVector) {
  constexpr vec4 v{1, 2, 3, 4};
  constexpr auto result = mat4::identity() * v;
  for (std::size_t i = 0; i < 4; ++i) {
    EXPECT_FLOAT_EQ(result[i], v[i]);
  }
}

TEST(Matrix, MultipliesRectangularMatrices) {
  mat<2, 3, float> a{};
  a[0] = {1, 4};
  a[1] = {2, 5};
  a[2] = {3, 6};

  mat<3, 2, float> b{};
  b[0] = {7, 9, 11};
  b[1] = {8, 10, 12};

  const auto c = a * b;
  EXPECT_FLOAT_EQ((c[0, 0]), 58);
  EXPECT_FLOAT_EQ((c[0, 1]), 64);
  EXPECT_FLOAT_EQ((c[1, 0]), 139);
  EXPECT_FLOAT_EQ((c[1, 1]), 154);
}

TEST(View, MapsEyeToOriginAndTargetToNegativeZ) {
  const vec3 eye{3, 5, 7};
  const vec3 target{1, 2, 3};
  const auto view = look_at(eye, target, vec3{0, 1, 0});
  const auto camera = view * vec4::from_vec3(eye, 1.0f);
  const auto point = view * vec4::from_vec3(target, 1.0f);

  EXPECT_NEAR(camera.x, 0, eps);
  EXPECT_NEAR(camera.y, 0, eps);
  EXPECT_NEAR(camera.z, 0, eps);
  EXPECT_FLOAT_EQ(camera.w, 1);
  EXPECT_NEAR(point.x, 0, eps);
  EXPECT_NEAR(point.y, 0, eps);
  EXPECT_NEAR(point.z, -std::sqrt(29.0f), eps);
  EXPECT_FLOAT_EQ(point.w, 1);
}

void expect_projection(vec3 point, vec3 expected) {
  constexpr Frustum frustum{
      .left = -2, .right = 2, .bottom = -1, .top = 1, .near = 1, .far = 10};
  const auto clip = projection(frustum) * vec4::from_vec3(point, 1.0f);
  ASSERT_FLOAT_EQ(clip.w, -point.z);
  const auto ndc = perspective_divide(clip);
  EXPECT_NEAR(ndc.x, expected.x, eps);
  EXPECT_NEAR(ndc.y, expected.y, eps);
  EXPECT_NEAR(ndc.z, expected.z, eps);
}

TEST(Projection, NearCenter) {
  expect_projection({0, 0, -1}, {0, 0, 0});
}

TEST(Projection, FarCenter) {
  expect_projection({0, 0, -10}, {0, 0, 1});
}

TEST(Projection, NearTopRight) {
  expect_projection({2, 1, -1}, {1, 1, 0});
}

TEST(Projection, NearBottomLeft) {
  expect_projection({-2, -1, -1}, {-1, -1, 0});
}

TEST(Projection, NonlinearDepth) {
  expect_projection({0, 0, -5}, {0, 0, 8.0f / 9.0f});
}

TEST(Projection, OffCenterFrustumAtDoubleNearDistance) {
  constexpr Frustum frustum{
      .left = -1, .right = 3, .bottom = -2, .top = 1, .near = 2, .far = 10};
  const auto clip = projection(frustum) * vec4{6, -4, -4, 1};
  ASSERT_FLOAT_EQ(clip.w, 4);
  const auto ndc = perspective_divide(clip);
  EXPECT_NEAR(ndc.x, 1, eps);
  EXPECT_NEAR(ndc.y, -1, eps);
  EXPECT_NEAR(ndc.z, 0.625f, eps);
}
} // namespace
