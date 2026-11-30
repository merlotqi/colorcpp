#include <gtest/gtest.h>

#include <algorithm>
#include <colorcpp/algorithms/quantize.hpp>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace colorcpp::algorithms::test {

using namespace core;
using namespace quantize;

namespace {

rgb8_t rgb(std::uint8_t r, std::uint8_t g, std::uint8_t b) { return rgb8_t{r, g, b}; }

std::vector<rgb8_t> gray_ramp(std::size_t n, std::size_t width = 0) {
  std::vector<rgb8_t> pixels;
  pixels.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    const auto v = static_cast<std::uint8_t>((i * 255) / (n - 1));
    pixels.push_back(rgb(v, v, v));
  }
  (void)width;
  return pixels;
}

bool palette_contains(const palette_t& palette, const rgb8_t& c) {
  for (const auto& p : palette) {
    if (p.r() == c.r() && p.g() == c.g() && p.b() == c.b()) return true;
  }
  return false;
}

}  // namespace

TEST(QuantizeTest, NearestIndexAndColor) {
  const palette_t palette{rgb(0, 0, 0), rgb(128, 128, 128), rgb(255, 255, 255)};
  EXPECT_EQ(nearest_index(palette, rgb(10, 10, 10)), 0u);
  EXPECT_EQ(nearest_index(palette, rgb(120, 120, 120)), 1u);
  EXPECT_EQ(nearest_index(palette, rgb(250, 250, 250)), 2u);
  EXPECT_EQ(nearest_color(palette, rgb(200, 200, 200)), rgb(255, 255, 255));
}

TEST(QuantizeTest, MedianCutSeparatesTwoClusters) {
  std::vector<rgb8_t> pixels;
  for (int i = 0; i < 150; ++i) {
    pixels.push_back(rgb(255, 0, 0));
    pixels.push_back(rgb(0, 0, 255));
  }
  const palette_t palette = median_cut(pixels.data(), pixels.size(), 2);
  ASSERT_EQ(palette.size(), 2u);
  bool red = false;
  bool blue = false;
  for (const auto& c : palette) {
    if (rgb_distance_squared(c, rgb(255, 0, 0)) <= 4) red = true;
    if (rgb_distance_squared(c, rgb(0, 0, 255)) <= 4) blue = true;
  }
  EXPECT_TRUE(red);
  EXPECT_TRUE(blue);
}

TEST(QuantizeTest, MedianCutRespectsPaletteSize) {
  const auto pixels = gray_ramp(500);
  EXPECT_EQ(median_cut(pixels.data(), pixels.size(), 8).size(), 8u);
  EXPECT_EQ(median_cut(pixels.data(), pixels.size(), 0).size(), 0u);
}

TEST(QuantizeTest, MedianCutHandlesEmptyAndUniformInput) {
  EXPECT_TRUE(median_cut(nullptr, 0, 4).empty());
  const std::vector<rgb8_t> pixels(200, rgb(100, 150, 200));
  const palette_t palette = median_cut(pixels.data(), pixels.size(), 16);
  ASSERT_EQ(palette.size(), 1u);
  EXPECT_EQ(palette[0], rgb(100, 150, 200));
}

TEST(QuantizeTest, KMeansFindsTwoClusters) {
  std::vector<rgb8_t> pixels;
  for (int i = 0; i < 40; ++i) {
    pixels.push_back(rgb(20, 20, 20));
    pixels.push_back(rgb(230, 230, 230));
  }
  const palette_t palette = kmeans_oklab(pixels.data(), pixels.size(), 2);
  ASSERT_EQ(palette.size(), 2u);
  const int lo = std::min<int>(palette[0].r(), palette[1].r());
  const int hi = std::max<int>(palette[0].r(), palette[1].r());
  EXPECT_LT(lo, 40);
  EXPECT_GT(hi, 215);
}

TEST(QuantizeTest, KMeansIsDeterministic) {
  const auto pixels = gray_ramp(300);
  const palette_t a = kmeans_oklab(pixels.data(), pixels.size(), 5);
  const palette_t b = kmeans_oklab(pixels.data(), pixels.size(), 5);
  ASSERT_EQ(a.size(), b.size());
  for (std::size_t i = 0; i < a.size(); ++i) {
    EXPECT_EQ(a[i].r(), b[i].r());
    EXPECT_EQ(a[i].g(), b[i].g());
    EXPECT_EQ(a[i].b(), b[i].b());
  }
}

TEST(QuantizeTest, KMeansHandlesEmptyAndUniformInput) {
  EXPECT_TRUE(kmeans_oklab(nullptr, 0, 4).empty());
  const std::vector<rgb8_t> pixels(200, rgb(100, 150, 200));
  const palette_t palette = kmeans_oklab(pixels.data(), pixels.size(), 16);
  ASSERT_EQ(palette.size(), 1u);
  EXPECT_LE(rgb_distance_squared(palette[0], rgb(100, 150, 200)), 3);
}

TEST(QuantizeTest, FloydSteinbergUsesOnlyPaletteColours) {
  const auto pixels = gray_ramp(32 * 8);
  const palette_t palette{rgb(0, 0, 0), rgb(85, 85, 85), rgb(170, 170, 170), rgb(255, 255, 255)};
  const auto out = floyd_steinberg(pixels.data(), 32, 8, palette);
  ASSERT_EQ(out.size(), pixels.size());
  for (const auto& c : out) EXPECT_TRUE(palette_contains(palette, c));
}

TEST(QuantizeTest, FloydSteinbergDithersMidGray) {
  const std::size_t width = 32;
  const std::size_t height = 32;
  const std::vector<rgb8_t> pixels(width * height, rgb(128, 128, 128));
  const palette_t palette{rgb(0, 0, 0), rgb(255, 255, 255)};
  const auto out = floyd_steinberg(pixels.data(), width, height, palette);
  ASSERT_EQ(out.size(), pixels.size());

  std::size_t black = 0;
  std::size_t white = 0;
  for (const auto& c : out) {
    EXPECT_TRUE(c.r() == 0 || c.r() == 255);
    if (c.r() == 0) {
      ++black;
    } else {
      ++white;
    }
  }
  EXPECT_GT(black, 0u);
  EXPECT_GT(white, 0u);
  const double mean = 255.0 * static_cast<double>(white) / static_cast<double>(out.size());
  EXPECT_NEAR(mean, 128.0, 4.0);
}

TEST(QuantizeTest, RejectsEmptyPaletteAndNonFiniteChannel) {
  EXPECT_THROW(nearest_index(palette_t{}, rgb(0, 0, 0)), std::invalid_argument);
  EXPECT_THROW(nearest_color(palette_t{}, rgb(0, 0, 0)), std::invalid_argument);
  EXPECT_THROW(to_rgb8(std::numeric_limits<float>::quiet_NaN(), 0.0f, 0.0f), std::invalid_argument);
  EXPECT_THROW(floyd_steinberg(nullptr, 1, 1, palette_t{}), std::invalid_argument);
}

}  // namespace colorcpp::algorithms::test
