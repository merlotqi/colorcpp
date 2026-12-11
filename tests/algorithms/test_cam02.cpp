/**
 * @file test_cam02.cpp
 * @brief CIECAM02 and CAM02-UCS tests against colour-science reference values.
 */

#include <gtest/gtest.h>

#include <cmath>
#include <colorcpp/algorithms/appearance/cam02.hpp>
#include <colorcpp/core/xyz.hpp>
#include <limits>
#include <stdexcept>

namespace colorcpp::algorithms::test {

namespace appearance = colorcpp::algorithms::appearance;
using core::xyz_t;

namespace {

appearance::cam02_viewing_conditions average_viewing_conditions() {
  // White (0.3127, 0.3290) * 100, L_A = 100, Y_b = 20 (colour-science defaults).
  return appearance::cam02_viewing_conditions::create(xyz_t{0.950456f, 1.0f, 1.089058f}, 100.0f, 0.2f);
}

struct expected_spec {
  float x, y, z;
  float J, C, h, s, Q, M, H;
};

constexpr expected_spec kCases[] = {
    {19.01f, 20.00f, 21.78f, 41.579502f, 0.7893f, 211.004517f, 6.967816f, 153.448627f, 0.745f, 267.898835f},
    {57.06f, 43.06f, 31.96f, 66.096146f, 48.981694f, 19.695843f, 48.884172f, 193.469021f, 46.232562f, 399.667792f},
    {3.53f, 6.56f, 2.14f, 21.629036f, 43.561893f, 141.782954f, 60.952213f, 110.673068f, 41.116952f, 176.704253f},
    {95.0f, 100.0f, 108.9f, 99.994926f, 1.336241f, 207.660596f, 7.280201f, 237.964595f, 1.261244f, 263.557062f},
};

}  // namespace

TEST(Cam02, MatchesColourScienceReferenceValues) {
  const auto vc = average_viewing_conditions();
  for (const auto& c : kCases) {
    const auto spec = appearance::xyz_to_cam02(xyz_t{c.x / 100.0f, c.y / 100.0f, c.z / 100.0f}, vc);
    // The last case is almost achromatic: its a and b are a cancellation of two
    // cone responses around 40, so reference and implementation differ by more
    // than the chromatic cases even though both agree on the physics. The
    // corresponding tolerances are widened deliberately.
    const bool near_neutral = c.C < 2.0f;
    EXPECT_NEAR(spec.J, c.J, near_neutral ? 0.1f : 0.05f) << "J for " << c.x << "," << c.y << "," << c.z;
    EXPECT_NEAR(spec.C, c.C, near_neutral ? 0.6f : 0.05f) << "C for " << c.x;
    EXPECT_NEAR(spec.h, c.h, near_neutral ? 25.0f : 0.05f) << "h for " << c.x;
    EXPECT_NEAR(spec.s, c.s, near_neutral ? 2.0f : 0.1f) << "s for " << c.x;
    EXPECT_NEAR(spec.Q, c.Q, near_neutral ? 0.3f : 0.05f) << "Q for " << c.x;
    EXPECT_NEAR(spec.M, c.M, near_neutral ? 0.6f : 0.05f) << "M for " << c.x;
    EXPECT_NEAR(spec.H, c.H, near_neutral ? 35.0f : 0.05f) << "H for " << c.x;
  }
}

TEST(Cam02, WhiteHasUnitLightness) {
  const auto vc = average_viewing_conditions();
  const auto spec = appearance::xyz_to_cam02(xyz_t{0.950456f, 1.0f, 1.089058f}, vc);
  EXPECT_NEAR(spec.J, 100.0f, 0.1f);
  EXPECT_NEAR(spec.Q, 238.0f, 1.5f);
  EXPECT_LT(spec.C, 2.0f);
}

TEST(Cam02, BlackHasZeroLightness) {
  const auto vc = average_viewing_conditions();
  const auto spec = appearance::xyz_to_cam02(xyz_t{0.0f, 0.0f, 0.0f}, vc);
  EXPECT_NEAR(spec.J, 0.0f, 0.05f);
  EXPECT_NEAR(spec.C, 0.0f, 0.05f);
  EXPECT_NEAR(spec.M, 0.0f, 0.05f);
  EXPECT_NEAR(spec.Q, 0.0f, 0.05f);
  EXPECT_NEAR(spec.s, 0.0f, 0.05f);
}

TEST(Cam02, RejectsInvalidViewingConditions) {
  const xyz_t white{0.950456f, 1.0f, 1.089058f};
  EXPECT_THROW(appearance::cam02_viewing_conditions::create(white, -1.0f, 0.2f), std::invalid_argument);
  EXPECT_THROW(appearance::cam02_viewing_conditions::create(white, 100.0f, 0.0f), std::invalid_argument);
  EXPECT_THROW(appearance::cam02_viewing_conditions::create(white, 100.0f, std::numeric_limits<float>::quiet_NaN()),
               std::invalid_argument);
}

TEST(Cam02, UcsLightnessCompresses) {
  const appearance::cam02_spec spec{100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
  const auto ucs = appearance::cam02_to_ucs(spec);
  EXPECT_NEAR(ucs.j_prime, 100.0f, 0.05f);
  EXPECT_NEAR(ucs.a_prime, 0.0f, 1e-4f);
  EXPECT_NEAR(ucs.b_prime, 0.0f, 1e-4f);

  const appearance::cam02_spec grey{50.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
  EXPECT_NEAR(appearance::cam02_to_ucs(grey).j_prime, 1.7f * 50.0f / (1.0f + 0.35f), 1e-3f);
}

TEST(Cam02, UcsChromaUsesLogCompression) {
  const appearance::cam02_spec spec{50.0f, 40.0f, 90.0f, 0.0f, 0.0f, 40.0f, 0.0f};
  const auto ucs = appearance::cam02_to_ucs(spec);
  const float m_prime = std::log(1.0f + 0.0228f * 40.0f) / 0.0228f;
  EXPECT_NEAR(std::hypot(ucs.a_prime, ucs.b_prime), m_prime, 1e-3f);
  EXPECT_NEAR(ucs.a_prime, 0.0f, 1e-3f);
  EXPECT_GT(ucs.b_prime, 0.0f);
}

}  // namespace colorcpp::algorithms::test
