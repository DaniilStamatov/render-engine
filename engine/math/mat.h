#pragma once
#include "vec.h"
namespace engine::math {
template <std::size_t Rows, std::size_t Cols, typename T> struct mat {

  static constexpr mat identity()
    requires(Rows == Cols)
  {
    mat result{};

    for (std::size_t i = 0; i < Rows; ++i) {
      result[i, i] = T{1};
    }

    return result;
  }
  [[nodiscard]] constexpr auto &operator[](this auto &self, std::size_t col) {
    assert(col < Cols);
    return self.data[col];
  }
  [[nodiscard]] constexpr auto &operator[](this auto &self, std::size_t row,
                                           std::size_t col) {
    assert(row < Rows && col < Cols);
    return self.data[col][row];
  }

  static constexpr mat from_mat3(const mat<3, 3, T> &m)
    requires(Rows == 4 && Cols == 4)
  {
    auto result = identity();
    for (std::size_t i = 0; i < 3; ++i) {
      result[i] = vec<4, T>::from_vec3(m[i], 0.0);
    }

    return result;
  }

  std::array<vec<Rows, T>, Cols> data{};
};

using mat3 = mat<3, 3, float>;
using mat4 = mat<4, 4, float>;

template <std::size_t Rows, std::size_t Cols, typename T>
[[nodiscard]] constexpr auto operator*(const mat<Rows, Cols, T> &mat,
                                       const vec<Cols, T> &v) {
  using R = decltype(mat[0, 0] * v[0]);

  vec<Rows, R> result{};
  for (std::size_t col = 0; col < Cols; ++col) {
    result += mat.data[col] * v[col];
  }
  return result;
}

template <std::size_t Rows, std::size_t Inner, std::size_t Cols, typename T>
[[nodiscard]] constexpr auto operator*(const mat<Rows, Inner, T> &lhs,
                                       const mat<Inner, Cols, T> &rhs) {
  using R = decltype(lhs[0, 0] * rhs[0, 0]);

  mat<Rows, Cols, R> result{};
  for (std::size_t col = 0; col < Cols; ++col) {
    result[col] = lhs * rhs[col];
  }
  return result;
}

template <std::size_t Rows, std::size_t Cols, typename T>
[[nodiscard]] constexpr mat<Cols, Rows, T>
transpose(const mat<Rows, Cols, T> &m) {
  mat<Cols, Rows, T> result{};

  for (std::size_t col = 0; col < Cols; ++col) {
    for (std::size_t row = 0; row < Rows; ++row) {
      result[col, row] = m[row, col];
    }
  }
  return result;
}

} // namespace engine::math
