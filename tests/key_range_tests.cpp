// JoystickKeys (src/red4ext/JoystickKeys.hpp): the joystick keys the IsAxis and IsPadKey hooks add to the game's.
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
