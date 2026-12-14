#include <Registrar.hpp>
#include <JoystickKeys.hpp>
#include <Red/UserMapping.hpp>

using RED4ext::CName;
using UserMapping::Type;

// bool game::input::UserMappingAxis::AddMappingAxis(unsigned short, CName, bool)
// ?AddMappingAxis@UserMappingAxis@input@game@@QEAA_NGVCName@@_N@Z, 2.51: 0x143998010
//
// Refuses any key that is not one of the game's axes (ManagerBackend::IsAxis, a call on 2.5 that the mod hooked,
// inlined on 2.51). For a joystick axis this is the rest of the function, from the 2.51 machine code:
// red::HashMap<CName, UserMappingAxis::Axis>::InsertInternal finds or adds the action's Axis, the key is appended to
// its DynArray<{ uint16_t key, float value }> (+0x10), and +0x30 takes the flag.
namespace {
struct AxisKey {
  uint16_t key;
  float value;
};
RED4EXT_ASSERT_SIZE(AxisKey, 8);

// The Axis value InsertInternal moves into a new node: two empty DynArrays in game::PoolGMPL_Input, 0x30 bytes.
struct AxisValue {
  const void *pool0; // 00 the pool's vftable, the empty array's data pointer
  uint64_t size0;    // 08
  const void *pool1; // 10
  uint64_t size1;    // 18
  uint16_t unk20;    // 20
  uint64_t unk28;    // 28
};
RED4EXT_ASSERT_SIZE(AxisValue, 0x30);

// red::HashMap<CName, UserMappingAxis::Axis>::InsertInternal<InsertPolicy, Axis>(CName const &, Axis &&): writes
// { ..., node* at +0x10 } to its result.
using InsertInternal_t = void *(*)(void *map, void *result, const CName &key, AxisValue &&value);
} // namespace

REGISTER_HOOK_HASH(bool, 3994556065, UserMappingAxis_AddMappingAxis, void *self, uint16_t key, CName action,
                   bool flag) {
  if (!JoystickKeys::IsAxis(key)) {
    return UserMappingAxis_AddMappingAxis_Original(self, key, action, flag);
  }
  static RED4ext::UniversalRelocFunc<InsertInternal_t> insertInternal(3628834110);
  static const auto poolVftable = reinterpret_cast<const void *>(RED4ext::UniversalRelocBase::Resolve(2298546528));

  AxisValue value{poolVftable, 0, poolVftable, 0, 0, 0};
  uint8_t result[0x20]{};
  insertInternal(self, result, action, std::move(value));
  auto node = *reinterpret_cast<uint8_t **>(result + 0x10);
  reinterpret_cast<RED4ext::DynArray<AxisKey> *>(node + 0x10)->PushBack({key, 0.0f});
  *reinterpret_cast<bool *>(node + 0x30) = flag;
  return true;
}

// bool game::input::UserMapping::AddMapping(unsigned short key, CName action, CName, CName, EMappingType, float,
//                                           CName axisGroup, float, float, unsigned int, unsigned int)
// ?AddMapping@UserMapping@input@game@@QEAA_NGVCName@@00W4EMappingType@123@M0MMII@Z, 2.51: 0x143984E90
//
// On 2.5 the mod made ManagerBackend::IsAxis accept the joystick axes, and AddMapping then bound them as it binds the
// pad sticks: an Axis mapping as an axis, a Button mapping as a fake button, nothing else. 2.51 inlines IsAxis, so for
// those two cases on a joystick axis this does what the 2.5 AddMapping did. Every other key and type goes to the
// game's own, which already handles joystick buttons like any button.
REGISTER_HOOK_HASH(bool, 2175212327, UserMapping_AddMapping, void *self, uint16_t key, CName action, CName a3,
                   CName a4, Type type, float a6, CName axisGroup, float a8, float a9, uint32_t a10, uint32_t a11) {
  if (!JoystickKeys::IsAxis(key) || (type != Type::Axis && type != Type::Button)) {
    return UserMapping_AddMapping_Original(self, key, action, a3, a4, type, a6, axisGroup, a8, a9, a10, a11);
  }
  auto &byKey = UserMapping::GetOrCreateMappingInternal(self, key);
  auto &byAction = UserMapping::GetOrCreateMappingInternal(self, action);

  UserMapping::Mapping mapping{};
  mapping.type = type == Type::Axis ? Type::Axis : Type::FakeButton;
  mapping.key = key;
  mapping.key2 = key;
  mapping.a3 = a3;
  mapping.a4 = a4;
  mapping.action = action;
  mapping.axisGroup = axisGroup;
  mapping.a6 = a6;
  mapping.a8 = a8;
  mapping.a9 = a9;
  mapping.a10 = a10;
  mapping.a11 = a11;

  bool added;
  if (mapping.type == Type::Axis) {
    bool flag = false;
    if (axisGroup) {
      // The game reads the flag of the first matching setting and does not check that there is one.
      for (auto setting : UserMapping::AxisSettings(self)) {
        if (setting->name == axisGroup) {
          flag = setting->axis;
          break;
        }
      }
    }
    added = UserMappingAxis_AddMappingAxis(UserMapping::Axes(self), key, action, flag);
  } else {
    added = UserMapping::AddMappingFakeButton(UserMapping::Buttons(self), key, action, a8, a9);
  }
  if (!added) {
    return false;
  }
  byKey.PushBack(mapping);
  byAction.PushBack(mapping);
  return true;
}
