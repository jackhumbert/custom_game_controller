#include <Registrar.hpp>
#include <JoystickKeys.hpp>
#include <Red/Input.hpp>
#include <cmath>

using RED4ext::CName;

// The input manager's handling of a key, for the joystick keys. On 2.5 the game asked ManagerBackend::IsPadKey, which
// the mod hooked; 2.51 tests the pad key ranges inline, so the two functions that act on the answer are hooked here.

namespace {
template <typename T> T &At(void *base, uintptr_t offset) {
  return *reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(base) + offset);
}

// One entry of the manager's queue of cached input (ManagerBackend+0x1038), 0x18 bytes. A key of 0 with unk0C = 1
// marks a switch between pad and keyboard.
struct CachedInput {
  uint16_t key;      // 00
  uint16_t pad02;    // 02
  uint32_t action;   // 04
  float value;       // 08
  uint32_t unk0C;    // 0C
  CName name;        // 10
};
RED4EXT_ASSERT_SIZE(CachedInput, 0x18);

// A listener (ManagerBackend+0x30, count at +0x3C), 0x58 bytes: a red function object at +0x08 whose call table is at
// +0x48, and a flag at +0x54 the call sets when it consumed the input.
struct Listener {
  uint8_t unk00[8];
  uint8_t function[0x40];
  void (**invoke)(void *function, uint32_t *key, uint32_t *action, float *value);
  uint8_t unk50[4];
  bool consumed;
  uint8_t unk55[3];
};
RED4EXT_ASSERT_SIZE(Listener, 0x58);
RED4EXT_ASSERT_OFFSET(Listener, invoke, 0x48);
RED4EXT_ASSERT_OFFSET(Listener, consumed, 0x54);
} // namespace

void DeviceTracker_SelectActiveDevice(void *self);

// void game::input::ManagerBackend::CacheInput(unsigned short, EInputAction, float, CName, bool)
// ?CacheInput@ManagerBackend@input@game@@QEAAXGW4EInputAction@@MVCName@@_N@Z, 2.51: 0x14397B500
//
// For a joystick key this is the game's own function from the 2.51 machine code, with the key counted as a pad key
// (so a joystick switches the game to pad prompts, as on 2.5). Every other key goes to the game's.
REGISTER_HOOK_HASH(void, 4026014260, ManagerBackend_CacheInput, void *self, uint16_t key, uint32_t action,
                   float value, CName name, bool force) {
  if (!JoystickKeys::IsJoystick(key)) {
    ManagerBackend_CacheInput_Original(self, key, action, value, name, force);
    return;
  }

  // The listeners see it first; one that consumes it ends it here.
  bool consumed = false;
  auto listeners = At<Listener *>(self, 0x30);
  for (uint32_t i = 0; i < At<uint32_t>(self, 0x3C); i++) {
    uint32_t listenerKey = key;
    uint32_t listenerAction = action;
    float listenerValue = value;
    auto &listener = listeners[i];
    (*listener.invoke)(listener.function, &listenerKey, &listenerAction, &listenerValue);
    listeners = At<Listener *>(self, 0x30);
    consumed |= listeners[i].consumed;
  }
  if (consumed) {
    return;
  }

  // The key's state: { action, value, 0 } at +0x44, 12 bytes a key.
  At<uint32_t>(self, 0x44 + 12 * key) = action;
  At<float>(self, 0x48 + 12 * key) = value;
  At<uint32_t>(self, 0x4C + 12 * key) = 0;

  // ink::InkSystem's flag at +0x318 forces the device switch.
  static RED4ext::UniversalRelocPtr<uint8_t *> inkSystemPtr(2635337807);
  uint8_t *inkSystem = inkSystemPtr;
  bool forceSwitch = inkSystem && inkSystem[0x318];

  auto &usingPad = At<bool>(self, 0x40);
  auto &usingJcms = At<bool>(self, 0x41);
  auto &switched = At<bool>(self, 0x42);
  auto &queue = At<RED4ext::DynArray<CachedInput>>(self, 0x1038);
  auto deviceTracker = At<void *>(self, 0x1080);

  // The pad key's branch of the game's test (a joystick key is no mouse key, no Jcms key, and needs a value over 0.3).
  if (forceSwitch || std::abs(value) > 0.3f) {
    if (force || !usingPad || usingJcms || forceSwitch) {
      usingPad = true;
      usingJcms = false;
      queue.PushBack({0, 0, 0, 0.0f, 1, CName()});
      if (deviceTracker) {
        DeviceTracker_SelectActiveDevice(deviceTracker);
        switched = true;
      }
    }
  }

  // The game drops some axis input from a device other than the active one, but only for a Jcms key, so a joystick
  // key is always queued.
  queue.PushBack({key, 0, action, value, 0, name});
}

// void <device tracker>::SelectActiveDevice(void), no symbol, 2.51: 0x14396D030
//
// Reads the key of the event being handled (a pointer to it at +0xC0, the key first) and makes the pad the active
// device for a pad key, the keyboard and mouse for any other. A joystick key is a pad key, as on 2.5: the event's key
// reads as IK_Pad_A_CROSS for the call. The game reads the key once, at the start.
REGISTER_HOOK_HASH(void, 2711228681, DeviceTracker_SelectActiveDevice, void *self) {
  auto event = At<Input *>(self, 0xC0);
  if (!event || !JoystickKeys::IsJoystick(static_cast<uint16_t>(event->key))) {
    DeviceTracker_SelectActiveDevice_Original(self);
    return;
  }
  auto key = event->key;
  event->key = RED4ext::EInputKey::IK_Pad_A_CROSS;
  DeviceTracker_SelectActiveDevice_Original(self);
  event->key = key;
}
