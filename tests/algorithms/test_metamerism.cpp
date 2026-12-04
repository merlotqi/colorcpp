/**
 * @file test_metamerism.cpp
 * @brief Metamerism index tests.
 *
 * A genuine metameric pair is constructed numerically: two reflectances are
 * built so that their tristimulus values under D65 agree (within rounding)
 * even though their spectra differ, and the pair is then evaluated under
 * illuminant A. This exercises the whole pipeline without relying on any
 * external sample set.
 */

#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <colorcpp/algorithms/light_quality.hpp>
#include <colorcpp/algorithms/spectral.hpp>
#include <vector>

namespace colorcpp::algorithms::test {

namespace light_quality = colorcpp::algorithms::light_quality;
namespace spectral = colorcpp::algorithms::spectral;

namespace {

constexpr int kCount = 95;
constexpr float kStartNm = 360.0f;
constexpr float kStepNm = 5.0f;

spectral::spd flat(float value) { return spectral::spd(kStartNm, kStepNm, std::vector<float>(kCount, value)); }

spectral::spd gaussian(float centre_nm, float width_nm) {
  std::vector<float> values;
  values.reserve(kCount);
  for (int i = 0; i < kCount; ++i) {
    const double nm = static_cast<double>(kStartNm) + static_cast<double>(i) * kStepNm;
    const double t = (nm - centre_nm) / width_nm;
    values.push_back(static_cast<float>(std::exp(-0.5 * t * t)));
  }
  return spectral::spd(kStartNm, kStepNm, std::move(values));
}

// Piecewise-linear solve of a 3x3 system with partial pivoting.
std::array<double, 3> solve3(std::array<std::array<double, 3>, 3> m, std::array<double, 3> rhs) {
  for (int col = 0; col < 3; ++col) {
    int pivot = col;
    for (int row = col + 1; row < 3; ++row) {
      if (std::abs(m[row][col]) > std::abs(m[pivot][col])) pivot = row;
    }
    std::swap(m[col], m[pivot]);
    std::swap(rhs[col], rhs[pivot]);
    const double d = m[col][col];
    for (int k = col; k < 3; ++k) m[col][k] /= d;
    rhs[col] /= d;
    for (int row = 0; row < 3; ++row) {
      if (row == col) continue;
      const double f = m[row][col];
      for (int k = col; k < 3; ++k) m[row][k] -= f * m[col][k];
      rhs[row] -= f * rhs[col];
    }
  }
  return rhs;
}

}  // namespace

TEST(Metamerism, IdenticalSamplesHaveZeroIndex) {
  const auto sample = flat(0.4f);
  const auto result =
      light_quality::metamerism_index(spectral::illuminants::d65(), spectral::illuminants::a(), sample, sample);
  EXPECT_NEAR(result.delta_e_reference, 0.0f, 1e-4f);
  EXPECT_NEAR(result.delta_e_test, 0.0f, 1e-4f);
  EXPECT_NEAR(result.index, 0.0f, 1e-4f);
}

TEST(Metamerism, IndexIsTheDifferenceOfTheTwoDifferences) {
  const auto a = flat(0.35f);
  const auto b = gaussian(560.0f, 40.0f);
  const auto result = light_quality::metamerism_index(spectral::illuminants::d65(), spectral::illuminants::a(), a, b);
  EXPECT_NEAR(result.index, result.delta_e_test - result.delta_e_reference, 1e-4f);
  EXPECT_GT(result.delta_e_reference, 0.0f);
}

TEST(Metamerism, ConstructionMatchesUnderD65AndMismatchesUnderA) {
  // Two reflectances whose D65 tristimulus values agree: R1 + sum(c_i * B_i),
  // where the B_i are the first three Gaussian basis functions and the fourth
  // coefficient is fixed to one, so three unknowns cancel three equations.
  const auto r1 = flat(0.5f);
  const std::array<spectral::spd, 4> basis = {gaussian(450.0f, 11.0f), gaussian(520.0f, 11.0f), gaussian(600.0f, 11.0f),
                                              gaussian(670.0f, 11.0f)};

  const auto& d65 = spectral::illuminants::d65();
  const auto xyz = [&](const spectral::spd& sample) { return spectral::reflectance_to_xyz(sample, d65); };
  const core::xyz_t target = xyz(r1);

  std::array<std::array<double, 3>, 3> matrix{};
  std::array<double, 3> rhs{};
  // r2 = r1 + sum(c_i B_i) + B_4, so sum(c_i B_i) must cancel B_4.
  (void)target;
  const core::xyz_t fourth = xyz(basis[3]);
  rhs[0] = -static_cast<double>(fourth.x());
  rhs[1] = -static_cast<double>(fourth.y());
  rhs[2] = -static_cast<double>(fourth.z());
  for (int i = 0; i < 3; ++i) {
    const core::xyz_t b = xyz(basis[i]);
    matrix[0][i] = static_cast<double>(b.x());
    matrix[1][i] = static_cast<double>(b.y());
    matrix[2][i] = static_cast<double>(b.z());
  }

  // Subtract the target from both sides: the solve gives the coefficients that
  // make sum(c_i B_i) + B_4 equal the target.
  const std::array<double, 3> c = solve3(matrix, rhs);
  std::vector<float> values;
  values.reserve(kCount);
  for (int i = 0; i < kCount; ++i) {
    double v = static_cast<double>(r1.values[static_cast<std::size_t>(i)]);
    for (int k = 0; k < 3; ++k)
      v += c[static_cast<std::size_t>(k)] *
           static_cast<double>(basis[static_cast<std::size_t>(k)].values[static_cast<std::size_t>(i)]);
    v += static_cast<double>(basis[3].values[static_cast<std::size_t>(i)]);
    values.push_back(static_cast<float>(v));
  }
  const spectral::spd r2(kStartNm, kStepNm, std::move(values));

  // The pair is metameric in the strict sense (it cancels under D65), but the
  // residual mismatch under A is modest because A and D65 differ smoothly. The
  // test therefore checks the ratio rather than an absolute magnitude.
  const auto result = light_quality::metamerism_index(spectral::illuminants::d65(), spectral::illuminants::a(), r1, r2);
  EXPECT_LT(result.delta_e_reference, 0.8f);
  EXPECT_GT(result.delta_e_test, 3.0f * result.delta_e_reference);
  EXPECT_GT(result.index, 0.1f);
}

TEST(Metamerism, PerfectDiffuseLabUsesYCIE100Scale) {
  const auto& d65 = spectral::illuminants::d65();
  const core::xyz_t xyz = spectral::reflectance_to_xyz(flat(1.0f), d65);
  const core::xyz_t white = light_quality::details::white_y100(spectral::spd_to_xyz(d65));
  const std::array<double, 3> lab = light_quality::details::lab(xyz, white);
  EXPECT_NEAR(lab[0], 100.0, 1e-3);
  EXPECT_NEAR(lab[1], 0.0, 1e-3);
  EXPECT_NEAR(lab[2], 0.0, 1e-3);
}

TEST(Metamerism, ObserverIndexComparesTwoObservers) {
  const auto sample = flat(0.4f);
  const auto result = light_quality::observer_metamerism_index(spectral::illuminants::d65(), sample, sample);
  EXPECT_NEAR(result.index, 0.0f, 1e-4f);

  const auto a = flat(0.3f);
  const auto b = gaussian(500.0f, 10.0f);
  const auto differing = light_quality::observer_metamerism_index(spectral::illuminants::d65(), a, b);
  EXPECT_NEAR(differing.index, differing.delta_e_test - differing.delta_e_reference, 1e-4f);
  EXPECT_GT(differing.delta_e_reference, 0.0f);
}

}  // namespace colorcpp::algorithms::test
