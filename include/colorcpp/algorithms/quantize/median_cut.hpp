/**
 * @file median_cut.hpp
 * @brief Median-cut palette generation (Heckbert, 1982).
 *
 * Pixels are partitioned into boxes that are repeatedly split across their
 * longest sRGB axis at the median; each final box contributes its mean
 * colour. The implementation is deterministic: ties choose the lowest box
 * index and std::nth_element receives a total order on the split channel.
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

/** @brief Axis-aligned RGB box over a contiguous range of the working pixel array. */
struct color_box {
  std::size_t begin = 0;
  std::size_t end = 0;
  std::array<int, 3> min{{0, 0, 0}};
  std::array<int, 3> max{{0, 0, 0}};

  /** @brief Longest side (0 = red, 1 = green, 2 = blue). */
  int longest_axis() const {
    const int dr = max[0] - min[0];
    const int dg = max[1] - min[1];
    const int db = max[2] - min[2];
    if (dr >= dg && dr >= db) return 0;
    if (dg >= db) return 1;
    return 2;
  }

  /** @brief Number of colours the box spans; 1 means it cannot be split. */
  int volume() const { return (max[0] - min[0] + 1) * (max[1] - min[1] + 1) * (max[2] - min[2] + 1); }

  /** @brief Recompute the extents from the pixels in [begin, end). */
  void shrink(const core::rgb8_t* pixels) {
    min = {{255, 255, 255}};
    max = {{0, 0, 0}};
    for (std::size_t i = begin; i < end; ++i) {
      const std::array<int, 3> c{
          {static_cast<int>(pixels[i].r()), static_cast<int>(pixels[i].g()), static_cast<int>(pixels[i].b())}};
      for (int ch = 0; ch < 3; ++ch) {
        min[ch] = std::min(min[ch], c[ch]);
        max[ch] = std::max(max[ch], c[ch]);
      }
    }
  }
};

/** @brief Channel value of one pixel, used by the median split. */
inline int channel_value(const core::rgb8_t& c, int channel) {
  return channel == 0 ? static_cast<int>(c.r()) : (channel == 1 ? static_cast<int>(c.g()) : static_cast<int>(c.b()));
}

}  // namespace details

/**
 * @brief Generate a palette with median cut.
 *
 * @param pixels  Row-major 8-bit sRGB pixels (may be null only when @p count is 0).
 * @param count   Number of pixels.
 * @param colors  Desired palette size; capped by the number of distinct colours.
 * @return Palette ordered by split sequence, or empty when there is nothing to do.
 */
inline palette_t median_cut(const core::rgb8_t* pixels, std::size_t count, std::size_t colors) {
  if (pixels == nullptr || count == 0 || colors == 0) return {};

  std::vector<core::rgb8_t> work(pixels, pixels + count);
  std::vector<details::color_box> boxes;
  boxes.reserve(colors);
  details::color_box root;
  root.end = count;
  root.shrink(work.data());
  boxes.push_back(root);

  while (boxes.size() < colors) {
    std::size_t target = boxes.size();
    int best_volume = 1;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      if (boxes[i].end - boxes[i].begin < 2) continue;
      const int v = boxes[i].volume();
      if (v > best_volume) {
        best_volume = v;
        target = i;
      }
    }
    if (target == boxes.size()) break;

    details::color_box box = boxes[target];
    const int axis = box.longest_axis();
    const std::size_t mid = box.begin + (box.end - box.begin) / 2;
    std::nth_element(
        work.begin() + static_cast<std::ptrdiff_t>(box.begin), work.begin() + static_cast<std::ptrdiff_t>(mid),
        work.begin() + static_cast<std::ptrdiff_t>(box.end), [axis](const core::rgb8_t& a, const core::rgb8_t& b) {
          const int va = details::channel_value(a, axis);
          const int vb = details::channel_value(b, axis);
          if (va != vb) return va < vb;
          if (a.r() != b.r()) return a.r() < b.r();
          if (a.g() != b.g()) return a.g() < b.g();
          return a.b() < b.b();
        });

    details::color_box left = box;
    left.end = mid;
    details::color_box right = box;
    right.begin = mid;
    left.shrink(work.data());
    right.shrink(work.data());

    boxes[target] = left;
    boxes.push_back(right);
  }

  palette_t palette;
  palette.reserve(boxes.size());
  for (const auto& box : boxes) {
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    for (std::size_t i = box.begin; i < box.end; ++i) {
      r += work[i].r();
      g += work[i].g();
      b += work[i].b();
    }
    const double n = static_cast<double>(box.end - box.begin);
    palette.push_back(to_rgb8(static_cast<float>(r / n), static_cast<float>(g / n), static_cast<float>(b / n)));
  }
  return palette;
}

/** @brief Median cut over an image view. */
inline palette_t median_cut(const image_view& image, std::size_t colors) {
  if (image.width != 0 && image.height > std::numeric_limits<std::size_t>::max() / image.width) {
    throw std::invalid_argument("colorcpp: image dimensions overflow size_t");
  }
  return median_cut(image.data, image.size(), colors);
}

}  // namespace colorcpp::algorithms::quantize
