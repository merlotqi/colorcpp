/**
 * @file cri.hpp
 * @brief Colour Rendering Index (CIE 13.3-1995).
 *
 * Computes the general colour rendering index Ra (average of R1-R8) and the
 * special indices R1-R14 for a test illuminant. The reference illuminant is a
 * Planckian radiator below 5000 K and the CIE D-series daylight above it, as
 * recommended by CIE 15; the test samples are the CIE 1995 test colour
 * samples (TCS01-TCS14) and the colour differences are measured in CIE 1964
 * U*V*W* after a von Kries chromatic adaptation to the reference illuminant.
 */

#pragma once

#include <array>
#include <cmath>
#include <colorcpp/algorithms/color_temperature/planckian.hpp>
#include <colorcpp/algorithms/color_temperature/robertson.hpp>
#include <colorcpp/algorithms/light_quality/tcs.hpp>
#include <colorcpp/algorithms/spectral/illuminants.hpp>
#include <colorcpp/algorithms/spectral/integrate.hpp>
#include <colorcpp/algorithms/spectral/reflectance.hpp>
#include <colorcpp/algorithms/spectral/spd.hpp>
#include <cstddef>
#include <iterator>
#include <vector>

namespace colorcpp::algorithms::light_quality {

/**
 * @brief Colour rendering indices of a test illuminant.
 */
struct cri_rating {
  bool valid = false;         ///< True when the illuminant and CCT calculation are usable.
  float ra = 0.0f;            ///< General colour rendering index (R1-R8 average).
  std::array<float, 14> r{};  ///< Special indices R1-R14; r[8] is R9 (saturated red).

  /** @brief R9, the saturated red special index. */
  float r9() const { return r[8]; }

  /** @brief R13, the caucasian skin tone special index. */
  float r13() const { return r[12]; }
};

namespace details {

/** @brief CIE 1960 UCS chromaticity in double precision. */
struct ucs_uv {
  double u = 0.0;
  double v = 0.0;
};

inline ucs_uv xyz_to_uv(const core::xyz_t& xyz) {
  const double x = static_cast<double>(xyz.x());
  const double y = static_cast<double>(xyz.y());
  const double z = static_cast<double>(xyz.z());
  const double d = x + 15.0 * y + 3.0 * z;
  if (!(d > 0.0)) return {};
  return {4.0 * x / d, 6.0 * y / d};
}

/** @brief Planckian radiator sampled on the 360-830 nm / 5 nm grid. */
inline spectral::spd planck_spd(double cct) {
  std::vector<float> values;
  values.reserve(95);
  for (int nm = 360; nm <= 830; nm += 5) {
    const double lambda = static_cast<double>(nm) * 1e-9;
    const double radiance = color_temperature::details::PLANCK_C1 * std::pow(lambda, -5.0) /
                            std::expm1(color_temperature::details::PLANCK_C2 / (lambda * cct));
    values.push_back(static_cast<float>(radiance));
  }
  return spectral::spd(360.0f, 5.0f, std::move(values));
}

/** @brief CIE reference illuminant: Planckian below 5000 K, daylight above. */
inline spectral::spd reference_illuminant(float cct) {
  if (cct < 5000.0f) return planck_spd(static_cast<double>(cct));
  return spectral::illuminants::d_series(cct);
}

/** @brief One CIE 1995 test colour sample as a reflectance spd. */
inline spectral::spd tcs_sample(std::size_t index) {
  const auto& row = TCS_CIE1995[index];
  return spectral::spd(TCS_START_NM, TCS_STEP_NM, std::vector<float>(std::begin(row), std::end(row)));
}

// von Kries adaptation terms in CIE 1960 UCS (CIE 13.3-1995, eq. 5-7).
inline double c_term(double u, double v) { return (4.0 - u - 10.0 * v) / v; }
inline double d_term(double u, double v) { return (1.708 * v + 0.404 - 1.481 * u) / v; }

/** @brief CIE 1964 W* from Y in 0..100. */
inline double w_star(double y100) { return 25.0 * std::cbrt(y100) - 17.0; }

}  // namespace details

/**
 * @brief Colour rendering indices of a test illuminant SPD.
 *
 * @param test Illuminant spectral power distribution (any grid; sampled at the
 *             CIE 1931 2° CMF nodes).
 * @return Ra and R1-R14. `valid` is false when the illuminant has no usable positive Y or CCT.
 */
inline cri_rating colour_rendering_index(const spectral::spd& test) {
  const core::xyz_t test_xyz = spectral::spd_to_xyz(test);
  if (!(test_xyz.y() > 0.0f) || !std::isfinite(static_cast<double>(test_xyz.x())) ||
      !std::isfinite(static_cast<double>(test_xyz.y())) || !std::isfinite(static_cast<double>(test_xyz.z()))) {
    return {};
  }
  const details::ucs_uv test_uv = details::xyz_to_uv(test_xyz);
  if (!(test_uv.v > 0.0)) return {};
  const color_temperature::cct_duv cct =
      color_temperature::uv_to_cct_robertson1968(static_cast<float>(test_uv.u), static_cast<float>(test_uv.v));
  if (!std::isfinite(static_cast<double>(cct.cct)) || !(cct.cct > 0.0f)) return {};

  const spectral::spd reference = details::reference_illuminant(cct.cct);
  const core::xyz_t ref_xyz = spectral::spd_to_xyz(reference);
  const details::ucs_uv ref_uv = details::xyz_to_uv(ref_xyz);
  if (!(ref_uv.v > 0.0)) return {};

  const double c_t = details::c_term(test_uv.u, test_uv.v);
  const double d_t = details::d_term(test_uv.u, test_uv.v);
  const double c_r = details::c_term(ref_uv.u, ref_uv.v);
  const double d_r = details::d_term(ref_uv.u, ref_uv.v);
  const double c_ratio = c_t != 0.0 ? c_r / c_t : 1.0;
  const double d_ratio = d_t != 0.0 ? d_r / d_t : 1.0;

  cri_rating rating;
  double sum = 0.0;
  for (std::size_t i = 0; i < details::TCS_COUNT; ++i) {
    const spectral::spd sample = details::tcs_sample(i);
    const core::xyz_t xyz_t = spectral::reflectance_to_xyz(sample, test);
    const core::xyz_t xyz_r = spectral::reflectance_to_xyz(sample, reference);
    const details::ucs_uv uv_t = details::xyz_to_uv(xyz_t);
    const details::ucs_uv uv_r = details::xyz_to_uv(xyz_r);

    double u_adapted = uv_t.u;
    double v_adapted = uv_t.v;
    if (uv_t.v != 0.0) {
      const double c_s = details::c_term(uv_t.u, uv_t.v);
      const double d_s = details::d_term(uv_t.u, uv_t.v);
      const double denom = 16.518 + 1.481 * c_ratio * c_s - d_ratio * d_s;
      if (denom != 0.0) {
        u_adapted = (10.872 + 0.404 * c_ratio * c_s - 4.0 * d_ratio * d_s) / denom;
        v_adapted = 5.52 / denom;
      }
    }

    const double w_t = details::w_star(static_cast<double>(xyz_t.y()));
    const double w_r = details::w_star(static_cast<double>(xyz_r.y()));
    const double du = 13.0 * w_t * (u_adapted - ref_uv.u) - 13.0 * w_r * (uv_r.u - ref_uv.u);
    const double dv = 13.0 * w_t * (v_adapted - ref_uv.v) - 13.0 * w_r * (uv_r.v - ref_uv.v);
    const double dw = w_t - w_r;
    const double delta_e = std::sqrt(du * du + dv * dv + dw * dw);

    rating.r[i] = static_cast<float>(100.0 - 4.6 * delta_e);
    if (i < 8) sum += rating.r[i];
  }
  rating.ra = static_cast<float>(sum / 8.0);
  rating.valid = true;
  return rating;
}

/** @brief General colour rendering index Ra of a test illuminant. */
inline float colour_rendering_index_ra(const spectral::spd& test) { return colour_rendering_index(test).ra; }

}  // namespace colorcpp::algorithms::light_quality
