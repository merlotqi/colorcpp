/**
 * @file extract.hpp
 * @brief Palette extraction from pixel buffers and image views.
 */

#pragma once

#include <cstddef>
#include <colorcpp/algorithms/quantize/kmeans.hpp>
#include <colorcpp/algorithms/quantize/median_cut.hpp>
#include <colorcpp/algorithms/quantize/octree.hpp>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <colorcpp/algorithms/quantize/wu.hpp>
#include <vector>

namespace colorcpp::algorithms::quantize {

/** @brief Palette-generation algorithm used by @ref extract_palette. */
enum class quantize_method {
  median_cut,  ///< Median cut (fast, good for flat graphics).
  kmeans,      ///< k-means in Oklab (best perceptual clusters, slower).
  octree,      ///< Octree (adaptive, good for photographs).
  wu           ///< Wu variance minimisation (moment-based, high quality).
};

namespace details {

inline palette_t dispatch(const core::rgb8_t* pixels, std::size_t count, std::size_t colors,
                          quantize_method method) {
  switch (method) {
    case quantize_method::median_cut:
      return median_cut(pixels, count, colors);
    case quantize_method::octree:
      return octree(pixels, count, colors);
    case quantize_method::wu:
      return wu(pixels, count, colors);
    case quantize_method::kmeans:
    default:
      return kmeans_oklab(pixels, count, colors);
  }
}

}  // namespace details

/**
 * @brief Extract a palette from a pixel buffer.
 *
 * Large inputs are subsampled with a fixed stride before clustering so that
 * extraction stays interactive; the stride is deterministic, so repeated
 * calls return the same palette.
 *
 * @param pixels      Row-major 8-bit sRGB pixels.
 * @param count       Number of pixels.
 * @param colors      Desired palette size.
 * @param method      Palette algorithm (default: k-means in Oklab).
 * @param max_samples Maximum pixels fed to the algorithm (0 disables sampling).
 * @return Palette, or empty when there is nothing to do.
 */
inline palette_t extract_palette(const core::rgb8_t* pixels, std::size_t count, std::size_t colors,
                                 quantize_method method = quantize_method::kmeans,
                                 std::size_t max_samples = 65536) {
  if (pixels == nullptr || count == 0 || colors == 0) return {};
  if (max_samples == 0 || count <= max_samples) return details::dispatch(pixels, count, colors, method);

  std::vector<core::rgb8_t> sample;
  sample.reserve(max_samples);
  const std::size_t stride = (count + max_samples - 1) / max_samples;
  for (std::size_t i = 0; i < count; i += stride) sample.push_back(pixels[i]);
  return details::dispatch(sample.data(), sample.size(), colors, method);
}

/** @brief Extract a palette from an image view. */
inline palette_t extract_palette(const image_view& image, std::size_t colors,
                                 quantize_method method = quantize_method::kmeans,
                                 std::size_t max_samples = 65536) {
  return extract_palette(image.data, image.size(), colors, method, max_samples);
}

}  // namespace colorcpp::algorithms::quantize
