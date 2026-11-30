#include <gtest/gtest.h>

#include <algorithm>
#include <colorcpp/algorithms/accessibility/palette.hpp>
#include <colorcpp/core/core.hpp>
#include <vector>

namespace colorcpp::algorithms::test {

using namespace core;
using namespace accessibility;

TEST(AccessibilityPaletteTest, ForegroundForWhiteBackgroundIsDark) {
  const core::rgb8_t fg = foreground_for(constants::white);
  EXPECT_GE(contrast_ratio(fg, constants::white), 4.5f);
  EXPECT_LT(relative_luminance(fg), 0.25f);
}

TEST(AccessibilityPaletteTest, ForegroundForBlackBackgroundIsLight) {
  const core::rgb8_t fg = foreground_for(constants::black);
  EXPECT_GE(contrast_ratio(fg, constants::black), 4.5f);
  EXPECT_GT(relative_luminance(fg), 0.1f);
}

TEST(AccessibilityPaletteTest, ForegroundForMidGrayMeetsAa) {
  const core::rgb8_t bg{128, 128, 128};
  const core::rgb8_t fg = foreground_for(bg);
  EXPECT_GE(contrast_ratio(fg, bg), 4.5f);
}

TEST(AccessibilityPaletteTest, ForegroundForUnreachableTargetReturnsBest) {
  const core::rgb8_t bg{128, 128, 128};
  const core::rgb8_t fg = foreground_for(bg, 7.0f);
  const float ratio = contrast_ratio(fg, bg);
  const float best = std::max(contrast_ratio(bg, constants::black), contrast_ratio(bg, constants::white));
  EXPECT_NEAR(ratio, best, 1e-2f);
  EXPECT_LT(ratio, 7.0f);
}

TEST(AccessibilityPaletteTest, CvdDistanceOfSameColourIsZero) {
  EXPECT_NEAR(cvd_distance(constants::red, constants::red, cvd_type::deuteranopia), 0.0f, 1e-3f);
}

TEST(AccessibilityPaletteTest, BlackAndWhiteDistinguishableUnderCvd) {
  EXPECT_TRUE(is_cvd_distinguishable(constants::black, constants::white, 10.0f));
}

TEST(AccessibilityPaletteTest, CvdSafePaletteAcceptsDistinctColours) {
  const std::vector<core::rgb8_t> palette{core::rgb8_t{0, 0, 0}, core::rgb8_t{255, 255, 255}};
  EXPECT_TRUE(is_cvd_safe_palette(palette, 10.0f));
}

TEST(AccessibilityPaletteTest, CvdSafePaletteRejectsNearDuplicates) {
  const std::vector<core::rgb8_t> palette{core::rgb8_t{200, 0, 0}, core::rgb8_t{210, 10, 10}};
  EXPECT_FALSE(is_cvd_safe_palette(palette, 5.0f));
}

}  // namespace colorcpp::algorithms::test
