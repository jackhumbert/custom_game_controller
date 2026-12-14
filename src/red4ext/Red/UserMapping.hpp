#pragma once

#include <RED4ext/RED4ext.hpp>
#include <RED4ext/DynArray.hpp>

// game::input::UserMapping, the table of key bindings the input settings build, and the pieces of it the mod reads.
// The SDK has no declarations for it. Layouts are from the 2.51 machine code (UserMapping::AddMapping,
// GetKeyForMapping, FetchKeysForMapping, MappingToStringUI).

namespace UserMapping {

// game::input::UserMapping::EMappingType
enum class Type : uint8_t {
  Button = 1,
  FakeButton = 2,
  Axis = 3,
  FakeAxis = 4,
  Relative = 5,
};

// game::input::UserMapping::Mapping, 0x40 bytes, as AddMapping fills it.
struct Mapping {
  Type type;                // 00
  uint8_t pad01;            // 01
  uint16_t key;             // 02
  uint16_t key2;            // 04 the same key again
  uint16_t pad06;           // 06
  RED4ext::CName a3;        // 08
  RED4ext::CName a4;        // 10
  RED4ext::CName action;    // 18
  RED4ext::CName axisGroup; // 20 looked up in the axis settings list
  float a6;                 // 28 the fake axis value GetKeyForMapping compares
  float a8;                 // 2C
  float a9;                 // 30
  uint32_t a10;             // 34
  uint32_t a11;             // 38
  uint32_t pad3C;           // 3C
};
RED4EXT_ASSERT_SIZE(Mapping, 0x40);
RED4EXT_ASSERT_OFFSET(Mapping, action, 0x18);
RED4EXT_ASSERT_OFFSET(Mapping, a6, 0x28);
RED4EXT_ASSERT_OFFSET(Mapping, a11, 0x38);

using MappingList = RED4ext::DynArray<Mapping>;

// One button group (a key above 0x153 that stands for several keys at once): 0x28 bytes in UserMapping's group table.
struct ButtonGroup {
  uint16_t key;          // 00
  uint8_t pad02[6];      // 02
  RED4ext::CName name;   // 08
  uint16_t members[4];   // 10 indices into the group member table
  uint32_t memberCount;  // 18
  uint8_t pad1C[0xC];    // 1C
};
RED4EXT_ASSERT_SIZE(ButtonGroup, 0x28);
RED4EXT_ASSERT_OFFSET(ButtonGroup, members, 0x10);
RED4EXT_ASSERT_OFFSET(ButtonGroup, memberCount, 0x18);

// game::input::UserMappingButtonGroup, at UserMapping+0x58: the groups and, 0x10 further on, their member keys (0x18
// bytes each, the key first).
struct ButtonGroups {
  RED4ext::DynArray<ButtonGroup> groups; // 00
  RED4ext::DynArray<uint8_t> members;    // 10 0x18-byte entries
  uint16_t MemberKey(uint16_t index) const { return *reinterpret_cast<const uint16_t *>(members.entries + 0x18 * index); }
};

inline uint8_t *Field(void *self, uintptr_t offset) { return reinterpret_cast<uint8_t *>(self) + offset; }

inline void *Buttons(void *self) { return *reinterpret_cast<void **>(Field(self, 0x50)); }
inline ButtonGroups *Groups(void *self) { return *reinterpret_cast<ButtonGroups **>(Field(self, 0x58)); }
inline void *Axes(void *self) { return *reinterpret_cast<void **>(Field(self, 0x60)); }

// The axis settings AddMapping looks a mapping's axis group up in: pointers to { CName, bool axis, bool fake,
// bool relative }.
struct AxisSetting {
  RED4ext::CName name;
  bool axis;
  bool fakeAxis;
  bool relative;
};
inline RED4ext::DynArray<AxisSetting *> &AxisSettings(void *self) {
  return *reinterpret_cast<RED4ext::DynArray<AxisSetting *> *>(Field(self, 0x178));
}

// const RawMappingCollection & UserMapping::GetMapping(CName) const: the mappings bound to an action.
inline const MappingList &GetMapping(void *self, RED4ext::CName action) {
  static RED4ext::UniversalRelocFunc<const MappingList &(*)(void *, RED4ext::CName)> call(2240420883);
  return call(self, action);
}

// RawMappingCollection & UserMapping::GetOrCreateMappingInternal(unsigned short)
inline MappingList &GetOrCreateMappingInternal(void *self, uint16_t key) {
  static RED4ext::UniversalRelocFunc<MappingList &(*)(void *, uint16_t)> call(1563959014);
  return call(self, key);
}

// RawMappingCollection & UserMapping::GetOrCreateMappingInternal(CName)
inline MappingList &GetOrCreateMappingInternal(void *self, RED4ext::CName action) {
  static RED4ext::UniversalRelocFunc<MappingList &(*)(void *, RED4ext::CName)> call(2841518691);
  return call(self, action);
}

// bool UserMappingButton::AddMappingFakeButton(unsigned short, CName, float, float)
inline bool AddMappingFakeButton(void *buttons, uint16_t key, RED4ext::CName action, float a8, float a9) {
  static RED4ext::UniversalRelocFunc<bool (*)(void *, uint16_t, RED4ext::CName, float, float)> call(3283622355);
  return call(buttons, key, action, a8, a9);
}

} // namespace UserMapping
