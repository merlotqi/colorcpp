#include <gtest/gtest.h>

#include <cmath>
#include <colorcpp/algorithms/light_quality.hpp>
#include <colorcpp/algorithms/spectral/fluorescent.hpp>
#include <colorcpp/algorithms/spectral/illuminants.hpp>
#include <colorcpp/algorithms/spectral/led.hpp>
#include <utility>
#include <vector>

namespace colorcpp::algorithms::test {

using namespace colorcpp::algorithms::light_quality;

TEST(LightQualityTest, TcsTableHasFourteenSamples) {
  EXPECT_EQ(details::TCS_COUNT, 14u);
  EXPECT_NEAR(details::TCS_CIE1995[0][0], 0.116f, 1e-6f);
  EXPECT_NEAR(details::TCS_CIE1995[8][40], 0.041f, 1e-6f);
}

TEST(LightQualityTest, IlluminantAHasHighRa) {
  const cri_rating rating = colour_rendering_index(spectral::illuminants::a());
  EXPECT_GT(rating.ra, 97.0f);
  EXPECT_LT(rating.ra, 100.5f);
  EXPECT_GT(rating.r9(), 90.0f);
}

TEST(LightQualityTest, D65HasNearPerfectRa) {
  const cri_rating rating = colour_rendering_index(spectral::illuminants::d65());
  EXPECT_GT(rating.ra, 97.0f);
  EXPECT_LT(rating.ra, 100.5f);
}

TEST(LightQualityTest, FluorescentF2HasLowRa) {
  const cri_rating rating = colour_rendering_index(spectral::illuminants::f2());
  EXPECT_LT(rating.ra, 70.0f);
  EXPECT_GT(rating.ra, 55.0f);
  EXPECT_LT(rating.r9(), 20.0f);
}

TEST(LightQualityTest, AllIndicesAreBounded) {
  const cri_rating rating = colour_rendering_index(spectral::illuminants::f11());
  for (float value : rating.r) {
    EXPECT_LE(value, 100.5f);
    EXPECT_GE(value, -200.0f);
  }
}

TEST(LightQualityTest, RaIsAverageOfFirstEight) {
  const cri_rating rating = colour_rendering_index(spectral::illuminants::f2());
  float sum = 0.0f;
  for (int i = 0; i < 8; ++i) sum += rating.r[i];
  EXPECT_NEAR(rating.ra, sum / 8.0f, 1e-4f);
}

TEST(LightQualityTest, ZeroSpectrumIsInvalid) {
  std::vector<float> values(95, 0.0f);
  const spectral::spd zero(360.0f, 5.0f, std::move(values));
  const cri_rating rating = colour_rendering_index(zero);
  EXPECT_FALSE(rating.valid);
  EXPECT_EQ(rating.ra, 0.0f);
}

}  // namespace colorcpp::algorithms::test
