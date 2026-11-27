#pragma once
#include <RED4ext/RED4ext.hpp>
#include <RED4ext/Scripting/Natives/Generated/ent/Entity.hpp>
#include <RED4ext/Scripting/Natives/Generated/vehicle/BaseObject.hpp>
#include <RED4ext/Scripting/Natives/Generated/game/EffectSystem.hpp>

// Input for tools/addresses.bat (zoltan). The plugin itself resolves every function by address hash; names are the
// ones IDA_Cyberpunk_2077 confirms on 2.5.

// virtual void * input::InputDeviceGamepadXInput::`scalar deleting destructor'(unsigned int)
// ??_GInputDeviceGamepadXInput@input@@UEAAPEAXI@Z
/// @hash 2647855289
// 1.52 RVA: 0x196260 / 1663584
// 1.62 RVA: 0x196960
/// @pattern 48 85 C9 74 2E 53 48 83 EC 20 48 8B D9 48 8D 4C 24 30 E8 09 02 00 00 BA 01 00 00 00 48 8B CB E8
using InputDeviceGamepadXInput_ScalarDeletingDestructor = void __fastcall (void *);

// red::UniquePtr<input::InputDeviceGamepadXInput> red::CreateUniquePtr<input::InputDeviceGamepadXInput, unsigned int &>(unsigned int &)
/// @hash 3372825422
using CreateUniquePtr_InputDeviceGamepadXInput = void *__fastcall (void *, uint32_t userIndex);

// static bool game::input::ManagerBackend::IsAxis(unsigned short)
/// @hash 1279463200
using ManagerBackend_IsAxis = bool __fastcall (uint16_t key);

// static bool game::input::ManagerBackend::IsRelative(unsigned short)
/// @hash 2490568903
using ManagerBackend_IsRelative = bool __fastcall (uint16_t key);

// static bool game::input::ManagerBackend::IsKey(unsigned short)
/// @hash 989204148
using ManagerBackend_IsKey = bool __fastcall (uint16_t key);

// static bool game::input::ManagerBackend::IsPadKey(unsigned short)
/// @hash 1763577801
using ManagerBackend_IsPadKey = bool __fastcall (uint16_t key);
