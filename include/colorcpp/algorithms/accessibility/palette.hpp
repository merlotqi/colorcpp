/**
 * @file palette.hpp
 * @brief Colour-vision-deficiency palette checks and contrast-targeted text.
 */

#pragma once

#include <algorithm>
#include <colorcpp/algorithms/accessibility/wcag.hpp>
#include <colorcpp/algorithms/delta_e.hpp>
#include <colorcpp/algorithms/vision/achromatopsia.hpp>
#include <colorcpp/algorithms/vision/deuteranopia.hpp>
#include <colorcpp/algorithms/vision/protanopia.hpp>
#include <colorcpp/algorithms/vision/tritanopia.hpp>
#include <colorcpp/core/core.hpp>
#include <colorcpp/operations/conversion.hpp>
#include <vector>

namespace colorcpp::algorithms::accessibility {

/** @brief Supported colour-vision-deficiency simulations. */
enum class cvd_type {
  protanopia,
  deuteranopia,
  tritanopia,
  achromatopsia
};

/** @brief Apply a CVD simulation to any registered colour model. */
template <typename Color>
Color simulate_cvd(const Color& color, cvd_type type) {
  switch (type) {
    case cvd_type::protanopia:
      return vision::simulate_protanopia(color);
    case cvd_type::deuteranopia:
      return vision::simulate_deuteranopia(color);
    case cvd_type::tritanopia:
      return vision::simulate_tritanopia(color);
    case cvd_type::achromatopsia:
      return vision::simulate_achromatopsia(color);
  }
  return color;
}

/**
 * @brief ΔE2000 between two colours as seen with a given CVD.
 */
template <typename ColorA, typename ColorB>
float cvd_distance(const ColorA& a, const ColorB& b, cvd_type type) {
  return delta_e::delta_e_2000(simulate_cvd(a, type), simulate_cvd(b, type));
}

/**
 * @brief True when two colours stay distinguishable under every common CVD.
 *
 * @param threshold Minimum ΔE2000 under each simulation (10 is a practical
 *                  palette-separation threshold; 2.3 is about one JND).
 */
template <typename ColorA, typename ColorB>
bool is_cvd_distinguishable(const ColorA& a, const ColorB& b, float threshold = 10.0f) {
  for (cvd_type type : {cvd_type::protanopia, cvd_type::deuteranopia, cvd_type::tritanopia, cvd_type::achromatopsia}) {
    if (cvd_distance(a, b, type) < threshold) return false;
  }
  return true;
}

/** @brief True when every pair in a palette stays distinguishable under all CVDs. */
template <typename Color>
bool is_cvd_safe_palette(const std::vector<Color>& palette, float threshold = 10.0f) {
  for (std::size_t i = 0; i < palette.size(); ++i) {
    for (std::size_t j = i + 1; j < palette.size(); ++j) {
      if (!is_cvd_distinguishable(palette[i], palette[j], threshold)) return false;
    }
  }
  return true;
}

/**
 * @brief Text colour that reaches a WCAG contrast ratio against a background.
 *
 * Blends the background towards black or white (whichever direction can reach
 * the target) in linear light and returns the first blend meeting
 * @p target_ratio. When the target is unreachable (for example 7:1 on a
 * mid-grey background) the best available extreme is returned.
 */
template <typename Color>
core::rgb8_t foreground_for(const Color& background, float target_ratio = 4.5f) {
  using namespace operations::conversion;
  const core::linear_rgbf_t bg = color_cast<core::linear_rgbf_t>(background);

  const float ratio_to_black = contrast_ratio(background, constants::black);
  const float ratio_to_white = contrast_ratio(background, constants::white);
  const bool use_black = ratio_to_black >= ratio_to_white;
  const float best = std::max(ratio_to_black, ratio_to_white);
  if (best < target_ratio) {
    return use_black ? core::rgb8_t{0, 0, 0} : core::rgb8_t{255, 255, 255};
  }

  const float target_l = use_black ? 0.0f : 1.0f;
  auto blended = [&](float t) {
    return core::linear_rgbf_t{static_cast<float>(bg.r()) + (target_l - static_cast<float>(bg.r())) * t,
                               static_cast<float>(bg.g()) + (target_l - static_cast<float>(bg.g())) * t,
                               static_cast<float>(bg.b()) + (target_l - static_cast<float>(bg.b())) * t};
  };

  float lo = 0.0f;
  float hi = 1.0f;
  for (int i = 0; i < 24; ++i) {
    const float mid = 0.5f * (lo + hi);
    if (contrast_ratio(blended(mid), background) >= target_ratio) {
      hi = mid;
    } else {
      lo = mid;
    }
  }
  // Quantisation to 8 bits can lose a little contrast, so walk further
  // towards the extreme until the stored colour meets the target.
  float t = hi;
  while (t < 1.0f && contrast_ratio(color_cast<core::rgb8_t>(blended(t)), background) < target_ratio) {
    t = std::min(1.0f, t + 0.01f);
  }
  return color_cast<core::rgb8_t>(blended(t));
}

}  // namespace colorcpp::algorithms::accessibility
