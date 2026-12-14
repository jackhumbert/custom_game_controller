#include <Registrar.hpp>
#include <Red/InputKeyIconManager.hpp>

using namespace RED4ext;

static auto joystickInkAtlas =
    ResourceAsyncReference<ink::TextureAtlas>("user\\jackhumbert\\icons_joystick.inkatlas");
static Handle<ink::TextureAtlas> joystickTextureAtlas;

// void ink::InputKeyIconManager::LoadTextureDictionaryJSON(void)
// ?LoadTextureDictionaryJSON@InputKeyIconManager@ink@@AEAAXXZ
//
// The constructor calls it last, right after it registers the supported devices (LoadSupportedInputDevices on 2.5,
// inlined into the constructor on 2.51). So the joystick atlas is registered here first, as the 2.5 hook on
// LoadSupportedInputDevices did, then the game reads its JSON, then the joystick keys get their icons.
REGISTER_HOOK_HASH(void, 2726303186, InputKeyIconManager_LoadTextureDictionaryJSON, ink::InputKeyIconManager * self) {
  if (!InputKeyIconManager_inputDevices(self).Get(JoystickIconDevice)) {
    InputKeyIconManager_LoadAtlasSync(self, joystickInkAtlas, joystickTextureAtlas);
    InputKeyIconManager_AddSupportedInputDevice(self, JoystickIconDevice, joystickTextureAtlas);
  }
  InputKeyIconManager_LoadTextureDictionaryJSON_Original(self);

  auto textureData = InputKeyIconManager_inputDevices(self).Get(JoystickIconDevice);
  if (!textureData) {
    spdlog::warn("No joystick icon device slot; joystick icons not loaded");
    return;
  }
  // Each key's icon in icons_joystick.inkatlas: { key name, atlas part }. The pad keys reuse the game's gamepad
  // names, so a controller mapped onto them shows a matching icon.
  DynArray<ink::InputIconMappingJSON> mappings = {
    { "IK_Pad_A_CROSS", "a" },
    { "IK_Pad_B_CIRCLE", "b" },
    { "IK_Pad_X_SQUARE", "x" },
    { "IK_Pad_Y_TRIANGLE", "y" },
    { "IK_Pad_A_CROSS", "a_hold" },
    { "IK_Pad_B_CIRCLE", "b_hold" },
    { "IK_Pad_X_SQUARE", "x_hold" },
    { "IK_Pad_Y_TRIANGLE", "y_hold" },
    { "IK_Pad_LeftThumb", "left_thumb" },
    { "IK_Pad_RightThumb", "right_thumb" },
    { "IK_Pad_LeftAxisX", "left_axis_right" },
    { "IK_Pad_LeftAxisY", "left_axis_up" },
    { "IK_Pad_RightAxisX", "right_axis_right" },
    { "IK_Pad_RightAxisY", "right_axis_up" },
    { "IK_Pad_LeftAxisX", "left_axis_leftright" },
    { "IK_Pad_LeftAxisY", "left_axis_updown" },
    { "IK_Pad_RightAxisX", "right_axis_leftright" },
    { "IK_Pad_RightAxisY", "right_axis_updown" },
    { "IK_Pad_LeftThumb", "left_thumb" },
    { "IK_Pad_RightThumb", "right_thumb" },
    { "IK_Pad_DigitUp", "dpad_up" },
    { "IK_Pad_DigitLeft", "dpad_left" },
    { "IK_Pad_DigitRight", "dpad_right" },
    { "IK_Pad_DigitDown", "dpad_down" },
    { "ICK_Pad_DigitUpDown", "dpad_up_down" },
    { "ICK_Pad_DigitLeftRight", "dpad_left_right" },
    { "IK_Pad_DigitUp", "dpad_up_hold" },
    { "IK_Pad_DigitLeft", "dpad_left_hold" },
    { "IK_Pad_DigitRight", "dpad_right_hold" },
    { "IK_Pad_DigitDown", "dpad_down_hold" },
    { "ICK_Pad_DigitUpDown", "dpad_up_down_hold" },
    { "ICK_Pad_DigitLeftRight", "dpad_left_right_hold" },
    { "IK_Pad_LeftShoulder", "left_shoulder" },
    { "IK_Pad_RightShoulder", "right_shoulder" },
    { "IK_Pad_LeftTrigger", "left_trigger" },
    { "IK_Pad_RightTrigger", "right_trigger" },
    { "IK_Pad_LeftShoulder", "left_shoulder_hold" },
    { "IK_Pad_RightShoulder", "right_shoulder_hold" },
    { "IK_Pad_LeftTrigger", "left_trigger_hold" },
    { "IK_Pad_RightTrigger", "right_trigger_hold" },
    { "IK_Pad_Start", "start" },
    { "IK_Pad_Back_Select", "back" },
    { "IK_Pad_Start", "start_hold" },
    { "IK_Pad_Back_Select", "back_hold" },
    { "IK_Pad_Fake_LeftAxis", "left_axis_all" },
    { "IK_Pad_Fake_RelativeLeftAxis", "left_axis_all" },
    { "IK_Pad_Fake_RelativeRightAxis", "right_axis_all" },
    { "IK_Pad_Fake_RightAxis", "right_axis_all" },
    { "IK_Pad_Fake_DigitLeftRight", "dpad_left_right" },
    { "IK_Pad_Fake_DigitUpDown", "dpad_up_down" },
    { "IK_JoyX", "joy_x" },
    { "IK_JoyY", "joy_y" },
    { "IK_JoyZ", "joy_z" },
    { "IK_JoyR", "joy_r" },
    { "IK_JoyU", "joy_u" },
    { "IK_JoyV", "joy_v" },
    { "IK_JoySlider1", "joy_s1" },
    { "IK_JoySlider2", "joy_s2" },
    { "IK_Joy1", "joy_b1" },
    { "IK_Joy2", "joy_b2" },
    { "IK_Joy3", "joy_b3" },
    { "IK_Joy4", "joy_b4" },
    { "IK_Joy5", "joy_b5" },
    { "IK_Joy6", "joy_b6" },
    { "IK_Joy7", "joy_b7" },
    { "IK_Joy8", "joy_b8" },
    { "IK_Joy9", "joy_b9" },
    { "IK_Joy10", "joy_b10" },
    { "IK_Joy11", "joy_b11" },
    { "IK_Joy12", "joy_b12" },
    { "IK_Joy13", "joy_b13" },
    { "IK_Joy14", "joy_b14" },
    { "IK_Joy15", "joy_b15" },
    { "IK_Joy16", "joy_b16" },
  };
  for (const auto & mapping : mappings) {
    InputKeyIconManager_LoadInputDeviceIconMappings(self, mapping, textureData);
  }
}
