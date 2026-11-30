/**
 * @file bt2390.hpp
 * @brief ITU-R BT.2390 electro-electrical transfer function (EETF).
 *
 * The EETF maps a PQ-encoded HDR signal onto the peak luminance of a target
 * display: a 1:1 segment up to a knee, followed by a Hermite roll-off that
 * reaches the target peak with zero slope. PQ codes are absolute, so the
 * source and target peaks are passed in nits (0..10000).
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <colorcpp/core/rec2100.hpp>
#include <stdexcept>

namespace colorcpp::algorithms::tonemap {

namespace details {

constexpr float kPqM1 = 2610.0f / 16384.0f;
constexpr float kPqM2 = 2523.0f / 4096.0f * 128.0f;
constexpr float kPqC1 = 3424.0f / 4096.0f;
constexpr float kPqC2 = 2413.0f / 4096.0f * 32.0f;
constexpr float kPqC3 = 2392.0f / 4096.0f * 32.0f;

/** @brief ST 2084 EOTF: PQ code [0,1] to linear [0,1] of 10000 nits. */
inline float pq_eotf(float code) {
  const float e = std::clamp(code, 0.0f, 1.0f);
  const float p = std::pow(e, 1.0f / kPqM2);
  const float numerator = std::max(p - kPqC1, 0.0f);
  const float denominator = kPqC2 - kPqC3 * p;
  if (!(denominator > 0.0f)) return 1.0f;
  return std::pow(numerator / denominator, 1.0f / kPqM1);
}

/** @brief ST 2084 inverse EOTF: linear [0,1] of 10000 nits to PQ code. */
inline float pq_oetf(float linear) {
  const float y = std::clamp(linear, 0.0f, 1.0f);
  const float p = std::pow(y, kPqM1);
  return std::pow((kPqC1 + kPqC2 * p) / (1.0f + kPqC3 * p), kPqM2);
}

}  // namespace details

/**
 * @brief BT.2390 EETF on a PQ code value.
 *
 * Knee KS = 1.5*PQ(target_peak) - 0.5*PQ(source_peak); below the knee the
 * signal is passed through, above it a Hermite spline maps [KS, source_peak]
 * onto [KS, target_peak]. A non-zero target black lifts the black level with a
 * fourth-order term, as in BT.2390.
 *
 * @param pq_code          Absolute PQ code of the input luminance.
 * @param source_peak_nits Content peak luminance in nits (1000 for typical HDR10).
 * @param target_peak_nits Target display peak in nits (100 for SDR).
 * @param target_black_nits Target display black in nits (0 for OLED).
 * @return Absolute PQ code of the mapped luminance.
 * @throws std::invalid_argument if pq_code or any peak is non-finite or out of range.
 */
inline float bt2390_eetf(float pq_code, float source_peak_nits, float target_peak_nits,
                         float target_black_nits = 0.0f) {
  if (!std::isfinite(pq_code) || !std::isfinite(source_peak_nits) || !std::isfinite(target_peak_nits) ||
      !std::isfinite(target_black_nits) || source_peak_nits <= 0.0f || source_peak_nits > 10000.0f ||
      target_peak_nits < 0.0f || target_peak_nits > 10000.0f || target_black_nits < 0.0f ||
      target_black_nits > 10000.0f) {
    throw std::invalid_argument("colorcpp: BT.2390 peaks must be finite; source peak must be (0, 10000] nits");
  }
  const float source = details::pq_oetf(std::clamp(source_peak_nits, 0.0f, 10000.0f) / 10000.0f);
  const float target = details::pq_oetf(std::clamp(target_peak_nits, 0.0f, 10000.0f) / 10000.0f);
  const float e = std::clamp(pq_code, 0.0f, 1.0f);
  const float ks = 1.5f * target - 0.5f * source;

  float mapped = e;
  if (e >= ks) {
    if (source <= ks) {
      mapped = target;
    } else {
      const float t = (e - ks) / (source - ks);
      const float t2 = t * t;
      const float t3 = t2 * t;
      mapped = (2.0f * t3 - 3.0f * t2 + 1.0f) * ks + (t3 - 2.0f * t2 + t) * (source - ks) +
               (-2.0f * t3 + 3.0f * t2) * target;
    }
  }

  const float black = details::pq_oetf(std::clamp(target_black_nits, 0.0f, 10000.0f) / 10000.0f);
  const float d = 1.0f - mapped;
  const float d2 = d * d;
  return mapped + black * d2 * d2;
}

/** @brief BT.2390 EETF expressed in nits (0..10000). */
inline float bt2390_eetf_nits(float luminance_nits, float source_peak_nits, float target_peak_nits,
                              float target_black_nits = 0.0f) {
  const float code = details::pq_oetf(std::clamp(luminance_nits, 0.0f, 10000.0f) / 10000.0f);
  return details::pq_eotf(bt2390_eetf(code, source_peak_nits, target_peak_nits, target_black_nits)) * 10000.0f;
}

/**
 * @brief BT.2390 EETF applied per channel to a Rec.2100 PQ colour.
 *
 * The channels are absolute PQ codes; the EETF is applied to each one, which
 * mirrors the per-channel EETF definition in BT.2390.
 */
inline core::rec2100_pq_rgbf_t bt2390(const core::rec2100_pq_rgbf_t& pq_color, float source_peak_nits,
                                      float target_peak_nits, float target_black_nits = 0.0f) {
  return core::rec2100_pq_rgbf_t{
      bt2390_eetf(static_cast<float>(pq_color.r()), source_peak_nits, target_peak_nits, target_black_nits),
      bt2390_eetf(static_cast<float>(pq_color.g()), source_peak_nits, target_peak_nits, target_black_nits),
      bt2390_eetf(static_cast<float>(pq_color.b()), source_peak_nits, target_peak_nits, target_black_nits)};
}

}  // namespace colorcpp::algorithms::tonemap
