#include <Registrar.hpp>
#include <Red/InputKeyIconManager.hpp>

using namespace RED4ext;

static auto joystickInkAtlas =
    ResourceAsyncReference<ink::TextureAtlas>("user\\jackhumbert\\icons_joystick.inkatlas");
static Handle<ink::TextureAtlas> joystickTextureAtlas;

// void ink::InputKeyIconManager::LoadSupportedInputDevices(void)
// ?LoadSupportedInputDevices@InputKeyIconManager@ink@@AEAAXXZ
// Loads the joystick icon atlas and registers it as the JoystickIconDevice slot's icons.
REGISTER_HOOK_HASH(void, 2939295274, InputKeyIconManager_LoadSupportedInputDevices, ink::InputKeyIconManager * self) {
  InputKeyIconManager_LoadSupportedInputDevices_Original(self);
  InputKeyIconManager_LoadAtlasSync(self, joystickInkAtlas, joystickTextureAtlas);
  InputKeyIconManager_AddSupportedInputDevice(self, JoystickIconDevice, joystickTextureAtlas);
}
