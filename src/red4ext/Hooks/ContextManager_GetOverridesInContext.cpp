#include <Registrar.hpp>
#include <JoystickKeys.hpp>
#include <Red/UserMapping.hpp>
#include <algorithm>

using RED4ext::CName;

// void game::input::ContextManager::GetOverridesInContext(CName, bool, red::DynArray<OverridableMapping> &) const
// ?GetOverridesInContext@ContextManager@input@game@@QEBAXVCName@@_NAEAV?$DynArray@UOverridableMapping@input@game@@@red@@@Z
// 2.51: 0x143975480
//
// The bindings a player may change in an input context, for the pad or for the keyboard: what the controls settings
// list. On 2.5 it asked ManagerBackend::IsPadKey, which the mod hooked to count the joystick keys as pad keys; 2.51
// inlines it. This is the game's function from the 2.51 machine code with the mod's IsPadKey.
//
// Layouts, from that machine code:
// - ContextManager+0x08: UserMapping*; +0x28: red::Map<CName, Action*>; +0x100: Context*[], count at +0x10C
// - Context: name at +0x08; the names of its actions at +0x70, count at +0x7C
// - Action: the names of the mappings it covers at +0x08, count at +0x14
// - UserMapping+0xA0: red::Map<CName, RawMappingCollection>, whose values (0x18 bytes: DynArray<Mapping>, then a
//   "visited" flag at +0x10) are at +0xB0, count at +0xAC
namespace {
template <typename T> T &At(const void *base, uintptr_t offset) {
  return *reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(base) + offset);
}

struct RawMappingCollection {
  UserMapping::MappingList mappings; // 00
  bool visited;                      // 10
  uint8_t pad11[7];
};
RED4EXT_ASSERT_SIZE(RawMappingCollection, 0x18);

// game::input::OverridableMapping, 0x20 bytes
struct OverridableMapping {
  uint32_t a10;     // 00
  uint32_t a11;     // 04
  CName mapping;    // 08
  CName action;     // 10
  uint16_t key;     // 18
  uint16_t pad1A;   // 1A
  float a6;         // 1C
};
RED4EXT_ASSERT_SIZE(OverridableMapping, 0x20);

// red::Map's MakeClean sorts the map when it is dirty; the game calls it before every lookup.
void MakeCleanActions(const void *map) {
  static RED4ext::UniversalRelocFunc<void (*)(const void *)> call(2251691096);
  call(map);
}
void MakeCleanCollections(const void *map) {
  static RED4ext::UniversalRelocFunc<void (*)(const void *)> call(3986171258);
  call(map);
}
// RawMappingCollection * UserMapping::GetMappingCollection(CName)
RawMappingCollection *GetMappingCollection(void *userMapping, CName name) {
  static RED4ext::UniversalRelocFunc<RawMappingCollection *(*)(void *, CName)> call(3702071356);
  return call(userMapping, name);
}

// The Action* the context names, by binary search in the sorted map (keys CName[] at +0, count at +0x0C, values at
// +0x10), or null.
void *FindAction(const void *map, CName name) {
  MakeCleanActions(map);
  auto keys = At<const uint64_t *>(map, 0);
  auto count = At<uint32_t>(map, 0x0C);
  auto found = std::lower_bound(keys, keys + count, name.hash);
  if (found == keys + count || *found != name.hash) {
    return nullptr;
  }
  return At<void **>(map, 0x10)[found - keys];
}
} // namespace

REGISTER_HOOK_HASH(void, 2322672618, ContextManager_GetOverridesInContext, const void *self, CName contextName,
                   bool pad, RED4ext::DynArray<OverridableMapping> *out) {
  auto contexts = At<void **>(self, 0x100);
  auto contextCount = At<uint32_t>(self, 0x10C);
  void *context = nullptr;
  for (uint32_t i = 0; i < contextCount; i++) {
    if (At<CName>(contexts[i], 0x08) == contextName) {
      context = contexts[i];
      break;
    }
  }
  if (!context) {
    return;
  }

  auto userMapping = At<void *>(self, 0x08);
  auto collections = UserMapping::Field(userMapping, 0xA0);
  MakeCleanCollections(collections);
  MakeCleanCollections(collections);
  auto values = At<RawMappingCollection *>(collections, 0x10);
  for (uint32_t i = 0; i < At<uint32_t>(collections, 0x0C); i++) {
    values[i].visited = false;
  }

  auto actionNames = At<CName *>(context, 0x70);
  auto actionCount = At<uint32_t>(context, 0x7C);
  auto actions = UserMapping::Field(const_cast<void *>(self), 0x28);
  for (uint32_t a = 0; a < actionCount; a++) {
    CName actionName = actionNames[a];
    auto action = FindAction(actions, actionName);
    if (!action) {
      continue;
    }
    auto mappingNames = At<CName *>(action, 0x08);
    auto mappingCount = At<uint32_t>(action, 0x14);
    for (uint32_t n = 0; n < mappingCount; n++) {
      CName mappingName = mappingNames[n];
      auto collection = GetMappingCollection(userMapping, mappingName);
      if (!collection || collection->visited) {
        continue;
      }
      collection->visited = true;
      for (const auto &mapping : collection->mappings) {
        if (!mapping.a10 || JoystickKeys::IsPadKey(mapping.key) != pad) {
          continue;
        }
        out->PushBack({mapping.a10, mapping.a11, mappingName, actionName, mapping.key, 0, mapping.a6});
      }
    }
  }
}
