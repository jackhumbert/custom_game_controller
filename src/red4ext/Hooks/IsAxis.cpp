#include <Registrar.hpp>
#include <IsJoystickAxis.hpp>

// static bool game::input::ManagerBackend::IsAxis(unsigned short)
// ?IsAxis@ManagerBackend@input@game@@SA_NG@Z, 2.5: 0x140C807EC
// The game's own check is pad axes only: (key - 150) <= 5 || (key - 278) <= 1.
//
// Since 2.5 the input code calls this instead of inlining it (ManagerBackend::IsKey, UserMapping::AddMapping,
// UserMappingAxis::AddMappingAxis), so answering true for joystick axes here is enough for the game's own
// AddMapping to bind them; 2.21 needed AddMapping replaced wholesale.
REGISTER_HOOK_HASH(bool, 1279463200, ManagerBackend_IsAxis, uint16_t key) {
  return ManagerBackend_IsAxis_Original(key) || IsJoystickAxis(key);
}
