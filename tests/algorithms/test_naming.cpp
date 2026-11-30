/**
 * @file test_naming.cpp
 * @brief Tests for Munsell, ISCC-NBS, CSS and XKCD colour naming.
 */

#include <gtest/gtest.h>

#include <colorcpp/algorithms/naming.hpp>
#include <colorcpp/core/rgb.hpp>

#include <cmath>
#include <string>

namespace colorcpp::algorithms::test {

namespace naming = colorcpp::algorithms::naming;
using core::rgb8_t;

namespace {

constexpr int kChannelTolerance = 14;

void expect_rgb_near(const rgb8_t& actual, int r, int g, int b, int tolerance = kChannelTolerance) {
  EXPECT_NEAR(static_cast<int>(actual.r()), r, tolerance);
  EXPECT_NEAR(static_cast<int>(actual.g()), g, tolerance);
  EXPECT_NEAR(static_cast<int>(actual.b()), b, tolerance);
}

}  // namespace

TEST(NamingMunsell, TabulatedSample) {
  // 5R 4/14 is a measured renotation chip: x = 0.5734, y = 0.3057, Y = 12.0.
  const naming::munsell_xyy xyy = naming::munsell_to_xyy(naming::munsell_spec{5.0f, 4.0f, 14.0f});
  EXPECT_NEAR(xyy.x, 0.5734f, 0.006f);
  EXPECT_NEAR(xyy.y, 0.3057f, 0.006f);
  EXPECT_NEAR(xyy.Y, 12.0f, 0.9f);
}

TEST(NamingMunsell, RoundTrip) {
  const naming::munsell_spec specs[] = {{5.0f, 4.0f, 14.0f}, {42.5f, 7.0f, 10.0f}, {80.0f, 3.0f, 10.0f}};
  for (const auto& spec : specs) {
    const auto back = naming::xyy_to_munsell(naming::munsell_to_xyy(spec));
    EXPECT_NEAR(back.value, spec.value, 0.4f);
    EXPECT_NEAR(back.chroma, spec.chroma, 0.8f);
  }
}

TEST(NamingMunsell, NeutralHasNoChroma) {
  const auto grey = naming::rgb8_to_munsell(rgb8_t{128, 128, 128});
  EXPECT_LT(grey.chroma, 1.0f);
  EXPECT_NEAR(grey.value, 5.0f, 0.6f);
}

TEST(NamingMunsell, SpecificationFormatsAsNotation) {
  EXPECT_EQ(naming::munsell_name(naming::munsell_spec{5.0f, 4.0f, 14.0f}), "5R 4/14");
  EXPECT_EQ(naming::munsell_name(naming::munsell_spec{42.5f, 7.0f, 10.0f}), "2.5G 7/10");
  EXPECT_EQ(naming::munsell_name(naming::munsell_spec{0.0f, 5.0f, 0.0f}), "N 5/");
}

TEST(NamingMunsell, ConvertsToSrgbWithChromaticAdaptation) {
  expect_rgb_near(naming::munsell_to_rgb8(naming::munsell_spec{5.0f, 4.0f, 14.0f}), 188, 26, 51);
  expect_rgb_near(naming::munsell_to_rgb8(naming::munsell_spec{42.5f, 7.0f, 10.0f}), 68, 196, 121);
  expect_rgb_near(naming::munsell_to_rgb8(naming::munsell_spec{80.0f, 3.0f, 10.0f}), 78, 58, 133);
  expect_rgb_near(naming::munsell_to_rgb8(naming::munsell_spec{17.5f, 8.0f, 4.0f}), 230, 194, 158);
}

TEST(NamingMunsell, RgbRoundTripStaysClose) {
  const auto back = naming::munsell_to_rgb8(naming::rgb8_to_munsell(rgb8_t{128, 128, 128}));
  expect_rgb_near(back, 128, 128, 128);
}

TEST(NamingIscc, NearestNamedColour) {
  EXPECT_STREQ(naming::iscc_nbs_name(rgb8_t{255, 255, 255}), "White");
  EXPECT_STREQ(naming::iscc_nbs_name(rgb8_t{0, 0, 0}), "Black");
  EXPECT_STREQ(naming::iscc_nbs_name(rgb8_t{255, 0, 0}), "Vivid Reddish Orange");
  EXPECT_STREQ(naming::iscc_nbs_name(rgb8_t{0, 255, 0}), "Brilliant Yellowish Green");
  EXPECT_STREQ(naming::iscc_nbs_name(rgb8_t{0, 0, 255}), "Dark Grayish Blue");
}

TEST(NamingIscc, CentroidLookup) {
  const auto centroid = naming::iscc_nbs_centroid("White");
  ASSERT_TRUE(centroid.has_value());
  EXPECT_GE(centroid->r(), 200);
  EXPECT_FALSE(naming::iscc_nbs_centroid("not a colour").has_value());
}

TEST(NamingPalette, CssNamedColours) {
  const auto purple = naming::named_color("RebeccaPurple");
  ASSERT_TRUE(purple.has_value());
  EXPECT_EQ(static_cast<int>(purple->r()), 0x66);
  EXPECT_EQ(static_cast<int>(purple->g()), 0x33);
  EXPECT_EQ(static_cast<int>(purple->b()), 0x99);
  EXPECT_STREQ(naming::nearest_named_color(rgb8_t{0, 0, 255}), "blue");
  EXPECT_STREQ(naming::nearest_named_color(rgb8_t{245, 245, 220}), "beige");
  const auto cloudy = naming::named_color("cloudy blue");
  ASSERT_TRUE(cloudy.has_value());
  EXPECT_EQ(static_cast<int>(cloudy->r()), 0xac);
}

TEST(NamingPalette, XkcdNamedColours) {
  EXPECT_STREQ(naming::nearest_named_color(rgb8_t{255, 0, 0}, naming::named_palette::xkcd), "fire engine red");
  EXPECT_STREQ(naming::nearest_named_color(rgb8_t{0, 0, 255}, naming::named_palette::xkcd), "primary blue");
}

}  // namespace colorcpp::algorithms::test
