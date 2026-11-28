#pragma once

#include <cmath>

// A raw controller axis reading (0..1, as Windows.Gaming.Input reports it) as the game's -1..1 axis value.
//   raw:      the reading, 0..1
//   center:   the reading at rest, 0..1 (0.5 for a stick, 0 for a trigger)
//   deadzone: the part of the travel either side of center that reads as 0, 0..1
//   inverted: flip the sign
// The travel each side of center is scaled to 1 on its own, so an off-center rest still reaches -1 and 1. Past the
// deadzone the value is rescaled to start at 0, with no jump at the deadzone's edge.
inline float NormalizeAxis(double raw, float center, float deadzone, bool inverted) {
  float value = static_cast<float>(raw) - center;
  if (value > 0.0f) {
    if (center != 1.0f) {
      value /= (1.0f - center);
    }
  } else if (center != 0.0f) {
    value /= center;
  }
  if (inverted) {
    value = -value;
  }
  if (std::abs(value) < deadzone) {
    return 0.0f;
  }
  value += value > 0.0f ? -deadzone : deadzone;
  if (deadzone != 1.0f) {
    value /= (1.0f - deadzone);
  }
  return value;
}
