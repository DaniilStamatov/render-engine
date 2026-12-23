#include "io/ppm_writer.h"
#include <fstream>
#include <ranges>

namespace engine::io {
bool write_ppm(const std::filesystem::path &path,
               const render::Framebuffer &framebuffer) {
  std::ofstream stream(path, std::ios::binary);
  if (!stream.is_open())
    return false;
  auto height = framebuffer.height();
  auto width = framebuffer.width();
  stream << "P6\n" << width << " " << height << "\n255\n";

  for (auto y :
       std::views::iota(std::size_t{0}, height) | std::views::reverse) {
    for (auto x : std::views::iota(std::size_t{0}, width)) {
      auto pixel = framebuffer[x, y];

      stream.put(static_cast<char>(pixel.x));
      stream.put(static_cast<char>(pixel.y));
      stream.put(static_cast<char>(pixel.z));
    }
  }

  stream.close();
  return stream.good();
}
} // namespace engine::io
