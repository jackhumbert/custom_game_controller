#include <JoystickKeys.hpp>
#include <RED4ext/Scripting/Natives/Generated/EInputKey.hpp>

// JoystickKeys.hpp spells the joystick keys as numbers so the unit tests need no SDK; they must match the game's enum.
using RED4ext::EInputKey;
static_assert(JoystickKeys::Button1 == static_cast<uint16_t>(EInputKey::IK_Joy1));
static_assert(JoystickKeys::Button16 == static_cast<uint16_t>(EInputKey::IK_Joy16));
static_assert(JoystickKeys::U == static_cast<uint16_t>(EInputKey::IK_JoyU));
static_assert(JoystickKeys::Slider2 == static_cast<uint16_t>(EInputKey::IK_JoySlider2));
static_assert(JoystickKeys::X == static_cast<uint16_t>(EInputKey::IK_JoyX));
static_assert(JoystickKeys::R == static_cast<uint16_t>(EInputKey::IK_JoyR));
