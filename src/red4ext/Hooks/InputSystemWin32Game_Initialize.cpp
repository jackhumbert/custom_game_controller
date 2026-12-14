#include <Registrar.hpp>
#include <Red/BaseGamepad.hpp>
#include <Red/CustomGamepad.hpp>

// void input::InputSystemWin32Game::Initialize(void)
// ?Initialize@InputSystemWin32Game@input@@EEAAXXZ, 2.51: 0x140A7F5C0
//
// Puts CustomGamepad on XInput port 3. On 2.5 the mod hooked red::CreateUniquePtr<InputDeviceGamepadXInput>, which
// 2.51 inlines here: Initialize makes the four XInput pads itself, hands them to its GamepadObserver (with whether each
// is connected) and starts the observer's thread. After it returns, port 3's pad is swapped for ours in both places.
//
// Layouts, from this function's machine code on 2.51:
// - this+0x1E8: GamepadObserver*
// - this+0x1F0: red::UniquePtr<IInputDeviceGamepad>[8], count at this+0x230
// - observer+0x40: IInputDeviceGamepad*[8], count at observer+0x80
// - observer+0xB0: bool connected[8] (each pad's vfunc +0x50), count at observer+0xB8
namespace {
constexpr uint32_t Port = 3;

template <typename T> T &At(void *base, uintptr_t offset) {
  return *reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(base) + offset);
}
} // namespace

REGISTER_HOOK_HASH(void, 2898268474, InputSystemWin32Game_Initialize, void *self) {
  InputSystemWin32Game_Initialize_Original(self);

  if (At<uint32_t>(self, 0x230) <= Port) {
    spdlog::error("The input system has no pad on port {}; custom controllers are not available", Port);
    return;
  }
  auto observer = At<void *>(self, 0x1E8);
  if (!observer || At<uint32_t>(observer, 0x80) <= Port || At<uint32_t>(observer, 0xB8) <= Port) {
    spdlog::error("The gamepad observer has no pad on port {}; custom controllers are not available", Port);
    return;
  }

  uint32_t port = Port;
  auto gamepad = RED4ext::MakeUnique<CustomGamepad, uint32_t &>(port).Release();

  // The observer's thread is already running and may be reading the old pad, so it is left allocated (0x20 bytes,
  // once) rather than freed. The observer's pointer goes first, so it never sees a pad the input system has let go.
  At<void *>(observer, 0x40 + 8 * Port) = gamepad;
  At<bool>(observer, 0xB0 + Port) = gamepad->IsConnected();
  At<void *>(self, 0x1F0 + 8 * Port) = gamepad;
  spdlog::info("Custom gamepad on port {}", Port);
}
