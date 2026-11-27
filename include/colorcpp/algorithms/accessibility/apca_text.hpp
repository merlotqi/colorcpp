/**
 * @file apca_text.hpp
 * @brief APCA-based text sizing and readability checks.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <colorcpp/algorithms/accessibility/apca.hpp>

namespace colorcpp::algorithms::accessibility {

/** @brief Absolute APCA Lc values recommended for common text roles. */
enum class apca_level : int {
  non_text = 30,      ///< Non-text elements and disabled controls.
  large_headline = 45,///< Large headlines.
  large_text = 60,    ///< Large or bold text.
  body_text = 75,     ///< Minimum for body text.
  preferred_body = 90 ///< Preferred body text contrast.
};

/**
 * @brief Minimum font size in pixels for a given APCA Lc and font weight.
 *
 * Approximate model fitted to the APCA guidance for weight 400: 16 px at
 * Lc 75 and the size doubling for every 30 Lc (about 11.3 px at Lc 90,
 * 22.6 px at Lc 60 and 32 px at Lc 45). Heavier weights allow smaller text,
 * so the result scales with sqrt(400/weight). Values are clamped to [8, 96] px.
 *
 * @param lc     Absolute APCA contrast (use std::fabs of apca_contrast).
 * @param weight CSS-style font weight in [100, 900].
 */
inline float apca_min_font_size_px(float lc, float weight = 400.0f) {
  const float w = std::clamp(weight, 100.0f, 900.0f);
  const float size = 16.0f * std::pow(2.0f, (75.0f - lc) / 30.0f) * std::sqrt(400.0f / w);
  return std::clamp(size, 8.0f, 96.0f);
}

/**
 * @brief APCA Lc required for text of a given size and weight.
 *
 * Inverse of apca_min_font_size_px, so apca_required_lc(apca_min_font_size_px(lc))
 * returns @p lc.
 */
inline float apca_required_lc(float font_size_px, float weight = 400.0f) {
  const float w = std::clamp(weight, 100.0f, 900.0f);
  const float size = std::clamp(font_size_px, 8.0f, 96.0f);
  return 75.0f - 30.0f * std::log2(size / 16.0f) - 15.0f * std::log2(400.0f / w);
}

/**
 * @brief True when a text/background pair is readable at the given size.
 *
 * @param text         Text colour.
 * @param background   Background colour.
 * @param font_size_px Rendered font size in pixels.
 * @param weight       Font weight in [100, 900].
 * @param margin       Extra Lc required on top of the baseline.
 */
template <typename ColorA, typename ColorB>
bool apca_readable(const ColorA& text, const ColorB& background, float font_size_px, float weight = 400.0f,
                   float margin = 0.0f) {
  return std::fabs(apca_contrast(text, background)) >= apca_required_lc(font_size_px, weight) + margin;
}

/**
 * @brief True when a text/background pair reaches an APCA role level.
 */
template <typename ColorA, typename ColorB>
bool apca_meets_level(const ColorA& text, const ColorB& background, apca_level level) {
  return std::fabs(apca_contrast(text, background)) >= static_cast<float>(level);
}

}  // namespace colorcpp::algorithms::accessibility
