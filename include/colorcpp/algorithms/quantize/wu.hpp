/**
 * @file wu.hpp
 * @brief Wu's variance-minimising colour quantiser (moment-based histogram).
 *
 * The RGB cube is binned into a 32×32×32 histogram. For every box the first
 * and second moments give its exact weighted variance without touching the
 * pixels again; boxes are split along their widest axis at the cut that
 * minimises the summed variance of the two halves.
 *
 * @see X. Wu, "Efficient Statistical Computations for Optimal Colour
 *      Quantization", Graphics Gems II (1991).
 */

#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <limits>
#include <vector>

namespace colorcpp::algorithms::quantize {

namespace details {

inline constexpr int kWuSide = 32;  ///< Histogram bins per channel.

/** @brief Box bounds are half-open bin indices in [0, kWuSide]. */
struct wu_box {
  int r0 = 0;
  int r1 = kWuSide;
  int g0 = 0;
  int g1 = kWuSide;
  int b0 = 0;
  int b1 = kWuSide;
  double variance = 0.0;
};

class wu_moments {
 public:
  explicit wu_moments(std::size_t pixels) : stride_(kWuSide + 1) {
    const std::size_t cells = stride_ * stride_ * stride_;
    w_.assign(cells, 0.0);
    mr_.assign(cells, 0.0);
    mg_.assign(cells, 0.0);
    mb_.assign(cells, 0.0);
    m2r_.assign(cells, 0.0);
    m2g_.assign(cells, 0.0);
    m2b_.assign(cells, 0.0);
    (void)pixels;
  }

  void add(const core::rgb8_t& c) {
    const int r = static_cast<int>(c.r()) * kWuSide / 256;
    const int g = static_cast<int>(c.g()) * kWuSide / 256;
    const int b = static_cast<int>(c.b()) * kWuSide / 256;
    const std::size_t i = index(r + 1, g + 1, b + 1);
    w_[i] += 1.0;
    mr_[i] += r;
    mg_[i] += g;
    mb_[i] += b;
    m2r_[i] += static_cast<double>(r) * r;
    m2g_[i] += static_cast<double>(g) * g;
    m2b_[i] += static_cast<double>(b) * b;
  }

  void accumulate() {
    const int s = stride_;
    for (int r = 1; r <= kWuSide; ++r)
      for (int g = 1; g <= kWuSide; ++g)
        for (int b = 1; b <= kWuSide; ++b) {
          const std::size_t i = index(r, g, b);
          w_[i] += w_[index(r - 1, g, b)];
          mr_[i] += mr_[index(r - 1, g, b)];
          mg_[i] += mg_[index(r - 1, g, b)];
          mb_[i] += mb_[index(r - 1, g, b)];
          m2r_[i] += m2r_[index(r - 1, g, b)];
          m2g_[i] += m2g_[index(r - 1, g, b)];
          m2b_[i] += m2b_[index(r - 1, g, b)];
        }
    for (int r = 0; r <= kWuSide; ++r)
      for (int g = 1; g <= kWuSide; ++g)
        for (int b = 1; b <= kWuSide; ++b) {
          const std::size_t i = index(r, g, b);
          w_[i] += w_[index(r, g - 1, b)];
          mr_[i] += mr_[index(r, g - 1, b)];
          mg_[i] += mg_[index(r, g - 1, b)];
          mb_[i] += mb_[index(r, g - 1, b)];
          m2r_[i] += m2r_[index(r, g - 1, b)];
          m2g_[i] += m2g_[index(r, g - 1, b)];
          m2b_[i] += m2b_[index(r, g - 1, b)];
        }
    for (int r = 0; r <= kWuSide; ++r)
      for (int g = 0; g <= kWuSide; ++g)
        for (int b = 1; b <= kWuSide; ++b) {
          const std::size_t i = index(r, g, b);
          w_[i] += w_[index(r, g, b - 1)];
          mr_[i] += mr_[index(r, g, b - 1)];
          mg_[i] += mg_[index(r, g, b - 1)];
          mb_[i] += mb_[index(r, g, b - 1)];
          m2r_[i] += m2r_[index(r, g, b - 1)];
          m2g_[i] += m2g_[index(r, g, b - 1)];
          m2b_[i] += m2b_[index(r, g, b - 1)];
        }
  }

  std::size_t index(int r, int g, int b) const {
    return (static_cast<std::size_t>(r) * stride_ + static_cast<std::size_t>(g)) * stride_ +
           static_cast<std::size_t>(b);
  }

  double volume(const wu_box& box, const std::vector<double>& m) const {
    return m[index(box.r1, box.g1, box.b1)] - m[index(box.r0, box.g1, box.b1)] -
           m[index(box.r1, box.g0, box.b1)] - m[index(box.r1, box.g1, box.b0)] +
           m[index(box.r0, box.g0, box.b1)] + m[index(box.r0, box.g1, box.b0)] +
           m[index(box.r1, box.g0, box.b0)] - m[index(box.r0, box.g0, box.b0)];
  }

  double weight(const wu_box& box) const { return volume(box, w_); }

  double variance(const wu_box& box) const {
    const double n = weight(box);
    if (!(n > 0.0)) return 0.0;
    const double dr = volume(box, mr_);
    const double dg = volume(box, mg_);
    const double db = volume(box, mb_);
    const double rr = volume(box, m2r_);
    const double gg = volume(box, m2g_);
    const double bb = volume(box, m2b_);
    return (rr - dr * dr / n) + (gg - dg * dg / n) + (bb - db * db / n);
  }

  core::rgb8_t mean_color(const wu_box& box) const {
    const double n = weight(box);
    if (!(n > 0.0)) return core::rgb8_t{0, 0, 0};
    const double scale = 255.0 / kWuSide;
    const double r = (volume(box, mr_) / n + 0.5) * scale;
    const double g = (volume(box, mg_) / n + 0.5) * scale;
    const double b = (volume(box, mb_) / n + 0.5) * scale;
    return to_rgb8(static_cast<float>(r), static_cast<float>(g), static_cast<float>(b));
  }

 private:
  std::size_t stride_;
  std::vector<double> w_, mr_, mg_, mb_, m2r_, m2g_, m2b_;
};

}  // namespace details

/**
 * @brief Generate a palette with Wu's variance-minimising quantiser.
 *
 * @param pixels Row-major 8-bit sRGB pixels.
 * @param count  Number of pixels.
 * @param colors Desired palette size.
 * @return Palette, or empty when there is nothing to do.
 */
inline palette_t wu(const core::rgb8_t* pixels, std::size_t count, std::size_t colors) {
  if (pixels == nullptr || count == 0 || colors == 0) return {};

  details::wu_moments moments(count);
  for (std::size_t i = 0; i < count; ++i) moments.add(pixels[i]);
  moments.accumulate();

  details::wu_box root;
  root.variance = moments.variance(root);
  std::vector<details::wu_box> boxes{root};

  while (boxes.size() < colors) {
    std::size_t target = boxes.size();
    double best_variance = 0.0;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      if (boxes[i].variance > best_variance) {
        best_variance = boxes[i].variance;
        target = i;
      }
    }
    if (target == boxes.size()) break;

    details::wu_box box = boxes[target];
    const int dr = box.r1 - box.r0;
    const int dg = box.g1 - box.g0;
    const int db = box.b1 - box.b0;

    int best_axis = 0;
    int best_cut = 0;
    double best_score = std::numeric_limits<double>::max();
    const int extents[3] = {dr, dg, db};
    for (int axis = 0; axis < 3; ++axis) {
      const int lo = axis == 0 ? box.r0 : (axis == 1 ? box.g0 : box.b0);
      const int hi = axis == 0 ? box.r1 : (axis == 1 ? box.g1 : box.b1);
      if (extents[axis] < 2) continue;
      for (int cut = lo + 1; cut < hi; ++cut) {
        details::wu_box left = box;
        details::wu_box right = box;
        if (axis == 0) {
          left.r1 = cut;
          right.r0 = cut;
        } else if (axis == 1) {
          left.g1 = cut;
          right.g0 = cut;
        } else {
          left.b1 = cut;
          right.b0 = cut;
        }
        const double left_w = moments.weight(left);
        const double right_w = moments.weight(right);
        if (!(left_w > 0.0) || !(right_w > 0.0)) continue;
        const double score = moments.variance(left) + moments.variance(right);
        if (score < best_score) {
          best_score = score;
          best_axis = axis;
          best_cut = cut;
        }
      }
    }
    if (best_score == std::numeric_limits<double>::max()) {
      box.variance = 0.0;
      boxes[target] = box;
      continue;
    }

    details::wu_box left = box;
    details::wu_box right = box;
    if (best_axis == 0) {
      left.r1 = best_cut;
      right.r0 = best_cut;
    } else if (best_axis == 1) {
      left.g1 = best_cut;
      right.g0 = best_cut;
    } else {
      left.b1 = best_cut;
      right.b0 = best_cut;
    }
    left.variance = moments.variance(left);
    right.variance = moments.variance(right);
    boxes[target] = left;
    boxes.push_back(right);
  }

  palette_t palette;
  palette.reserve(boxes.size());
  for (const auto& box : boxes) palette.push_back(moments.mean_color(box));
  return palette;
}

/** @brief Wu quantisation over an image view. */
inline palette_t wu(const image_view& image, std::size_t colors) { return wu(image.data, image.size(), colors); }

}  // namespace colorcpp::algorithms::quantize
