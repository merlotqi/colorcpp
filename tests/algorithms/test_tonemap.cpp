#include <gtest/gtest.h>

#include <cmath>
#include <colorcpp/algorithms/tonemap.hpp>
#include <limits>
#include <stdexcept>

namespace colorcpp::algorithms::test {

using namespace core;

namespace {

float to_linear(float channel) {
  const core::linear_rgbf_t lin =
      operations::conversion::color_cast<core::linear_rgbf_t>(core::rgbf_t{channel, channel, channel});
  return static_cast<float>(lin.r());
}

core::linear_rgbf_t linear(float v) { return core::linear_rgbf_t{v, v, v}; }

}  // namespace

TEST(TonemapTest, ReinhardMapsUnitLuminanceToHalf) {
  const core::rgbf_t out = tonemap::reinhard(linear(1.0f));
  EXPECT_NEAR(to_linear(static_cast<float>(out.r())), 0.5f, 1e-3f);
}

TEST(TonemapTest, ReinhardPreservesBlack) {
  const core::rgbf_t out = tonemap::reinhard(linear(0.0f));
  EXPECT_NEAR(static_cast<float>(out.r()), 0.0f, 1e-6f);
}

TEST(TonemapTest, ReinhardWhitePointMapsToWhite) {
  const core::rgbf_t out = tonemap::reinhard(linear(4.0f), 1.0f, 4.0f);
  EXPECT_NEAR(to_linear(static_cast<float>(out.r())), 1.0f, 1e-3f);
}

TEST(TonemapTest, ReinhardIsMonotonic) {
  float previous = -1.0f;
  for (int i = 0; i <= 40; ++i) {
    const float v = static_cast<float>(i) * 0.25f;
    const float y = to_linear(static_cast<float>(tonemap::reinhard(linear(v)).r()));
    EXPECT_GE(y, previous);
    previous = y;
  }
}

TEST(TonemapTest, AcesCurveAnchors) {
  EXPECT_NEAR(tonemap::aces_filmic_curve(0.0f), 0.0f, 1e-6f);
  EXPECT_NEAR(tonemap::aces_filmic_curve(1.0f), 0.8038f, 1e-3f);
  EXPECT_LE(tonemap::aces_filmic_curve(100.0f), 1.0f);
  EXPECT_NEAR(tonemap::aces_filmic_curve(-1.0f), 0.0f, 1e-6f);
}

TEST(TonemapTest, AcesFilmicIsMonotonic) {
  float previous = -1.0f;
  for (int i = 0; i <= 50; ++i) {
    const float y = tonemap::aces_filmic_curve(static_cast<float>(i) * 0.2f);
    EXPECT_GE(y, previous);
    previous = y;
  }
}

TEST(TonemapTest, AcesFilmicColourMatchesCurve) {
  const core::rgbf_t out = tonemap::aces_filmic(linear(1.0f));
  EXPECT_NEAR(to_linear(static_cast<float>(out.r())), 0.8038f, 1e-3f);
}

TEST(TonemapTest, Bt2390MapsSourcePeakToTargetPeak) {
  EXPECT_NEAR(tonemap::bt2390_eetf_nits(1000.0f, 1000.0f, 100.0f), 100.0f, 0.5f);
  EXPECT_NEAR(tonemap::bt2390_eetf_nits(0.0f, 1000.0f, 100.0f), 0.0f, 1e-3f);
}

TEST(TonemapTest, Bt2390IsIdentityWhenPeaksMatch) {
  for (float nits : {1.0f, 10.0f, 100.0f, 500.0f, 1000.0f}) {
    EXPECT_NEAR(tonemap::bt2390_eetf_nits(nits, 1000.0f, 1000.0f), nits, 0.1f);
  }
}

TEST(TonemapTest, Bt2390IsMonotonic) {
  float previous = -1.0f;
  for (int i = 0; i <= 200; ++i) {
    const float y = tonemap::bt2390_eetf_nits(static_cast<float>(i) * 5.0f, 1000.0f, 100.0f);
    EXPECT_GE(y, previous);
    previous = y;
  }
}

TEST(TonemapTest, Bt2390PreservesDarkValues) {
  // 1 nit lies below the knee for a 100-nit target, so it passes through.
  EXPECT_NEAR(tonemap::bt2390_eetf_nits(1.0f, 1000.0f, 100.0f), 1.0f, 1e-2f);
}

TEST(TonemapTest, Bt2390ColourOverloadUsesPqCodes) {
  const float code = 0.7518f;  // approximately 1000 nits
  const core::rec2100_pq_rgbf_t in{code, code, code};
  const core::rec2100_pq_rgbf_t out = tonemap::bt2390(in, 1000.0f, 100.0f);
  EXPECT_NEAR(static_cast<float>(out.r()), tonemap::bt2390_eetf(code, 1000.0f, 100.0f), 1e-6f);
  EXPECT_LT(static_cast<float>(out.r()), code);
}

TEST(TonemapTest, RejectsNonFiniteInputs) {
  EXPECT_THROW(tonemap::reinhard(linear(std::numeric_limits<float>::quiet_NaN())), std::invalid_argument);
  EXPECT_THROW(tonemap::reinhard(linear(1.0f), std::numeric_limits<float>::infinity()), std::invalid_argument);
  EXPECT_THROW(tonemap::aces_filmic_curve(std::numeric_limits<float>::infinity()), std::invalid_argument);
  EXPECT_THROW(tonemap::bt2390_eetf(0.5f, 0.0f, 100.0f), std::invalid_argument);
  EXPECT_THROW(tonemap::bt2390_eetf(std::numeric_limits<float>::quiet_NaN(), 1000.0f, 100.0f), std::invalid_argument);
}

}  // namespace colorcpp::algorithms::test
