/**
 * @file reinhard.hpp
 * @brief Reinhard tone mapping (Reinhard et al., 2002).
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <colorcpp/core/linear_rgb.hpp>
#include <colorcpp/core/rgb.hpp>
#include <colorcpp/operations/conversion.hpp>
#include <stdexcept>

namespace colorcpp::algorithms::tonemap {

namespace details {

/** @brief Rec. 709 relative luminance of a linear sRGB colour. */
inline float linear_luminance(const core::linear_rgbf_t& c) {
  return 0.2126f * static_cast<float>(c.r()) + 0.7152f * static_cast<float>(c.g()) +
         0.0722f * static_cast<float>(c.b());
}

}  // namespace details

/**
 * @brief Reinhard tone mapping with optional exposure and extended white point.
 *
 * Applies L/(1+L) to the luminance and scales the RGB channels by the same
 * ratio, which preserves hue and saturation. With a non-zero @p white_point the
 * extended curve L*(1+L/W^2)/(1+L) is used so that luminance @p white_point
 * maps to 1.
 *
 * @param linear       Scene-linear sRGB (values may exceed 1).
 * @param exposure     Multiplier applied before mapping.
 * @param white_point  Luminance that should map to white (0 selects the basic curve).
 * @return Gamma-encoded sRGB in [0, 1].
 * @throws std::invalid_argument if inputs are non-finite or exposure/white point is negative.
 */
inline core::rgbf_t reinhard(const core::linear_rgbf_t& linear, float exposure = 1.0f, float white_point = 0.0f) {
  const float r_in = static_cast<float>(linear.r());
  const float g_in = static_cast<float>(linear.g());
  const float b_in = static_cast<float>(linear.b());
  if (!std::isfinite(r_in) || !std::isfinite(g_in) || !std::isfinite(b_in) || !std::isfinite(exposure) ||
      !std::isfinite(white_point) || exposure < 0.0f || white_point < 0.0f) {
    throw std::invalid_argument(
        "colorcpp: Reinhard inputs must be finite; exposure and white_point must be non-negative");
  }
  const float r = std::max(static_cast<float>(linear.r()) * exposure, 0.0f);
  const float g = std::max(static_cast<float>(linear.g()) * exposure, 0.0f);
  const float b = std::max(static_cast<float>(linear.b()) * exposure, 0.0f);
  const float l = details::linear_luminance(core::linear_rgbf_t{r, g, b});

  float mapped = 0.0f;
  if (white_point > 0.0f) {
    const float w2 = white_point * white_point;
    mapped = l * (1.0f + l / w2) / (1.0f + l);
  } else {
    mapped = l / (1.0f + l);
  }
  const float scale = l > 1e-8f ? mapped / l : 0.0f;
  return operations::conversion::color_cast<core::rgbf_t>(core::linear_rgbf_t{r * scale, g * scale, b * scale});
}

}  // namespace colorcpp::algorithms::tonemap
