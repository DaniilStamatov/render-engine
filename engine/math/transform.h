#pragma once
#include "mat.h"
#include <iterator>
namespace engine::math {
[[nodiscard]] constexpr mat4 translate(const vec3 &translation) {
  mat4 result = mat4::identity();

  result.data[3] = vec4{translation.x, translation.y, translation.z, 1};

  return result;
}

[[nodiscard]] constexpr mat4 scale(const vec3 &factors) {
  mat4 result = mat4::identity();
  result[0, 0] = factors.x;
  result[1, 1] = factors.y;
  result[2, 2] = factors.z;
  return result;
}

[[nodiscard]] inline mat4 rotate_x(float angle) {
  mat4 r = mat4::identity();
  const float c = std::cos(angle);
  const float s = std::sin(angle);

  r[1, 1] = c;
  r[2, 1] = s;
  r[1, 2] = -s;
  r[2, 2] = c;
  return r;
}

[[nodiscard]] inline mat4 rotate_y(float angle) {
  mat4 r = mat4::identity();

  const float c = std::cos(angle);
  const float s = std::sin(angle);

  r[0, 0] = c;
  r[0, 2] = s;
  r[2, 0] = -s;
  r[2, 2] = c;

  return r;
}

[[nodiscard]] inline mat4 rotate_z(float angle) {
  mat4 r = mat4::identity();

  const float c = std::cos(angle);
  const float s = std::sin(angle);

  r[0, 0] = c;
  r[1, 0] = s;
  r[0, 1] = -s;
  r[1, 1] = c;

  return r;
}

[[nodiscard]] inline mat4 look_at(const vec3 &eye, const vec3 &target,
                                  const vec3 &up) {

  const vec3 forward = normalize(target - eye);
  const vec3 ez = -forward;
  const vec3 ex = normalize(cross(up, ez));
  const vec3 ey = cross(ez, ex);

  mat3 R{};
  R[0] = ex;
  R[1] = ey;
  R[2] = ez;

  const auto Rt = transpose(R);
  const auto t = -(Rt * eye);
  auto V = mat4::from_mat3(Rt);
  V[3] = vec4::from_vec3(t, 1.0f);

  return V;
}

struct Frustum {
  float left, right;
  float bottom, top;
  float near, far;
};

[[nodiscard]] inline mat4 projection(const Frustum &frustum) {
  assert(frustum.left < frustum.right && frustum.bottom < frustum.top &&
         frustum.near > 0 && frustum.near < frustum.far);
  mat4 result{};

  result[0, 0] = 2 * frustum.near / (frustum.right - frustum.left);
  result[0, 2] =
      (frustum.right + frustum.left) / (frustum.right - frustum.left);
  result[1, 1] = 2 * frustum.near / (frustum.top - frustum.bottom);
  result[1, 2] =
      (frustum.top + frustum.bottom) / (frustum.top - frustum.bottom);
  result[2, 2] = frustum.far / (frustum.near - frustum.far);
  result[2, 3] = result[2, 2] * frustum.near;
  result[3, 2] = -1;

  return result;
}

[[nodiscard]] constexpr vec3 perspective_divide(const vec4 &clip) {
  auto w = clip.w;
  auto v = clip / w;

  return {v.x, v.y, v.z};
}
} // namespace engine::math
