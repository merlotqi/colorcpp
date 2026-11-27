/**
 * @file dither.hpp
 * @brief Error-diffusion and ordered dithering for palette reduction.
 *
 * Dithering breaks up the visible bands that appear when a smooth gradient is
 * reduced to a small 8-bit palette: individual pixels carry the rounding
 * error, so the eye integrates a closer average than nearest-colour mapping
 * alone can produce.
 */

#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <colorcpp/algorithms/quantize/palette.hpp>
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
  return floyd_steinberg(image.data, image.width, image.height, palette, serpentine);
}

/** @brief Standard 4×4 Bayer threshold matrix, values 0..15. */
inline constexpr std::array<int, 16> bayer4 = {{0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5}};

/** @brief Standard 2×2 Bayer threshold matrix, values 0..3. */
inline constexpr std::array<int, 4> bayer2 = {{0, 2, 3, 1}};

/**
 * @brief Threshold from a 4×4 Bayer matrix at pixel (x, y), scaled to [0, 1).
 */
inline float bayer4_threshold(std::size_t x, std::size_t y) {
  const std::size_t index = (y % 4) * 4 + (x % 4);
  return (static_cast<float>(bayer4[index]) + 0.5f) / 16.0f;
}

/**
 * @brief Ordered (Bayer 4×4) dithering against a palette.
 *
 * The threshold offsets each channel by one palette step before the nearest
 * colour is chosen, trading spatial resolution for a smoother average — the
 * classic remedy for 8-bit gradient banding.
 *
 * @param pixels  Row-major 8-bit sRGB pixels.
 * @param width   Image width.
 * @param height  Image height.
 * @param palette Target palette (must not be empty).
 * @return Dithered image using only palette colours.
 */
inline std::vector<core::rgb8_t> ordered_dither(const core::rgb8_t* pixels, std::size_t width, std::size_t height,
                                                const palette_t& palette) {
  std::vector<core::rgb8_t> output;
  if (pixels == nullptr || width == 0 || height == 0 || palette.empty()) return output;

  // Mean nearest-neighbour spacing approximates the palette's quantisation step.
  double step = 0.0;
  if (palette.size() > 1) {
    for (std::size_t i = 0; i < palette.size(); ++i) {
      int best = -1;
      for (std::size_t j = 0; j < palette.size(); ++j) {
        if (i == j) continue;
        const int d = rgb_distance_squared(palette[i], palette[j]);
        if (best < 0 || d < best) best = d;
      }
      step += std::sqrt(static_cast<double>(best));
    }
    step /= static_cast<double>(palette.size());
  }
  if (!(step > 0.0)) step = 1.0;

  output.resize(width * height);
  for (std::size_t y = 0; y < height; ++y) {
    for (std::size_t x = 0; x < width; ++x) {
      const std::size_t index = y * width + x;
      const float offset = static_cast<float>((static_cast<double>(bayer4_threshold(x, y)) - 0.5) * step);
      std::array<float, 3> c = details::to_float_rgb(pixels[index]);
      c[0] = std::clamp(c[0] + offset, 0.0f, 255.0f);
      c[1] = std::clamp(c[1] + offset, 0.0f, 255.0f);
      c[2] = std::clamp(c[2] + offset, 0.0f, 255.0f);
      output[index] = details::nearest_float(palette, c);
    }
  }
  return output;
}

/** @brief Ordered dithering over an image view. */
inline std::vector<core::rgb8_t> ordered_dither(const image_view& image, const palette_t& palette) {
  return ordered_dither(image.data, image.width, image.height, palette);
}

}  // namespace colorcpp::algorithms::quantize
