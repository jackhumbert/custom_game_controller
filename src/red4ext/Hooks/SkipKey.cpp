#include <Registrar.hpp>
#include <RED4ext/Scripting/Natives/Generated/EInputKey.hpp>

// bool ink::SkipKey(EInputKey)
// REGISTER_HOOK_HASH(bool, 3298233196, ink_SkipKey, uint32_t key) {
//   return ink_SkipKey_Original(key) && !((key - (uint32_t)RED4ext::EInputKey::IK_Pad_First) <= 0x13);
// }
