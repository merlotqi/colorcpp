/**
 * @file metamerism.hpp
 * @brief Metamerism indices: illuminant metamerism and observer metamerism.
 *
 * A metameric pair matches under one viewing condition and mismatches under
 * another. CIE 15:2004 measures that mismatch as a CIELAB colour difference:
 * the special metamerism index for a change of illuminant is the colour
 * difference of the pair under the test illuminant, and the analogous index
 * for a change of observer uses two CIE standard observers under one
 * illuminant. Both are reported together with the reference difference so the
 * caller can see whether the pair really matches under the reference.
 */

#pragma once

#include <array>
#include <cmath>
#include <colorcpp/algorithms/spectral/cmf.hpp>
#include <colorcpp/algorithms/spectral/integrate.hpp>
#include <colorcpp/algorithms/spectral/reflectance.hpp>
#include <colorcpp/algorithms/spectral/spd.hpp>
#include <colorcpp/core/xyz.hpp>

namespace colorcpp::algorithms::light_quality {

/**
 * @brief Colour difference of a sample pair under two viewing conditions.
 */
struct metamerism_result {
  bool valid = false;              ///< True when both viewing conditions produced finite Lab values.
  float index = 0.0f;              ///< Metamerism index (test difference minus reference difference).
  float delta_e_reference = 0.0f;  ///< CIELAB dE*ab of the pair under the reference condition.
  float delta_e_test = 0.0f;       ///< CIELAB dE*ab of the pair under the test condition.
};

namespace details {

/** @brief Normalize an illuminant tristimulus value to CIE Y = 100. */
inline core::xyz_t white_y100(const core::xyz_t& xyz) {
  const double y = static_cast<double>(xyz.y());
  if (!(y > 0.0)) return core::xyz_t{0.0f, 0.0f, 0.0f};
  const double scale = 100.0 / y;
  return core::xyz_t{static_cast<float>(xyz.x() * scale), 100.0f,
                     static_cast<float>(xyz.z() * scale)};
}

/** @brief CIELAB coordinates of a tristimulus value relative to a white point. */
inline std::array<double, 3> lab(const core::xyz_t& xyz, const core::xyz_t& white) {
  const auto f = [](double t) { return t > 0.008856 ? std::cbrt(t) : 7.787 * t + 16.0 / 116.0; };

  const double xw = static_cast<double>(white.x());
  const double yw = static_cast<double>(white.y());
  const double zw = static_cast<double>(white.z());
  if (!(xw > 0.0 && yw > 0.0 && zw > 0.0)) return {0.0, 0.0, 0.0};

  const double fx = f(static_cast<double>(xyz.x()) / xw);
  const double fy = f(static_cast<double>(xyz.y()) / yw);
  const double fz = f(static_cast<double>(xyz.z()) / zw);
  return {116.0 * fy - 16.0, 500.0 * (fx - fy), 200.0 * (fy - fz)};
}

/** @brief CIELAB dE*ab between two samples under one illuminant and observer. */
inline double delta_e_ab(const spectral::spd& sample_a, const spectral::spd& sample_b, const spectral::spd& illuminant,
                         spectral::observer obs) {
  // Reflectance tristimulus values use CIE Y = 100; normalize the illuminant
  // white to the same scale before computing CIELAB ratios.
  const core::xyz_t white = white_y100(spectral::spd_to_xyz(illuminant, obs));
  const auto lab_a = lab(spectral::reflectance_to_xyz(sample_a, illuminant, obs), white);
  const auto lab_b = lab(spectral::reflectance_to_xyz(sample_b, illuminant, obs), white);
  const double dl = lab_a[0] - lab_b[0];
  const double da = lab_a[1] - lab_b[1];
  const double db = lab_a[2] - lab_b[2];
  return std::sqrt(dl * dl + da * da + db * db);
}

}  // namespace details

/**
 * @brief Special metamerism index for a change of illuminant (CIE 15:2004).
 *
 * @param reference Reference illuminant, for example CIE D65.
 * @param test Test illuminant, for example CIE illuminant A.
 * @param sample_a First member of the metameric pair.
 * @param sample_b Second member of the metameric pair.
 * @param obs Standard observer, the CIE 1964 10 degree observer by default.
 * @return The pair's colour difference under both illuminants and their
 *         difference (the metamerism index). A pair that already mismatches
 *         under the reference simply reports that difference as well; CIE
 *         metamerism indices assume the pair matches there.
 */
inline metamerism_result metamerism_index(const spectral::spd& reference, const spectral::spd& test,
                                          const spectral::spd& sample_a, const spectral::spd& sample_b,
                                          spectral::observer obs = spectral::observer::cie_1964_10deg) {
  metamerism_result result;
  const core::xyz_t ref_white = spectral::spd_to_xyz(reference, obs);
  const core::xyz_t test_white = spectral::spd_to_xyz(test, obs);
  if (!(ref_white.y() > 0.0f) || !(test_white.y() > 0.0f)) return result;
  result.delta_e_reference = static_cast<float>(details::delta_e_ab(sample_a, sample_b, reference, obs));
  result.delta_e_test = static_cast<float>(details::delta_e_ab(sample_a, sample_b, test, obs));
  if (!std::isfinite(result.delta_e_reference) || !std::isfinite(result.delta_e_test)) return result;
  result.index = result.delta_e_test - result.delta_e_reference;
  result.valid = std::isfinite(result.index);
  return result;
}

/**
 * @brief Observer metamerism: the pair's colour difference seen by two observers.
 *
 * @param illuminant Shared illuminant.
 * @param sample_a First member of the pair.
 * @param sample_b Second member of the pair.
 * @param observer_a First observer (CIE 1931 2 degree by default).
 * @param observer_b Second observer (CIE 1964 10 degree by default).
 * @return The pair's colour difference for each observer and their difference.
 */
inline metamerism_result observer_metamerism_index(const spectral::spd& illuminant, const spectral::spd& sample_a,
                                                   const spectral::spd& sample_b,
                                                   spectral::observer observer_a = spectral::observer::cie_1931_2deg,
                                                   spectral::observer observer_b = spectral::observer::cie_1964_10deg) {
  metamerism_result result;
  const core::xyz_t white_a = spectral::spd_to_xyz(illuminant, observer_a);
  const core::xyz_t white_b = spectral::spd_to_xyz(illuminant, observer_b);
  if (!(white_a.y() > 0.0f) || !(white_b.y() > 0.0f)) return result;
  result.delta_e_reference = static_cast<float>(details::delta_e_ab(sample_a, sample_b, illuminant, observer_a));
  result.delta_e_test = static_cast<float>(details::delta_e_ab(sample_a, sample_b, illuminant, observer_b));
  if (!std::isfinite(result.delta_e_reference) || !std::isfinite(result.delta_e_test)) return result;
  result.index = result.delta_e_test - result.delta_e_reference;
  result.valid = std::isfinite(result.index);
  return result;
}

}  // namespace colorcpp::algorithms::light_quality
