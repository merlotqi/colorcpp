/**
 * @file tm30.hpp
 * @brief IES TM-30 colour fidelity (Rf) and gamut (Rg) indices.
 *
 * TM-30 evaluates colour rendition by comparing the appearance of a set of
 * reflectance samples under a test illuminant with their appearance under a
 * reference illuminant of the same correlated colour temperature, in
 * CAM02-UCS (Rf = 100 - 6.73 * mean dE', hue-bin scores Rcs = 100 - 3.3 *
 * mean dE', gamut index Rg from the ratio of the CAM02-UCS gamut areas).
 *
 * The IES publishes 99 colour evaluation samples (CES) as part of TM-30; that
 * data set is copyrighted and is therefore not bundled with this library. The
 * caller supplies the samples, which also makes it possible to evaluate custom
 * sample sets. The reference illuminant is generated internally: a Planckian
 * radiator at or below 4000 K, a CIE D-series daylight at or above 5000 K and
 * a linear mixture in between, as specified by TM-30.
 *
 * Colour differences are measured with the CIE 1964 10 degree observer, as
 * required by TM-30 for object colours.
 */

#pragma once

#include <array>
#include <cmath>
#include <colorcpp/algorithms/appearance/cam02.hpp>
#include <colorcpp/algorithms/color_temperature/robertson.hpp>
#include <colorcpp/algorithms/light_quality/cri.hpp>
#include <colorcpp/algorithms/spectral/illuminants.hpp>
#include <colorcpp/algorithms/spectral/integrate.hpp>
#include <colorcpp/algorithms/spectral/reflectance.hpp>
#include <colorcpp/algorithms/spectral/spd.hpp>
#include <cstddef>
#include <vector>

namespace colorcpp::algorithms::light_quality {

/** @brief Number of hue bins used by TM-30. */
inline constexpr std::size_t tm30_hue_bins = 16;

/**
 * @brief TM-30 rating of a test illuminant.
 */
struct tm30_rating {
  bool valid = false;                      ///< True when the illuminant and sample set are usable.
  bool rg_valid = false;                   ///< True when enough hue coverage exists to form Rg.
  float rf = 0.0f;                         ///< Fidelity index Rf (100 for the reference).
  std::array<float, tm30_hue_bins> rcs{};  ///< Hue-bin fidelity Rcs,h1..Rcs,h16.
  float rg = 0.0f;                         ///< Gamut index Rg (100 for the reference).
  float mean_delta_e = 0.0f;               ///< Mean CAM02-UCS colour difference dE'.
};

namespace details {

/** @brief Rescale an SPD so that its CIE Y is 100 (TM-30 normalisation). */
inline spectral::spd normalized_to_y100(const spectral::spd& s, spectral::observer obs) {
  const double y = spectral::spd_to_xyz(s, obs).y();
  if (!(y > 0.0)) return s;
  const double k = 100.0 / y;
  std::vector<float> values;
  values.reserve(s.values.size());
  for (const float v : s.values) values.push_back(static_cast<float>(static_cast<double>(v) * k));
  return spectral::spd(s.start_nm, s.step_nm, std::move(values));
}

/**
 * @brief TM-30 reference illuminant for a correlated colour temperature.
 *
 * Planckian at or below 4000 K, daylight at or above 5000 K, and a linear
 * mixture of the two in between (TM-30-15, section 3.3), sampled on the
 * 360-830 nm / 5 nm grid used by the CMF tables.
 */
inline spectral::spd tm30_reference_illuminant(float cct) {
  if (cct <= 4000.0f) return planck_spd(static_cast<double>(cct));
  if (std::abs(static_cast<double>(cct) - 6504.0) < 20.0) {
    return spectral::illuminants::d65();
  }
  if (cct >= 5000.0f) return spectral::illuminants::d_series(cct);

  const double w = (5000.0 - static_cast<double>(cct)) / 1000.0;  // Planckian weight
  spectral::spd p = planck_spd(static_cast<double>(cct));
  const spectral::spd d = spectral::illuminants::d_series(cct);

  // TM-30 interpolates between reference spectra on a common scale.
  // The D-series is conventionally sampled with S(560 nm) = 100, while a
  // Planckian radiator has notional absolute radiance units.  Normalise the
  // Planckian to the same anchor before interpolation.
  const float p560 = p.sample(560.0f);
  if (p560 > 0.0f && std::isfinite(static_cast<double>(p560))) {
    std::vector<float> planck_values;
    planck_values.reserve(p.values.size());
    const double scale = 100.0 / static_cast<double>(p560);
    for (const float v : p.values) {
      planck_values.push_back(static_cast<float>(static_cast<double>(v) * scale));
    }
    p = spectral::spd(p.start_nm, p.step_nm, std::move(planck_values));
  }
  std::vector<float> values;
  values.reserve(95);
  for (int nm = 360; nm <= 830; nm += 5) {
    const double v = w * p.sample(static_cast<float>(nm)) + (1.0 - w) * d.sample(static_cast<float>(nm));
    values.push_back(static_cast<float>(v));
  }
  return spectral::spd(360.0f, 5.0f, std::move(values));
}

/** @brief CIE 1960 UCS chromaticity of a tristimulus value. */
inline ucs_uv white_uv(const core::xyz_t& xyz) { return xyz_to_uv(xyz); }

/** @brief Normalise a tristimulus value so that Y = 1 (CIECAM02 white point). */
inline core::xyz_t unit_white(const core::xyz_t& xyz) {
  const double y = static_cast<double>(xyz.y());
  if (!(y > 0.0)) return core::xyz_t{0.0f, 1.0f, 0.0f};
  return core::xyz_t{static_cast<float>(static_cast<double>(xyz.x()) / y), 1.0f,
                     static_cast<float>(static_cast<double>(xyz.z()) / y)};
}

/** @brief Twice the signed polygon area (shoelace formula). */
inline double shoelace(const std::vector<std::array<double, 2>>& points) {
  if (points.size() < 3) return 0.0;
  double sum = 0.0;
  for (std::size_t i = 0; i < points.size(); ++i) {
    const auto& p = points[i];
    const auto& q = points[(i + 1) % points.size()];
    sum += p[0] * q[1] - q[0] * p[1];
  }
  return std::abs(sum);
}

}  // namespace details

/**
 * @brief Evaluate a test illuminant with the TM-30 indices.
 *
 * @param illuminant Illuminant spectral power distribution (any regular grid).
 * @param samples Reflectance samples (any grid); TM-30 itself uses the 99 IES
 *                CES, which the caller must supply.
 * @param La Adapted luminance in cd/m^2 for the CAM02 viewing conditions.
 * @param Yb Background luminance factor for the CAM02 viewing conditions.
 * @return Rf, the 16 hue-bin Rcs values and Rg. `valid` is false for empty or
 *         degenerate inputs. `rg_valid` is false unless at least three hue bins
 *         provide enough coverage to form a polygon.
 */
inline tm30_rating tm30_index(const spectral::spd& illuminant, const std::vector<spectral::spd>& samples,
                              float La = 100.0f, float Yb = 0.2f) {
  constexpr spectral::observer obs = spectral::observer::cie_1964_10deg;

  tm30_rating rating{};
  if (samples.empty()) return rating;
  if (!std::isfinite(static_cast<double>(La)) || La < 0.0f || !std::isfinite(static_cast<double>(Yb)) || Yb <= 0.0f ||
      Yb > 1.0f) {
    return rating;
  }

  const spectral::spd test = details::normalized_to_y100(illuminant, obs);
  const core::xyz_t test_white = spectral::spd_to_xyz(test, obs);
  if (!(test_white.y() > 0.0f) || !std::isfinite(static_cast<double>(test_white.x())) ||
      !std::isfinite(static_cast<double>(test_white.y())) || !std::isfinite(static_cast<double>(test_white.z()))) {
    return rating;
  }
  const details::ucs_uv uv = details::white_uv(test_white);
  if (!(uv.v > 0.0)) return rating;
  const color_temperature::cct_duv cct =
      color_temperature::uv_to_cct_robertson1968(static_cast<float>(uv.u), static_cast<float>(uv.v));
  if (!std::isfinite(static_cast<double>(cct.cct)) || !(cct.cct > 0.0f)) return rating;

  spectral::spd reference = details::normalized_to_y100(details::tm30_reference_illuminant(cct.cct), obs);
  const spectral::spd d65 = details::normalized_to_y100(spectral::illuminants::d65(), obs);
  const core::xyz_t d65_white = spectral::spd_to_xyz(d65, obs);
  const details::ucs_uv d65_uv = details::white_uv(d65_white);
  if (std::abs(uv.u - d65_uv.u) < 1e-4 && std::abs(uv.v - d65_uv.v) < 1e-4) {
    reference = d65;
  }
  const core::xyz_t reference_white = spectral::spd_to_xyz(reference, obs);
  if (!(reference_white.y() > 0.0f) || !std::isfinite(static_cast<double>(reference_white.x())) ||
      !std::isfinite(static_cast<double>(reference_white.y())) ||
      !std::isfinite(static_cast<double>(reference_white.z()))) {
    return rating;
  }

  const appearance::cam02_viewing_conditions vc_test =
      appearance::cam02_viewing_conditions::create(details::unit_white(test_white), La, Yb);
  const appearance::cam02_viewing_conditions vc_ref =
      appearance::cam02_viewing_conditions::create(details::unit_white(reference_white), La, Yb);

  std::array<double, tm30_hue_bins> de_sum{};
  std::array<std::size_t, tm30_hue_bins> de_count{};
  std::array<std::array<double, 2>, tm30_hue_bins> test_centres{};
  std::array<std::array<double, 2>, tm30_hue_bins> ref_centres{};
  std::array<std::size_t, tm30_hue_bins> centre_count{};

  double total_de = 0.0;
  for (const spectral::spd& sample : samples) {
    const core::xyz_t xyz_test = spectral::reflectance_to_xyz(sample, test, obs);
    const core::xyz_t xyz_ref = spectral::reflectance_to_xyz(sample, reference, obs);

    // reflectance_to_xyz returns CIE Y = 100 for a perfect diffuser; CAM02
    // expects the library's relative Y = 1 convention.
    const core::xyz_t xyz_test_relative(static_cast<float>(xyz_test.x() / 100.0f),
                                        static_cast<float>(xyz_test.y() / 100.0f),
                                        static_cast<float>(xyz_test.z() / 100.0f));
    const core::xyz_t xyz_ref_relative(static_cast<float>(xyz_ref.x() / 100.0f),
                                       static_cast<float>(xyz_ref.y() / 100.0f),
                                       static_cast<float>(xyz_ref.z() / 100.0f));
    const appearance::cam02_spec spec_test = appearance::xyz_to_cam02(xyz_test_relative, vc_test);
    const appearance::cam02_spec spec_ref = appearance::xyz_to_cam02(xyz_ref_relative, vc_ref);
    const appearance::cam02_ucs ucs_test = appearance::cam02_to_ucs(spec_test);
    const appearance::cam02_ucs ucs_ref = appearance::cam02_to_ucs(spec_ref);

    const double dj = static_cast<double>(ucs_test.j_prime) - static_cast<double>(ucs_ref.j_prime);
    const double da = static_cast<double>(ucs_test.a_prime) - static_cast<double>(ucs_ref.a_prime);
    const double db = static_cast<double>(ucs_test.b_prime) - static_cast<double>(ucs_ref.b_prime);
    const double de = std::sqrt(dj * dj + da * da + db * db);

    // Hue bins are defined by the hue of the sample under the reference
    // illuminant, so the binning does not shift with the test illuminant.
    const double hue = static_cast<double>(spec_ref.h);
    std::size_t bin = static_cast<std::size_t>(hue / (360.0 / static_cast<double>(tm30_hue_bins)));
    if (bin >= tm30_hue_bins) bin = tm30_hue_bins - 1;

    de_sum[bin] += de;
    ++de_count[bin];
    test_centres[bin][0] += static_cast<double>(ucs_test.a_prime);
    test_centres[bin][1] += static_cast<double>(ucs_test.b_prime);
    ref_centres[bin][0] += static_cast<double>(ucs_ref.a_prime);
    ref_centres[bin][1] += static_cast<double>(ucs_ref.b_prime);
    ++centre_count[bin];
    total_de += de;
  }

  rating.mean_delta_e = static_cast<float>(total_de / static_cast<double>(samples.size()));
  rating.rf = static_cast<float>(100.0 - 6.73 * (total_de / static_cast<double>(samples.size())));

  for (std::size_t i = 0; i < tm30_hue_bins; ++i) {
    if (de_count[i] == 0) {
      rating.rcs[i] = 100.0f;
      continue;
    }
    const double mean = de_sum[i] / static_cast<double>(de_count[i]);
    rating.rcs[i] = static_cast<float>(100.0 - 3.3 * mean);
  }

  std::vector<std::array<double, 2>> test_polygon;
  std::vector<std::array<double, 2>> ref_polygon;
  for (std::size_t i = 0; i < tm30_hue_bins; ++i) {
    if (centre_count[i] == 0) continue;
    const double n = static_cast<double>(centre_count[i]);
    test_polygon.push_back({test_centres[i][0] / n, test_centres[i][1] / n});
    ref_polygon.push_back({ref_centres[i][0] / n, ref_centres[i][1] / n});
  }
  const double area_test = details::shoelace(test_polygon);
  const double area_ref = details::shoelace(ref_polygon);
  if (test_polygon.size() >= 3 && ref_polygon.size() >= 3 && area_ref > 0.0) {
    rating.rg = static_cast<float>(100.0 * area_test / area_ref);
    rating.rg_valid = true;
  }
  rating.valid = true;
  return rating;
}

}  // namespace colorcpp::algorithms::light_quality
