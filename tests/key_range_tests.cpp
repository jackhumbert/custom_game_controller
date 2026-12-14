// JoystickKeys (src/red4ext/JoystickKeys.hpp): the joystick keys the mod counts as pad keys and axes, and the game's own
// key classes its 2.51 rewrites of the input functions test.
#include "Check.hpp"
#include <JoystickKeys.hpp>

TEST(axes) {
  for (uint16_t key = 240; key <= 243; key++) // IK_JoyX, Y, Z, R
    CHECK(JoystickKeys::IsAxis(key));
  for (uint16_t key = 232; key <= 235; key++) // IK_JoyU, V, Slider1, Slider2
    CHECK(JoystickKeys::IsAxis(key));
  CHECK(!JoystickKeys::IsAxis(231));
  CHECK(!JoystickKeys::IsAxis(236));
  CHECK(!JoystickKeys::IsAxis(239));
  CHECK(!JoystickKeys::IsAxis(244));
}

TEST(buttons) {
  for (uint16_t key = 200; key <= 215; key++) // IK_Joy1..IK_Joy16
    CHECK(JoystickKeys::IsButton(key));
  CHECK(!JoystickKeys::IsButton(199));
  CHECK(!JoystickKeys::IsButton(216));
  CHECK(!JoystickKeys::IsButton(240));
}

TEST(joystick_is_either) {
  CHECK(JoystickKeys::IsJoystick(200));
  CHECK(JoystickKeys::IsJoystick(243));
  CHECK(JoystickKeys::IsJoystick(235));
  CHECK(!JoystickKeys::IsJoystick(150)); // IK_Pad_LeftAxisX..: the game's own pad axes
  CHECK(!JoystickKeys::IsJoystick(228)); // IK_MouseX
  CHECK(!JoystickKeys::IsJoystick(278)); // IK_Jcms_RightStickAxisX, new in 2.5
}

TEST(pad_axes_are_not_joystick_axes) {
  for (uint16_t key = 150; key <= 155; key++)
    CHECK(!JoystickKeys::IsAxis(key));
}

TEST(game_pad_keys) {
  CHECK(JoystickKeys::Game::IsPadKey(136)); // IK_Pad_A_CROSS
  CHECK(JoystickKeys::Game::IsPadKey(155)); // IK_Pad_RightAxisY
  CHECK(!JoystickKeys::Game::IsPadKey(156));
  CHECK(JoystickKeys::Game::IsPadKey(261));
  CHECK(JoystickKeys::Game::IsPadKey(267));
  CHECK(!JoystickKeys::Game::IsPadKey(268));
  CHECK(!JoystickKeys::Game::IsPadKey(200)); // IK_Joy1: only the mod's IsPadKey counts it
  CHECK(JoystickKeys::IsPadKey(200));
  CHECK(JoystickKeys::IsPadKey(243));
  CHECK(!JoystickKeys::IsPadKey(228)); // IK_MouseX
}

TEST(game_other_key_classes) {
  CHECK(JoystickKeys::Game::IsAxis(150));
  CHECK(JoystickKeys::Game::IsAxis(279));
  CHECK(!JoystickKeys::Game::IsAxis(240)); // IK_JoyX
  CHECK(JoystickKeys::Game::IsJcmsKey(280));
  CHECK(JoystickKeys::Game::IsJcmsKey(338));
  CHECK(!JoystickKeys::Game::IsJcmsKey(339));
  CHECK(JoystickKeys::Game::IsCacheInputPadKey(274));
  CHECK(!JoystickKeys::Game::IsCacheInputPadKey(273));
  CHECK(!JoystickKeys::Game::IsCacheInputPadKey(280));
}
