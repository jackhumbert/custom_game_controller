#pragma once

#include <RED4ext/RED4ext.hpp>
#include <RED4ext/Handle.hpp>
#include <RED4ext/Scripting/Natives/Generated/ink/InputKeyIconManager.hpp>
#include <RED4ext/Scripting/Natives/Generated/ink/TextureAtlas.hpp>
#include <RED4ext/Scripting/Natives/Generated/ink/InputIconMappingJSON.hpp>
#include <RED4ext/Scripting/Natives/Generated/input/EInputDevice.hpp>

// Calls into ink::InputKeyIconManager, the system that maps input keys to their icons for each input device. Names
// are the game's own symbols on 2.5 (each resolves by the address hash of its mangled name).

// The device slot the joystick icons go in: the game leaves STADIA's unloaded on PC.
inline constexpr auto JoystickIconDevice = RED4ext::input::EInputDevice::STADIA;

// red::Map<input::EInputDevice, InputDeviceTextureData> inputDevices is still at +0x68 on 2.5
// (AddSupportedInputDevice: lea rcx, [rdi+68h] before Map::operator[]), though the class grew 0x1E8 -> 0x200.
// The SDK no longer declares the field, so it is read here.
using InputDeviceMap =
    RED4ext::Map<RED4ext::input::EInputDevice, RED4ext::ink::InputKeyIconManager::InputDeviceTextureData>;
inline InputDeviceMap &InputKeyIconManager_inputDevices(RED4ext::ink::InputKeyIconManager *self) {
  return *reinterpret_cast<InputDeviceMap *>(reinterpret_cast<uintptr_t>(self) + 0x68);
}

// void ink::InputKeyIconManager::AddSupportedInputDevice(input::EInputDevice, THandle<ink::TextureAtlas> const &)
inline void InputKeyIconManager_AddSupportedInputDevice(RED4ext::ink::InputKeyIconManager *self,
                                                        RED4ext::input::EInputDevice device,
                                                        const RED4ext::Handle<RED4ext::ink::TextureAtlas> &atlas) {
  static RED4ext::UniversalRelocFunc<void (*)(RED4ext::ink::InputKeyIconManager *, RED4ext::input::EInputDevice,
                                              const RED4ext::Handle<RED4ext::ink::TextureAtlas> &)>
      call(2219452775);
  call(self, device, atlas);
}

// void ink::InputKeyIconManager::LoadAtlasSync(TResAsyncRef<ink::TextureAtlas> const &, THandle<ink::TextureAtlas> &)
inline void InputKeyIconManager_LoadAtlasSync(RED4ext::ink::InputKeyIconManager *self,
                                              RED4ext::ResourceAsyncReference<RED4ext::ink::TextureAtlas> &iconAtlas,
                                              RED4ext::Handle<RED4ext::ink::TextureAtlas> &atlas) {
  static RED4ext::UniversalRelocFunc<void (*)(RED4ext::ink::InputKeyIconManager *,
                                              RED4ext::ResourceAsyncReference<RED4ext::ink::TextureAtlas> &,
                                              RED4ext::Handle<RED4ext::ink::TextureAtlas> &)>
      call(2295409473);
  call(self, iconAtlas, atlas);
}

// void ink::InputKeyIconManager::LoadInputDeviceIconMappings(ink::InputIconMappingJSON const &, InputDeviceTextureData &)
inline void InputKeyIconManager_LoadInputDeviceIconMappings(
    RED4ext::ink::InputKeyIconManager *self, const RED4ext::ink::InputIconMappingJSON &mapping,
    RED4ext::ink::InputKeyIconManager::InputDeviceTextureData &data) {
  static RED4ext::UniversalRelocFunc<void (*)(RED4ext::ink::InputKeyIconManager *,
                                              const RED4ext::ink::InputIconMappingJSON &,
                                              RED4ext::ink::InputKeyIconManager::InputDeviceTextureData &)>
      call(783035098);
  call(self, mapping, data);
}
