/**
 * @file dither.hpp
 * @brief Floyd-Steinberg error-diffusion dithering for palette reduction.
 *
 * Dithering breaks up the visible bands that appear when a smooth gradient is
 * reduced to a small 8-bit palette: individual pixels carry the rounding
 * error, so the eye integrates a closer average than nearest-colour mapping
 * alone can produce.
 */

#pragma once

#include <algorithm>
#include <array>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace colorcpp::algorithms::quantize {

namespace details {

inline float distance_squared(const std::array<float, 3>& a, const std::array<float, 3>& b) {
  const float dr = a[0] - b[0];
  const float dg = a[1] - b[1];
  const float db = a[2] - b[2];
  return dr * dr + dg * dg + db * db;
}

inline std::array<float, 3> to_float_rgb(const core::rgb8_t& c) {
  return {{static_cast<float>(c.r()), static_cast<float>(c.g()), static_cast<float>(c.b())}};
}

/** @brief Nearest palette entry for a float RGB triplet. */
inline core::rgb8_t nearest_float(const palette_t& palette, const std::array<float, 3>& c) {
  std::size_t best = 0;
  float best_d = distance_squared(to_float_rgb(palette[0]), c);
  for (std::size_t i = 1; i < palette.size(); ++i) {
    const float d = distance_squared(to_float_rgb(palette[i]), c);
    if (d < best_d) {
      best_d = d;
      best = i;
    }
  }
  return palette[best];
}

}  // namespace details

/**
 * @brief Floyd–Steinberg error-diffusion dithering.
 *
 * @param pixels   Row-major 8-bit sRGB pixels.
 * @param width    Image width in pixels.
 * @param height   Image height in pixels.
 * @param palette  Target palette (must not be empty).
 * @param serpentine Alternate scan direction per row (default true).
 * @return Dithered image of width × height pixels using only palette colours.
 */
inline std::vector<core::rgb8_t> floyd_steinberg(const core::rgb8_t* pixels, std::size_t width, std::size_t height,
                                                 const palette_t& palette, bool serpentine = true) {
  std::vector<core::rgb8_t> output;
  if (palette.empty()) throw std::invalid_argument("colorcpp: dither palette must not be empty");
  if (width != 0 && height > std::numeric_limits<std::size_t>::max() / width) {
    throw std::invalid_argument("colorcpp: image dimensions overflow size_t");
  }
  if (pixels == nullptr || width == 0 || height == 0 || palette.empty()) return output;

  const std::size_t count = width * height;
  std::vector<std::array<float, 3>> buffer(count);
  for (std::size_t i = 0; i < count; ++i) buffer[i] = details::to_float_rgb(pixels[i]);

  output.resize(count);
  for (std::size_t y = 0; y < height; ++y) {
    const bool reverse = serpentine && (y % 2 == 1);
    for (std::size_t step = 0; step < width; ++step) {
      const std::size_t x = reverse ? (width - 1 - step) : step;
      const std::size_t index = y * width + x;
      const int direction = reverse ? -1 : 1;

      auto& current = buffer[index];
      const core::rgb8_t chosen = details::nearest_float(palette, current);
      const std::array<float, 3> target = details::to_float_rgb(chosen);
      std::array<float, 3> error{{current[0] - target[0], current[1] - target[1], current[2] - target[2]}};
      output[index] = chosen;

      auto spread = [&](std::size_t nx, std::size_t ny, float factor) {
        if (nx >= width || ny >= height) return;
        auto& p = buffer[ny * width + nx];
        p[0] += error[0] * factor;
        p[1] += error[1] * factor;
        p[2] += error[2] * factor;
        p[0] = std::clamp(p[0], 0.0f, 255.0f);
        p[1] = std::clamp(p[1], 0.0f, 255.0f);
        p[2] = std::clamp(p[2], 0.0f, 255.0f);
      };

      const int next_x = static_cast<int>(x) + direction;
      if (next_x >= 0 && next_x < static_cast<int>(width)) {
        spread(static_cast<std::size_t>(next_x), y, 7.0f / 16.0f);
        spread(static_cast<std::size_t>(next_x), y + 1, 1.0f / 16.0f);
      }
      const int other = static_cast<int>(x) - direction;
      if (other >= 0 && other < static_cast<int>(width)) {
        spread(static_cast<std::size_t>(other), y + 1, 3.0f / 16.0f);
      }
      spread(x, y + 1, 5.0f / 16.0f);
    }
  }
  return output;
}

/** @brief Floyd–Steinberg over an image view. */
inline std::vector<core::rgb8_t> floyd_steinberg(const image_view& image, const palette_t& palette,
                                                 bool serpentine = true) {
  if (image.width != 0 && image.height > std::numeric_limits<std::size_t>::max() / image.width) {
    throw std::invalid_argument("colorcpp: image dimensions overflow size_t");
  }
  return floyd_steinberg(image.data, image.width, image.height, palette, serpentine);
}

}  // namespace colorcpp::algorithms::quantize
