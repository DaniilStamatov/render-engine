#pragma once

#include "vec.h"
#include <format>

template <std::size_t N, typename T>
struct std::formatter<engine::math::vec<N, T>> {
  constexpr auto parse(std::basic_format_parse_context<char> &ctx) {
    return ctx.begin();
  }

  auto format(const engine::math::vec<N, T> &v,
              std::format_context &ctx) const {
    auto out = std::format_to(ctx.out(), "(");
    for (std::size_t i = 0; i < N; ++i) {
      if (i != 0) {
        out = std::format_to(out, ", ");
      }

      out = std::format_to(out, "{}", v[i]);
    }
    return std::format_to(out, ")");
  }
};
