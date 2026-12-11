/**
 * @file test_light_quality_tm30.cpp
 * @brief TM-30 fidelity and gamut index tests.
 *
 * The IES 99 colour evaluation samples are not bundled with the library, so
 * these tests use a synthetic set of 16 Gaussian reflectance samples spread
 * over the hue circle. They check the properties TM-30 must have (a reference
 * illuminant scores 100, a fluorescent illuminant scores much lower) rather
 * than fixed published Rf values, which are defined for the IES sample set.
 */

#include <gtest/gtest.h>

#include <cmath>
#include <colorcpp/algorithms/light_quality.hpp>
#include <colorcpp/algorithms/spectral.hpp>
#include <vector>

namespace colorcpp::algorithms::test {

namespace light_quality = colorcpp::algorithms::light_quality;
namespace spectral = colorcpp::algorithms::spectral;

namespace {

spectral::spd gaussian_sample(float centre_nm, float width_nm) {
  std::vector<float> values;
  values.reserve(95);
  for (int nm = 360; nm <= 830; nm += 5) {
    const double t = (static_cast<double>(nm) - centre_nm) / width_nm;
    const double v = 0.04 + 0.62 * std::exp(-0.5 * t * t);
    values.push_back(static_cast<float>(v));
  }
  return spectral::spd(360.0f, 5.0f, std::move(values));
}

std::vector<spectral::spd> synthetic_ces() {
  std::vector<spectral::spd> samples;
  for (int i = 0; i < 16; ++i) samples.push_back(gaussian_sample(390.0f + 24.0f * static_cast<float>(i), 26.0f));
  return samples;
}

}  // namespace

TEST(Tm30, ReferenceIlluminantScoresOneHundred) {
  const auto samples = synthetic_ces();
  const auto rating = light_quality::tm30_index(spectral::illuminants::d65(), samples);
  EXPECT_GT(rating.rf, 99.0f);
  EXPECT_NEAR(rating.rg, 100.0f, 3.0f);
  for (std::size_t i = 0; i < light_quality::tm30_hue_bins; ++i) {
    EXPECT_GT(rating.rcs[i], 95.0f) << "Rcs bin " << i;
  }
}

TEST(Tm30, PlanckianIlluminantScoresHigh) {
  // Illuminant A is a Planckian radiator, but the tabulated CIE SPD uses the
  // historical radiation constant c2 = 1.4350e-2 while the Planckian locus and
  // TM-30 use c2 = 1.4388e-2, so the scores are high rather than exactly 100.
  const auto samples = synthetic_ces();
  const auto rating = light_quality::tm30_index(spectral::illuminants::a(), samples);
  EXPECT_GT(rating.rf, 95.0f);
  EXPECT_LT(rating.mean_delta_e, 0.6f);
}

TEST(Tm30, FluorescentIlluminantScoresLower) {
  const auto samples = synthetic_ces();
  const auto rating = light_quality::tm30_index(spectral::illuminants::f2(), samples);
  EXPECT_LT(rating.rf, 95.0f);
  EXPECT_GT(rating.mean_delta_e, 0.5f);
  EXPECT_GT(rating.rg, 0.0f);
  EXPECT_LT(rating.rg, 130.0f);
}

TEST(Tm30, EqualEnergyIlluminantIsNotPerfect) {
  const auto samples = synthetic_ces();
  std::vector<float> flat(95, 1.0f);
  const spectral::spd equal_energy(360.0f, 5.0f, std::move(flat));
  const auto rating = light_quality::tm30_index(equal_energy, samples);
  // Illuminant E is close to, but not exactly, a daylight of the same CCT.
  EXPECT_LT(rating.rf, 100.0f);
  EXPECT_GT(rating.rf, 50.0f);
}

TEST(Tm30, EmptySampleSetReturnsZero) {
  const auto rating = light_quality::tm30_index(spectral::illuminants::d65(), {});
  EXPECT_FALSE(rating.valid);
  EXPECT_FALSE(rating.rg_valid);
  EXPECT_FLOAT_EQ(rating.rf, 0.0f);
  EXPECT_FLOAT_EQ(rating.rg, 0.0f);
}

TEST(Tm30, InsufficientHueCoverageDoesNotReportRg) {
  const auto rating = light_quality::tm30_index(spectral::illuminants::d65(),
                                                std::vector<spectral::spd>{gaussian_sample(550.0f, 26.0f)});
  EXPECT_TRUE(rating.valid);
  EXPECT_FALSE(rating.rg_valid);
  EXPECT_FLOAT_EQ(rating.rg, 0.0f);
}

TEST(Tm30, HueBinCountIsSixteen) { EXPECT_EQ(light_quality::tm30_hue_bins, 16u); }

TEST(Tm30, PerfectDiffuserScoresPerfectUnderD65) {
  std::vector<float> flat(95, 1.0f);
  const spectral::spd perfect(360.0f, 5.0f, std::move(flat));
  const auto rating = light_quality::tm30_index(spectral::illuminants::d65(), {perfect});
  EXPECT_TRUE(rating.valid);
  EXPECT_NEAR(rating.rf, 100.0f, 1e-3f);
  EXPECT_NEAR(rating.mean_delta_e, 0.0f, 1e-5f);
}

TEST(Tm30, IntermediateReferenceNormalizedAt560Nm) {
  const spectral::spd reference = light_quality::details::tm30_reference_illuminant(4500.0f);
  EXPECT_NEAR(reference.sample(560.0f), 100.0f, 1e-4f);
}

}  // namespace colorcpp::algorithms::test
