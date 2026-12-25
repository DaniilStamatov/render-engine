#pragma once
#include <cassert>
#include <cmath>
#include <cstddef>

namespace engine::math {
template <std::size_t N, typename T> struct vec;

template <typename T> struct vec<2, T> {
  T x;
  T y;

  [[nodiscard]] constexpr auto &operator[](this auto &self, size_t i) {
    assert(i < 2);

    return i == 0 ? self.x : self.y;
  }
};

template <typename T> struct vec<3, T> {
  T x;
  T y;
  T z;
  [[nodiscard]] constexpr vec<2, T> xy() const { return {x, y}; }
  [[nodiscard]] constexpr auto &operator[](this auto &self, size_t i) {
    assert(i < 3);
    switch (i) {
    case 0:
      return self.x;
    case 1:
      return self.y;
    default:
      return self.z;
    }
  }
};

template <typename T> struct vec<4, T> {
  T x;
  T y;
  T z;
  T w;

  static constexpr vec from_vec3(const vec<3, T> &v, T w) {
    return {v.x, v.y, v.z, w};
  }

  [[nodiscard]] constexpr auto &operator[](this auto &self, size_t i) {
    assert(i < 4);
    switch (i) {
    case 0:
      return self.x;
    case 1:
      return self.y;
    case 2:
      return self.z;
    default:
      return self.w;
    }
  }
};

using vec2 = vec<2, float>;
using vec3 = vec<3, float>;
using vec4 = vec<4, float>;
[[nodiscard]] constexpr float det(vec2 a, vec2 b) {
  return a.x * b.y - a.y * b.x;
}
template <std::size_t N, typename T>
constexpr vec<N, T> &operator+=(vec<N, T> &a, const vec<N, T> &b) {
  for (std::size_t i = 0; i < N; ++i) {
    a[i] += b[i];
  }
  return a;
}

template <std::size_t N, typename T>
[[nodiscard]] constexpr auto operator+(const vec<N, T> &a, const vec<N, T> &b) {
  using R = decltype(a[0] + b[0]);
  vec<N, R> result{};

  for (std::size_t i = 0; i < N; ++i) {
    result[i] = a[i] + b[i];
  }
  return result;
}

template <std::size_t N, typename T>
constexpr vec<N, T> &operator-=(vec<N, T> &a, const vec<N, T> &b) {
  for (std::size_t i = 0; i < N; ++i) {
    a[i] -= b[i];
  }
  return a;
}

template <std::size_t N, typename T>
[[nodiscard]] constexpr auto operator-(const vec<N, T> &a, const vec<N, T> &b) {
  using R = decltype(a[0] - b[0]);
  vec<N, R> result{};

  for (std::size_t i = 0; i < N; ++i) {
    result[i] = a[i] - b[i];
  }
  return result;
}

template <std::size_t N, typename T>
[[nodiscard]] constexpr auto operator-(const vec<N, T> &v) {
  using R = decltype(-v[0]);
  vec<N, R> result{};

  for (std::size_t i = 0; i < N; ++i) {
    result[i] = -v[i];
  }
  return result;
}

template <std::size_t N, typename T, typename U>
constexpr vec<N, T> &operator*=(vec<N, T> &a, U scalar) {
  for (std::size_t i = 0; i < N; ++i) {
    a[i] *= scalar;
  }
  return a;
}

template <std::size_t N, typename T, typename U>
[[nodiscard]] constexpr auto operator*(const vec<N, T> &a, U scalar) {
  using R = decltype(a[0] * scalar);
  vec<N, R> result{};

  for (std::size_t i = 0; i < N; ++i) {
    result[i] = a[i] * scalar;
  }
  return result;
}

template <std::size_t N, typename T, typename U>
[[nodiscard]] constexpr auto operator*(U scalar, const vec<N, T> &a) {
  return a * scalar;
}

template <std::size_t N, typename T, typename U>
constexpr vec<N, T> &operator/=(vec<N, T> &a, U scalar) {
  for (std::size_t i = 0; i < N; ++i) {
    a[i] /= scalar;
  }
  return a;
}

template <std::size_t N, typename T, typename U>
[[nodiscard]] constexpr auto operator/(const vec<N, T> &a, U scalar) {
  using R = decltype(a[0] / scalar);
  vec<N, R> result{};

  for (std::size_t i = 0; i < N; ++i) {
    result[i] = a[i] / scalar;
  }
  return result;
}

template <std::size_t N, typename T>
[[nodiscard]] constexpr auto dot(const vec<N, T> &a, const vec<N, T> &b) {
  using R = decltype(a[0] * b[0]);
  R result{};

  for (std::size_t i = 0; i < N; ++i) {
    result += a[i] * b[i];
  }
  return result;
}

template <std::size_t N, typename T>
[[nodiscard]] inline auto norm(const vec<N, T> &a) {
  return std::sqrt(dot(a, a));
}

[[nodiscard]] constexpr auto cross(vec2 a, vec2 b) { return det(a, b); }

[[nodiscard]] constexpr auto cross(vec3 a, vec3 b) {
  return vec3{(a.y * b.z - a.z * b.y), -(a.x * b.z - a.z * b.x),
              (a.x * b.y - a.y * b.x)};
}

template <std::size_t N, typename T>
[[nodiscard]] constexpr auto normalize(const vec<N, T> &v) {
  const auto length = norm(v);
  assert(length != 0);
  return v / length;
}

} // namespace engine::math
