#include <Registrar.hpp>
#include <JoystickKeys.hpp>
#include <Red/UserMapping.hpp>
#include <cmath>
#include <string>

using RED4ext::CName;
using JoystickKeys::IsPadKey;
namespace Game = JoystickKeys::Game;

// The UserMapping queries the settings and the button prompts ask: which key is bound to an action, for the pad or
// for the keyboard. On 2.5 they called ManagerBackend::IsPadKey, which the mod hooked to count the joystick keys as
// pad keys; 2.51 inlines it. Each hook here is the game's function from the 2.51 machine code with IsPadKey as the
// mod's, so a joystick key shows up where a pad key does.

// EInputKey game::input::UserMapping::GetKeyForMapping(CName, bool, float const *) const
// ?GetKeyForMapping@UserMapping@input@game@@QEBA?AW4EInputKey@@VCName@@_NPEBM@Z, 2.51: 0x1439857F0
//
// The first key bound to the action, for the pad or for the keyboard. With a value, a fake axis mapping counts only
// when its value matches.
REGISTER_HOOK_HASH(uint32_t, 1276713752, UserMapping_GetKeyForMapping, void *self, CName action, bool pad,
                   const float *value) {
  for (const auto &mapping : UserMapping::GetMapping(self, action)) {
    if (value && mapping.type == UserMapping::Type::FakeAxis && std::abs(mapping.a6 - *value) > 1.1920929e-7f) {
      continue;
    }
    auto key = mapping.key;
    if (pad ? IsPadKey(key) : !IsPadKey(key) && !Game::IsJcmsKey(key) && !Game::InRange(key, 274, 5)) {
      return key;
    }
  }
  return 0;
}

// void game::input::UserMapping::FetchKeysForMapping(CName, bool, bool, red::DynArray<EInputKey> &) const
// ?FetchKeysForMapping@UserMapping@input@game@@QEBAXVCName@@_N1AEAV?$DynArray@W4EInputKey@@@red@@@Z, 2.51: 0x143985910
//
// The keys bound to the action for the pad (or not) and Jcms (or not), a button group's member keys in its place.
// Ends after the first group that gives a key, or after the last mapping when there are keys; otherwise appends 0
// (IK_None). The odd early returns are the game's.
REGISTER_HOOK_HASH(void, 3197903391, UserMapping_FetchKeysForMapping, void *self, CName action, bool pad, bool jcms,
                   RED4ext::DynArray<uint32_t> *keys) {
  auto matches = [&](uint16_t key) { return IsPadKey(key) == pad && Game::IsJcmsKey(key) == jcms; };
  const auto &mappings = UserMapping::GetMapping(self, action);
  for (uint32_t i = 0; i < mappings.size; i++) {
    uint16_t key = mappings[i].key;
    if (key < 0x154) {
      if (matches(key)) {
        keys->PushBack(key);
      }
      if (i == mappings.size - 1 && keys->size) {
        return;
      }
      continue;
    }
    auto groups = UserMapping::Groups(self);
    for (const auto &group : groups->groups) {
      if (group.key != key) {
        continue;
      }
      for (uint32_t m = 0; m < group.memberCount; m++) {
        uint16_t member = groups->MemberKey(group.members[m]);
        if (matches(member)) {
          keys->PushBack(member);
        }
      }
      break;
    }
    if (keys->size) {
      return;
    }
  }
  keys->PushBack(0);
}

namespace {
// The key names MappingToStringUI writes: a red::HashMap<uint16_t, red::String> in UserMapping (buckets at +0x128,
// item count at +0x130, bucket count at +0x134, nodes at +0x138, node size at +0x144), with a fallback name at +0x28.
// A node is { next, hash, key, ..., name at +0x10 }.
const RED4ext::CString &KeyName(void *self, uint16_t key) {
  auto at = [self](uintptr_t offset) { return UserMapping::Field(self, offset); };
  auto count = *reinterpret_cast<uint32_t *>(at(0x130));
  if (count) {
    auto buckets = *reinterpret_cast<uint32_t **>(at(0x128));
    auto bucketCount = *reinterpret_cast<uint32_t *>(at(0x134));
    auto nodes = *reinterpret_cast<uint8_t **>(at(0x138));
    auto nodeSize = *reinterpret_cast<uint32_t *>(at(0x144));
    for (uint32_t index = buckets[key % bucketCount]; index != 0xFFFFFFFF;) {
      auto node = reinterpret_cast<uint32_t *>(nodes + nodeSize * index);
      if (node[1] == key && node[2] == key) {
        return *reinterpret_cast<const RED4ext::CString *>(node + 4);
      }
      index = node[0];
    }
  }
  return *reinterpret_cast<const RED4ext::CString *>(at(0x28));
}

void AppendName(std::string &text, const RED4ext::CString &name) { text.append(name.c_str(), name.Length()); }
} // namespace

// red::String game::input::UserMapping::MappingToStringUI(CName, bool) const
// ?MappingToStringUI@UserMapping@input@game@@QEBA?AVString@red@@VCName@@_N@Z, 2.51: 0x1439866B0
//
// "[Key] " for each pad (or keyboard) key bound to the action, "[A+B] " for a button group bound to it (a group whose
// name is the action, counted by its first member key). The empty string when nothing is bound.
REGISTER_HOOK_HASH(RED4ext::CString *, 135273115, UserMapping_MappingToStringUI, void *self, RED4ext::CString *out,
                   CName action, bool pad) {
  const auto &mappings = UserMapping::GetMapping(self, action);
  if (!mappings.size) {
    return new (out) RED4ext::CString();
  }
  auto groups = UserMapping::Groups(self);
  std::string text;
  for (const auto &mapping : mappings) {
    const UserMapping::ButtonGroup *group = nullptr;
    for (const auto &candidate : groups->groups) {
      if (candidate.name == mapping.action) {
        group = &candidate;
        break;
      }
    }
    if (!group) {
      if (IsPadKey(mapping.key) == pad) {
        text += '[';
        AppendName(text, KeyName(self, mapping.key));
        text += "] ";
      }
      continue;
    }
    // The game looks the group up again by its key, which finds the first group with that key.
    for (const auto &candidate : groups->groups) {
      if (candidate.key == group->key) {
        group = &candidate;
        break;
      }
    }
    uint16_t first = group->memberCount ? groups->MemberKey(group->members[0]) : 0;
    if (IsPadKey(first) != pad) {
      continue;
    }
    text += '[';
    for (uint32_t m = 0; m < group->memberCount; m++) {
      if (m) {
        text += '+';
      }
      AppendName(text, KeyName(self, groups->MemberKey(group->members[m])));
    }
    text += "] ";
  }
  return new (out) RED4ext::CString(text.c_str(), static_cast<uint32_t>(text.size()));
}
