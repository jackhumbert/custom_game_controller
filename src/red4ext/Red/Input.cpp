#include <Red/Input.hpp>

// Fills an event the way the game's own BufferedInputEvent constructor does (see Input.hpp).
Input *__fastcall UpdateInput(Input *input, RED4ext::EInputKey key, EInputAction action, float value, int a5, int a6, HWND hwnd, uint32_t index) {
  input->key = key;
  input->action = action;
  input->value = value;
  input->unk0C = a5;
  input->unk10 = a6;
  input->unk18 = 0;
  input->source = 1;
  input->hwnd = hwnd;
  input->index = index;
  input->unk38 = 0;
  input->unk40 = 0;
  return input;
}
