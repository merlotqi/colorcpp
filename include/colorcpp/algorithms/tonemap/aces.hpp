/**
 * @file aces.hpp
 * @brief ACES filmic tone mapping (Narkowicz fit).
 */

#pragma once

#include <algorithm>
#include <colorcpp/core/linear_rgb.hpp>
#include <colorcpp/core/rgb.hpp>
#include <colorcpp/operations/conversion.hpp>

namespace colorcpp::algorithms::tonemap {

/**
 * @brief Narkowicz's ACES filmic curve for one linear channel.
 *
 * A widely used rational approximation of the ACES RRT plus sRGB ODT
 * combination. It is designed for ACES AP1 primaries; applying it directly to
 * linear sRGB is a common, slightly desaturating approximation.
 */
inline float aces_filmic_curve(float x) {
  const float v = std::max(x, 0.0f);
  return std::clamp((v * (2.51f * v + 0.03f)) / (v * (2.43f * v + 0.59f) + 0.14f), 0.0f, 1.0f);
}

/**
 * @brief ACES filmic tone mapping applied per channel.
 *
 * @param linear Scene-linear sRGB (values may exceed 1).
 * @return Gamma-encoded sRGB in [0, 1].
 */
inline core::rgbf_t aces_filmic(const core::linear_rgbf_t& linear) {
  return operations::conversion::color_cast<core::rgbf_t>(
      core::linear_rgbf_t{aces_filmic_curve(static_cast<float>(linear.r())),
                          aces_filmic_curve(static_cast<float>(linear.g())),
                          aces_filmic_curve(static_cast<float>(linear.b()))});
}

/** @brief ACES filmic tone mapping for any registered colour model. */
template <typename Color>
inline core::rgbf_t aces_filmic(const Color& color) {
  return aces_filmic(operations::conversion::color_cast<core::linear_rgbf_t>(color));
}

}  // namespace colorcpp::algorithms::tonemap
