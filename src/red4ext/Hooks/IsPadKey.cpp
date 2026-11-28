#include <Registrar.hpp>
#include <JoystickKeys.hpp>

// static bool game::input::ManagerBackend::IsPadKey(unsigned short)
// ?IsPadKey@ManagerBackend@input@game@@SA_NG@Z, 2.5: 0x140787404
// The game's own check: (key - 136) <= 19 || (key - 255) <= 6 || (key - 262) <= 5
REGISTER_HOOK_HASH(bool, 1763577801, ManagerBackend_IsPadKey, uint16_t key) {
  return ManagerBackend_IsPadKey_Original(key) || JoystickKeys::IsJoystick(key);
}
