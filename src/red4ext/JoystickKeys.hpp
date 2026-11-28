#pragma once

#include <cstdint>

// The EInputKey values the game reserves for a generic joystick, which this mod lets controllers use. Plain numbers so
// the unit tests need no SDK; JoystickKeys.cpp checks them against RED4ext's EInputKey. Unchanged from 2.21 to 2.5.
namespace JoystickKeys {
inline constexpr uint16_t Button1 = 200;  // IK_Joy1
inline constexpr uint16_t Button16 = 215; // IK_Joy16
inline constexpr uint16_t U = 232;        // IK_JoyU
inline constexpr uint16_t Slider2 = 235;  // IK_JoySlider2 (U, V, Slider1, Slider2)
inline constexpr uint16_t X = 240;        // IK_JoyX
inline constexpr uint16_t R = 243;        // IK_JoyR (X, Y, Z, R)

// IK_JoyX..IK_JoyR or IK_JoyU..IK_JoySlider2
constexpr bool IsAxis(uint16_t key) { return (key >= X && key <= R) || (key >= U && key <= Slider2); }

// IK_Joy1..IK_Joy16
constexpr bool IsButton(uint16_t key) { return key >= Button1 && key <= Button16; }

// Any joystick axis or button
constexpr bool IsJoystick(uint16_t key) { return IsAxis(key) || IsButton(key); }
} // namespace JoystickKeys
