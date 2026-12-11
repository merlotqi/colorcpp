/**
 * @file palette.hpp
 * @brief Palette container, image view and shared helpers for colour quantisation.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <colorcpp/core/oklab.hpp>
#include <colorcpp/core/rgb.hpp>
#include <colorcpp/operations/conversion.hpp>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace colorcpp::algorithms::quantize {

/** @brief Ordered palette of 8-bit sRGB colours. */
using palette_t = std::vector<core::rgb8_t>;

/**
 * @brief Non-owning view of an 8-bit RGB image stored row-major.
 *
 * The library does not own an image type; quantisation operates on caller
 * memory through this view (or on a plain pixel pointer plus count).
 */
struct image_view {
  const core::rgb8_t* data = nullptr;  ///< First pixel, row-major.
  std::size_t width = 0;               ///< Pixels per row.
  std::size_t height = 0;              ///< Number of rows.

  /** @brief Total number of pixels. */
  constexpr std::size_t size() const noexcept { return width * height; }
  /** @brief True when there is nothing to process. */
  constexpr bool empty() const noexcept { return data == nullptr || size() == 0; }
  const core::rgb8_t* begin() const noexcept { return data; }
  const core::rgb8_t* end() const noexcept { return data + size(); }
  const core::rgb8_t& operator[](std::size_t i) const noexcept { return data[i]; }
};

/** @brief Clamp float channels to [0, 255] and round to 8-bit. */
inline core::rgb8_t to_rgb8(float r, float g, float b) {
  if (!std::isfinite(r) || !std::isfinite(g) || !std::isfinite(b)) {
    throw std::invalid_argument("colorcpp: RGB channels must be finite");
  }
  auto q = [](float v) { return static_cast<std::uint8_t>(std::lround(std::clamp(v, 0.0f, 255.0f))); };
  return core::rgb8_t{q(r), q(g), q(b)};
}

/** @brief Convert one 8-bit colour to Oklab. */
inline core::oklab_t to_oklab(const core::rgb8_t& c) {
  using namespace operations::conversion;
  return color_cast<core::oklab_t>(c);
}

/** @brief Convert an Oklab colour back to 8-bit sRGB, clamping out-of-gamut results. */
inline core::rgb8_t oklab_to_rgb8(const core::oklab_t& c) {
  using namespace operations::conversion;
  const auto rgb = color_cast<core::rgbf_t>(c);
  return to_rgb8(rgb.r() * 255.0f, rgb.g() * 255.0f, rgb.b() * 255.0f);
}

/** @brief Squared sRGB distance (no square root: only comparisons need it). */
inline int rgb_distance_squared(const core::rgb8_t& a, const core::rgb8_t& b) {
  const int dr = static_cast<int>(a.r()) - static_cast<int>(b.r());
  const int dg = static_cast<int>(a.g()) - static_cast<int>(b.g());
  const int db = static_cast<int>(a.b()) - static_cast<int>(b.b());
  return dr * dr + dg * dg + db * db;
}

/**
 * @brief Index of the palette entry closest to @p c in sRGB.
 *
 * Ties resolve to the lower index. The palette must not be empty.
 * @throws std::invalid_argument if @p palette is empty.
 */
inline std::size_t nearest_index(const palette_t& palette, const core::rgb8_t& c) {
  if (palette.empty()) {
    throw std::invalid_argument("colorcpp: palette must not be empty");
  }
  std::size_t best = 0;
  int best_distance = rgb_distance_squared(palette[0], c);
  for (std::size_t i = 1; i < palette.size(); ++i) {
    const int d = rgb_distance_squared(palette[i], c);
    if (d < best_distance) {
      best_distance = d;
      best = i;
    }
  }
  return best;
}

/** @brief Nearest palette colour in sRGB. The palette must not be empty. */
inline core::rgb8_t nearest_color(const palette_t& palette, const core::rgb8_t& c) {
  return palette[nearest_index(palette, c)];
}

/** @brief True if @p palette is non-empty. */
inline bool valid_palette(const palette_t& palette) noexcept { return !palette.empty(); }

}  // namespace colorcpp::algorithms::quantize
