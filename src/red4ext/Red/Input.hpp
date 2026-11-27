#pragma once

#include <RED4ext/RED4ext.hpp>
#include <RED4ext/Scripting/Natives/Generated/EInputKey.hpp>

enum EInputAction {
  IACT_None = 0x0,
  IACT_Press = 0x1,
  IACT_Release = 0x2,
  IACT_Axis = 0x3,
};

enum EInputDevice {
  INVALID = 0x0,
  KBD_MOUSE = 0x1,
  ORBIS = 0x2,
  DURANGO = 0x3,
  STEAM = 0x4,
  XINPUT_PAD = 0x5,
  STADIA = 0x6,
  NINTENDO_SWITCH = 0x7,
  EID_COUNT = 0xC,
};

// input::BufferedInputEvent, as the game's own constructor writes it on 2.5:
// red::DynArray<input::BufferedInputEvent>::EmplaceBack<EInputKey, EInputAction, float&, int, int, uint64_t&, uint32_t&>
// (0x140C03198 on 2.5). 2.5 inserted the 8 bytes at 0x18, so the event grew from 0x40 to 0x48 and every field from
// `source` on moved down by 8.
struct Input {
  RED4ext::EInputKey key; // 00
  EInputAction action;    // 04
  float value;            // 08
  uint32_t unk0C;         // 0C
  uint32_t unk10;         // 10
  uint32_t unk14;         // 14
  uint64_t unk18;         // 18 new in 2.5, zeroed by the game
  uint32_t source;        // 20 the game writes 1; 2 disables processing in some places
  uint32_t unk24;         // 24
  HWND hwnd;              // 28
  uint64_t index;         // 30
  uint64_t unk38;         // 38 zeroed by the game
  uint8_t unk40;          // 40 zeroed by the game
  uint8_t unk41[7];       // 41
};

RED4EXT_ASSERT_SIZE(Input, 0x48);
RED4EXT_ASSERT_OFFSET(Input, source, 0x20);
RED4EXT_ASSERT_OFFSET(Input, hwnd, 0x28);
RED4EXT_ASSERT_OFFSET(Input, index, 0x30);

Input *__fastcall UpdateInput(Input *input, RED4ext::EInputKey key, EInputAction action, float value, int a5, int a6, HWND hwnd, uint32_t index);