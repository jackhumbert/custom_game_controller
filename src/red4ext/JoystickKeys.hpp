#pragma once

#include <cstdint>

// The EInputKey values the game reserves for a generic joystick, which this mod lets controllers use. Plain numbers so
// the unit tests need no SDK; JoystickKeys.cpp checks them against RED4ext's EInputKey. Unchanged from 2.21 to 2.51.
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

// The game's own key classes, as its input code tests them inline on 2.51 (each was a function on 2.5). The mod's
// rewrites of that code use these, so the ranges live here where the unit tests can check them.
namespace Game {
constexpr bool InRange(uint16_t key, uint16_t first, uint16_t span) { return uint16_t(key - first) <= span; }

// ManagerBackend::IsPadKey on 2.5: IK_Pad_A_CROSS..IK_Pad_RightAxisY, 255..261, 262..267
constexpr bool IsPadKey(uint16_t key) { return InRange(key, 136, 19) || InRange(key, 255, 6) || InRange(key, 262, 5); }

// ManagerBackend::IsAxis on 2.5: the six pad axes and IK_Jcms_RightStickAxisX/Y
constexpr bool IsAxis(uint16_t key) { return InRange(key, 150, 5) || InRange(key, 278, 1); }

// The 2.5 Jcms keys (280..338), which the game counts as neither pad nor keyboard in its UI queries
constexpr bool IsJcmsKey(uint16_t key) { return InRange(key, 280, 58); }

// CacheInput's pad test: IsPadKey plus 274..279
constexpr bool IsCacheInputPadKey(uint16_t key) { return IsPadKey(key) || InRange(key, 274, 5); }
} // namespace Game

// What the game's IsPadKey said with the mod's 2.5 hook on it: a pad key or a joystick key.
constexpr bool IsPadKey(uint16_t key) { return Game::IsPadKey(key) || IsJoystick(key); }
} // namespace JoystickKeys
