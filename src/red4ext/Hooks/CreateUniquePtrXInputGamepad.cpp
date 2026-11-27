#include <Registrar.hpp>
#include <RED4ext/HashMap.hpp>
#include <Red/BaseGamepad.hpp>
#include <Red/CustomGamepad.hpp>
#include <RED4ext/Scripting/Natives/Generated/EInputKey.hpp>

// red::UniquePtr<input::InputDeviceGamepadXInput> red::CreateUniquePtr<input::InputDeviceGamepadXInput, unsigned int &>(unsigned int &)
// ??$CreateUniquePtr@VInputDeviceGamepadXInput@input@@AEAI@red@@YA?AV?$UniquePtr@VInputDeviceGamepadXInput@input@@VDefaultUniquePtrDestructor@memory@red@@@0@AEAI@Z
// 2.5: 0x140A5ADA4. Allocates 0x20 bytes from PoolEngine, sets the InputDeviceGamepadXInput vftable, stores the
// XInput user index at +0x08. Called from input::InputSystemWin32Game::Initialize and InputSystemEditor::Initialize,
// once per XInput port. Replaces the pad on port 3 with our custom gamepad class.
REGISTER_HOOK_HASH(RED4ext::UniquePtr<CustomGamepad>, 3372825422, CreateUniquePtr_InputDeviceGamepadXInput,
                   uint32_t & userIndex) {
  if (userIndex == 3) {
    return RED4ext::MakeUnique<CustomGamepad, uint32_t &>(userIndex);
  } else {
    return CreateUniquePtr_InputDeviceGamepadXInput_Original(userIndex);
  }
}
