// NormalizeAxis (src/red4ext/AxisMath.hpp): a raw 0..1 controller reading as the game's -1..1 axis value.
#include "Check.hpp"
#include <AxisMath.hpp>

TEST(stick_ends_and_center) {
  CHECK_NEAR(NormalizeAxis(0.5, 0.5f, 0.0f, false), 0.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(1.0, 0.5f, 0.0f, false), 1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.0, 0.5f, 0.0f, false), -1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.75, 0.5f, 0.0f, false), 0.5, 1e-6);
}

TEST(inverted_flips_sign) {
  CHECK_NEAR(NormalizeAxis(1.0, 0.5f, 0.0f, true), -1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.25, 0.5f, 0.0f, true), 0.5, 1e-6);
}

TEST(off_center_rest_still_reaches_both_ends) {
  // a stick resting at 0.48 (the Fanatec's axis 0 reads about that) scales each side on its own
  CHECK_NEAR(NormalizeAxis(0.48, 0.48f, 0.0f, false), 0.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(1.0, 0.48f, 0.0f, false), 1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.0, 0.48f, 0.0f, false), -1.0, 1e-6);
}

TEST(trigger_rests_at_zero) {
  CHECK_NEAR(NormalizeAxis(0.0, 0.0f, 0.0f, false), 0.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(1.0, 0.0f, 0.0f, false), 1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.5, 0.0f, 0.0f, false), 0.5, 1e-6);
}

TEST(pedal_rests_at_one) {
  // a pedal reading 1 when released and 0 when pressed: center 1, inverted
  CHECK_NEAR(NormalizeAxis(1.0, 1.0f, 0.0f, true), 0.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.0, 1.0f, 0.0f, true), 1.0, 1e-6);
}

TEST(deadzone_reads_zero_inside) {
  CHECK_NEAR(NormalizeAxis(0.52, 0.5f, 0.05f, false), 0.0, 1e-6);  // 0.04 of travel
  CHECK_NEAR(NormalizeAxis(0.48, 0.5f, 0.05f, false), 0.0, 1e-6);
}

TEST(deadzone_rescales_without_a_jump) {
  // just past the edge reads just above 0, the end still reads 1
  CHECK(NormalizeAxis(0.5 + 0.026, 0.5f, 0.05f, false) > 0.0f);
  CHECK(NormalizeAxis(0.5 + 0.026, 0.5f, 0.05f, false) < 0.01f);
  CHECK_NEAR(NormalizeAxis(1.0, 0.5f, 0.05f, false), 1.0, 1e-6);
  CHECK_NEAR(NormalizeAxis(0.0, 0.5f, 0.05f, false), -1.0, 1e-6);
  // halfway through the remaining travel
  CHECK_NEAR(NormalizeAxis(0.5 + 0.5 * (0.05 + 0.475), 0.5f, 0.05f, false), 0.5, 1e-5);
}

TEST(full_deadzone_is_always_zero) {
  CHECK_NEAR(NormalizeAxis(0.9, 0.5f, 1.0f, false), 0.0, 1e-6);
}
