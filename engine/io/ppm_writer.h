#pragma once
#include "render/software/framebuffer.h"
#include <filesystem>
namespace engine::io {
[[nodiscard]] bool write_ppm(const std::filesystem::path &path,
                             const render::Framebuffer &framebuffer);
} // namespace engine::io
