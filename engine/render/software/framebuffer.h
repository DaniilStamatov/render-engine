#pragma once

#include "math/vec.h"
#include <algorithm>
#include <cstdint>
#include <vector>
namespace engine::render {
using RGB8 = engine::math::vec<3, std::uint8_t>;

class Framebuffer final {
public:
  explicit Framebuffer(std::size_t width, std::size_t height)
      : height_(height), width_(width), pixels_(height * width),
        depth_(height * width, 1) {}

  void clear(const RGB8 &color, float depth = 1.0f) {
    clear_color(color);
    clear_depth(depth);
  }

  void clear_color(const RGB8 &color) { std::ranges::fill(pixels_, color); }
  void clear_depth(float depth = 1.0f) { std::ranges::fill(depth_, depth); }

  [[nodiscard]] constexpr auto &operator[](this auto &self, std::size_t x,
                                           std::size_t y) {
    assert(x < self.width_ && y < self.height_);
    return self.pixels_[y * self.width_ + x];
  }

  [[nodiscard]] constexpr auto &depth(this auto &self, std::size_t x,
                                      std::size_t y) {
    assert(x < self.width_ && y < self.height_);
    return self.depth_[y * self.width_ + x];
  }

  [[nodiscard]] std::size_t width() const noexcept { return width_; }

  [[nodiscard]] std::size_t height() const noexcept { return height_; }

private:
  std::size_t height_;
  std::size_t width_;
  std::vector<RGB8> pixels_;
  std::vector<float> depth_;
};
} // namespace engine::render
