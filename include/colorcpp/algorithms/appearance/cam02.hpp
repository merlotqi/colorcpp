/**
 * @file cam02.hpp
 * @brief CIECAM02 colour appearance model (CIE 159:2004).
 *
 * The library implements CAM16 as its primary appearance model; CIECAM02 is
 * kept because the IES TM-30 colour fidelity index is defined in CAM02-UCS.
 * CIECAM02 and CAM16 share the induction factors, the hue quadrature and the
 * nonlinear response compression, but CIECAM02 adapts with the CAT02 matrix
 * and then applies the Hunt-Pointer-Estevez matrix before compression, so its
 * achromatic response differs from CAM16 and the two must not be mixed.
 */

#pragma once

#include <array>
#include <cmath>
#include <colorcpp/algorithms/appearance/cam16.hpp>
#include <colorcpp/algorithms/chromatic_adaptation.hpp>
#include <colorcpp/core/xyz.hpp>
#include <cstddef>
#include <stdexcept>

namespace colorcpp::algorithms::appearance {

namespace details {

/**
 * @brief Hunt-Pointer-Estevez matrix applied to adapted CAT02 cone responses.
 *
 * CIECAM02 converts the adapted *CAT02* responses to the Hunt-Pointer-Estevez
 * space with M_HPE * M_CAT02^-1 (CIE 159:2004), not with M_HPE directly as
 * CAM16 does with its own CAT16 matrix.
 */
inline constexpr double M_HPE_FROM_CAT02[9] = {0.74097909701353093,    0.21802515567573566,    0.041005747310733587,
                                               0.28535329168588014,    0.62420157411881583,    0.0904451341953042,
                                               -0.0096276087384293552, -0.0056980312161134198, 1.0153256399545427};

/// Row-major 3x3 matrix times a 3-vector, in double precision.
inline std::array<double, 3> mul3d(const double* m, const std::array<double, 3>& v) {
  return {m[0] * v[0] + m[1] * v[1] + m[2] * v[2], m[3] * v[0] + m[4] * v[1] + m[5] * v[2],
          m[6] * v[0] + m[7] * v[1] + m[8] * v[2]};
}

}  // namespace details

/**
 * @brief CIECAM02 viewing conditions: every precomputed term of the model.
 *
 * Built once per scene and reused across colours. The fields mirror
 * @ref viewing_conditions, but the cone responses come from CAT02 rather than
 * CAT16, so the two structs are not interchangeable.
 */
struct cam02_viewing_conditions {
  float F;                      ///< Induction factor F.
  float c;                      ///< Exponent c.
  float N_c;                    ///< Chromatic induction N_c.
  double D;                     ///< Degree of adaptation, clamped to [0, 1].
  double F_L;                   ///< Luminance-level adaptation factor.
  double n;                     ///< Background-to-white luminance ratio (Y = 100 scale).
  double z;                     ///< 1.48 + sqrt(n).
  double N_bb;                  ///< Brightness induction (== N_cb).
  double N_cb;                  ///< Chromatic induction of the background.
  double Y_w;                   ///< White luminance on the Y = 100 scale.
  std::array<double, 3> RGB_w;  ///< M_CAT02 * XYZ_w (Y = 100 scale).
  std::array<double, 3> D_RGB;  ///< Per-cone adaptation factor D * Y_w / RGB_w + 1 - D.
  double A_w;                   ///< Achromatic response of the adapted white.

  /**
   * @brief Build CIECAM02 viewing conditions from a relative white point.
   * @param white Reference white, this library's Y = 1 scale (e.g. D65).
   * @param La Adapted luminance in cd/m^2.
   * @param Yb Background luminance factor, 0-1 (TM-30 uses 0.2).
   * @param s Surround induction category (default average).
   * @throws std::invalid_argument if La, Yb or the white point is non-finite or outside its valid range.
   */
  static cam02_viewing_conditions create(const core::xyz_t& white, float La, float Yb, surround s = surround::average) {
    using chromatic_adaptation::details::M_CAT02;

    if (!std::isfinite(static_cast<double>(La)) || La < 0.0f) {
      throw std::invalid_argument("colorcpp: CAM02 adapted luminance La must be finite and non-negative");
    }
    if (!std::isfinite(static_cast<double>(Yb)) || Yb <= 0.0f || Yb > 1.0f) {
      throw std::invalid_argument("colorcpp: CAM02 background luminance factor Yb must be finite and in (0, 1]");
    }
    if (!std::isfinite(static_cast<double>(white.x())) || !std::isfinite(static_cast<double>(white.y())) ||
        !std::isfinite(static_cast<double>(white.z())) || !(static_cast<double>(white.y()) > 0.0)) {
      throw std::invalid_argument("colorcpp: CAM02 white point must contain finite values with positive Y");
    }

    const auto& ind = details::kInduction[static_cast<std::size_t>(s)];

    cam02_viewing_conditions vc{};
    vc.F = ind[0];
    vc.c = ind[1];
    vc.N_c = ind[2];

    const double La_d = static_cast<double>(La);
    vc.Y_w = static_cast<double>(white.y()) * 100.0;
    vc.n = (static_cast<double>(Yb) * 100.0) / vc.Y_w;

    const double k = 1.0 / (5.0 * La_d + 1.0);
    const double k4 = k * k * k * k;
    vc.F_L = 0.2 * k4 * (5.0 * La_d) + 0.1 * (1.0 - k4) * (1.0 - k4) * std::cbrt(5.0 * La_d);
    vc.N_bb = 0.725 * std::pow(1.0 / vc.n, 0.2);
    vc.N_cb = vc.N_bb;
    vc.z = 1.48 + std::sqrt(vc.n);
    vc.D = std::clamp(vc.F * (1.0 - (1.0 / 3.6) * std::exp((-La_d - 42.0) / 92.0)), 0.0, 1.0);

    const std::array<double, 3> XYZ_w{static_cast<double>(white.x()) * 100.0, static_cast<double>(white.y()) * 100.0,
                                      static_cast<double>(white.z()) * 100.0};
    vc.RGB_w = details::mul3(M_CAT02, XYZ_w);
    for (std::size_t i = 0; i < 3; ++i) {
      vc.D_RGB[i] = vc.D * vc.Y_w / vc.RGB_w[i] + 1.0 - vc.D;
    }
    const std::array<double, 3> RGB_wc{vc.D_RGB[0] * vc.RGB_w[0], vc.D_RGB[1] * vc.RGB_w[1], vc.D_RGB[2] * vc.RGB_w[2]};
    const std::array<double, 3> RGB_w_a = details::compress(details::mul3d(details::M_HPE_FROM_CAT02, RGB_wc), vc.F_L);
    vc.A_w = details::achromatic(RGB_w_a, vc.N_bb);
    return vc;
  }
};

/** @brief CIECAM02 specification: lightness, chroma, hue and the derived correlates. */
struct cam02_spec {
  float J;  ///< Lightness, 0-100.
  float C;  ///< Chroma.
  float h;  ///< Hue angle in degrees, 0-360.
  float s;  ///< Saturation.
  float Q;  ///< Brightness.
  float M;  ///< Colourfulness.
  float H;  ///< Hue quadrature, 0-400.
};

/**
 * @brief Forward CIECAM02 transform: relative XYZ to appearance correlates.
 *
 * @param xyz Colour in this library's Y = 1 relative XYZ scale.
 * @param vc Viewing conditions from @ref cam02_viewing_conditions::create.
 * @return Appearance correlates (see @ref cam02_spec).
 */
inline cam02_spec xyz_to_cam02(const core::xyz_t& xyz, const cam02_viewing_conditions& vc) {
  using chromatic_adaptation::details::M_CAT02;

  if (!std::isfinite(static_cast<double>(xyz.x())) || !std::isfinite(static_cast<double>(xyz.y())) ||
      !std::isfinite(static_cast<double>(xyz.z()))) {
    return cam02_spec{};
  }
  if (xyz.x() == 0.0f && xyz.y() == 0.0f && xyz.z() == 0.0f) {
    return cam02_spec{};
  }
  const std::array<double, 3> XYZ{static_cast<double>(xyz.x()) * 100.0, static_cast<double>(xyz.y()) * 100.0,
                                  static_cast<double>(xyz.z()) * 100.0};
  const auto RGB = details::mul3(M_CAT02, XYZ);
  const std::array<double, 3> RGB_c{vc.D_RGB[0] * RGB[0], vc.D_RGB[1] * RGB[1], vc.D_RGB[2] * RGB[2]};
  const auto RGB_a = details::compress(details::mul3d(details::M_HPE_FROM_CAT02, RGB_c), vc.F_L);

  const double Ra = RGB_a[0];
  const double Ga = RGB_a[1];
  const double Ba = RGB_a[2];

  const double a = Ra - (12.0 / 11.0) * Ga + Ba / 11.0;
  const double b = (Ra + Ga - 2.0 * Ba) / 9.0;
  double h = std::atan2(b, a) * 180.0 / details::kPi;
  if (h < 0.0) h += 360.0;

  const double e_t = (std::cos(h * details::kPi / 180.0 + 2.0) + 3.8) / 4.0;
  const double A = details::achromatic(RGB_a, vc.N_bb);
  const double J = 100.0 * std::pow(A / vc.A_w, vc.c * vc.z);
  const double Q = (4.0 / vc.c) * std::sqrt(J / 100.0) * (vc.A_w + 4.0) * std::pow(vc.F_L, 0.25);
  const double t =
      (50000.0 / 13.0) * vc.N_c * vc.N_cb * (e_t * std::sqrt(a * a + b * b) / (Ra + Ga + (21.0 / 20.0) * Ba));
  const double C = std::pow(t, 0.9) * std::sqrt(J / 100.0) * std::pow(1.64 - std::pow(0.29, vc.n), 0.73);
  const double M = C * std::pow(vc.F_L, 0.25);
  const double s = 100.0 * std::sqrt(M / Q);

  float h_f = static_cast<float>(h);
  if (h_f >= 360.0f) h_f = 0.0f;
  return cam02_spec{static_cast<float>(J),
                    static_cast<float>(C),
                    h_f,
                    static_cast<float>(s),
                    static_cast<float>(Q),
                    static_cast<float>(M),
                    static_cast<float>(details::hue_quadrature_d(h))};
}

/**
 * @brief CAM02-UCS coordinates (J', a', b') of a CIECAM02 specification.
 *
 * CIE 159:2004 / Luo, Cui & Li (2006): J' = 1.7 J / (1 + 0.007 J) and
 * M' = ln(1 + 0.0228 M) / 0.0228, with a' = M' cos h and b' = M' sin h.
 */
struct cam02_ucs {
  float j_prime;  ///< Lightness J'.
  float a_prime;  ///< Red-green opponent a'.
  float b_prime;  ///< Yellow-blue opponent b'.
};

/** @brief Convert a CIECAM02 specification to CAM02-UCS coordinates. */
inline cam02_ucs cam02_to_ucs(const cam02_spec& spec) {
  const double J = static_cast<double>(spec.J);
  const double M = static_cast<double>(spec.M);
  const double j_prime = 1.7 * J / (1.0 + 0.007 * J);
  const double m_prime = std::log(1.0 + 0.0228 * M) / 0.0228;
  const double h = static_cast<double>(spec.h) * details::kPi / 180.0;
  return cam02_ucs{static_cast<float>(j_prime), static_cast<float>(m_prime * std::cos(h)),
                   static_cast<float>(m_prime * std::sin(h))};
}

}  // namespace colorcpp::algorithms::appearance
