/**
 * @file kmeans.hpp
 * @brief k-means palette generation in Oklab.
 *
 * Clustering happens in Oklab so that distances follow perceptual lightness
 * and chroma rather than raw sRGB channel values. Initialisation uses
 * k-means++ with a fixed seed, which makes the result reproducible; empty
 * clusters are re-seeded to the point currently worst represented.
 */

#pragma once

#include <algorithm>
#include <array>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

namespace colorcpp::algorithms::quantize {

namespace details {

using oklab_point = std::array<float, 3>;

inline oklab_point point_of(const core::rgb8_t& c) {
  const core::oklab_t lab = to_oklab(c);
  return {{lab.l(), lab.a(), lab.b()}};
}

inline float point_distance_squared(const oklab_point& a, const oklab_point& b) {
  const float dl = a[0] - b[0];
  const float da = a[1] - b[1];
  const float db = a[2] - b[2];
  return dl * dl + da * da + db * db;
}

}  // namespace details

/**
 * @brief Generate a palette with k-means clustering in Oklab.
 *
 * @param pixels          Row-major 8-bit sRGB pixels.
 * @param count           Number of pixels.
 * @param colors          Desired palette size (capped at @p count).
 * @param max_iterations  Upper bound on Lloyd iterations.
 * @param seed            Seed for the deterministic k-means++ initialisation.
 * @return Palette (cluster centroids converted back to sRGB), or empty on no input.
 */
inline palette_t kmeans_oklab(const core::rgb8_t* pixels, std::size_t count, std::size_t colors,
                              std::size_t max_iterations = 32, std::uint32_t seed = 0x9E3779B9u) {
  if (pixels == nullptr || count == 0 || colors == 0) return {};
  colors = std::min(colors, count);

  std::vector<details::oklab_point> points(count);
  for (std::size_t i = 0; i < count; ++i) points[i] = details::point_of(pixels[i]);

  std::mt19937 rng(seed);
  std::uniform_int_distribution<std::size_t> pick(0, count - 1);

  std::vector<details::oklab_point> centers;
  centers.reserve(colors);
  centers.push_back(points[pick(rng)]);

  std::vector<float> best_distance(count, std::numeric_limits<float>::max());
  while (centers.size() < colors) {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const float d = details::point_distance_squared(points[i], centers.back());
      best_distance[i] = std::min(best_distance[i], d);
      total += static_cast<double>(best_distance[i]);
    }
    if (!(total > 0.0)) break;  // Fewer distinct points than requested colours.

    std::uniform_real_distribution<double> weighted(0.0, total);
    double target = weighted(rng);
    std::size_t chosen = count - 1;
    for (std::size_t i = 0; i < count; ++i) {
      target -= static_cast<double>(best_distance[i]);
      if (target <= 0.0) {
        chosen = i;
        break;
      }
    }
    centers.push_back(points[chosen]);
  }

  const std::size_t k = centers.size();
  if (k == 0) return {};

  std::vector<std::size_t> assignment(count, k);
  std::vector<details::oklab_point> sums(k);
  std::vector<std::size_t> population(k);

  for (std::size_t iteration = 0; iteration < max_iterations; ++iteration) {
    for (auto& s : sums) s = {{0.0f, 0.0f, 0.0f}};
    std::fill(population.begin(), population.end(), 0);
    bool changed = false;

    for (std::size_t i = 0; i < count; ++i) {
      std::size_t best = 0;
      float best_d = details::point_distance_squared(points[i], centers[0]);
      for (std::size_t j = 1; j < k; ++j) {
        const float d = details::point_distance_squared(points[i], centers[j]);
        if (d < best_d) {
          best_d = d;
          best = j;
        }
      }
      if (assignment[i] != best) {
        assignment[i] = best;
        changed = true;
      }
      ++population[best];
      sums[best][0] += points[i][0];
      sums[best][1] += points[i][1];
      sums[best][2] += points[i][2];
    }

    if (!changed && iteration > 0) break;

    for (std::size_t j = 0; j < k; ++j) {
      if (population[j] > 0) {
        const float inv = 1.0f / static_cast<float>(population[j]);
        centers[j] = {{sums[j][0] * inv, sums[j][1] * inv, sums[j][2] * inv}};
        continue;
      }
      // Re-seed an empty cluster with the worst represented point.
      std::size_t worst = 0;
      float worst_d = -1.0f;
      for (std::size_t i = 0; i < count; ++i) {
        const float d = details::point_distance_squared(points[i], centers[assignment[i]]);
        if (d > worst_d) {
          worst_d = d;
          worst = i;
        }
      }
      centers[j] = points[worst];
      assignment[worst] = j;
      ++population[j];
    }
  }

  palette_t palette;
  palette.reserve(k);
  for (const auto& center : centers) {
    const core::oklab_t lab{center[0], center[1], center[2]};
    palette.push_back(oklab_to_rgb8(lab));
  }
  return palette;
}

/** @brief k-means over an image view. */
inline palette_t kmeans_oklab(const image_view& image, std::size_t colors, std::size_t max_iterations = 32) {
  if (image.width != 0 && image.height > std::numeric_limits<std::size_t>::max() / image.width) {
    throw std::invalid_argument("colorcpp: image dimensions overflow size_t");
  }
  return kmeans_oklab(image.data, image.size(), colors, max_iterations);
}

}  // namespace colorcpp::algorithms::quantize
