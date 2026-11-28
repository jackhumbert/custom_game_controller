#pragma once

#include <RED4ext/RED4ext.hpp>
#include <concrt.h>
#include <winrt/Windows.Gaming.Input.h>
#include <winrt/Windows.Foundation.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <XInput.hpp>
#include <Red/Input.hpp>

using namespace winrt;
using namespace Windows::Gaming::Input;

struct SomeArgs {
  uint8_t unk00;
  uint8_t unk01;
  uint8_t unk02;
  uint8_t unk03;
  uint8_t unk04;
  uint8_t unk05;
};

// Mirrors input::IInputDeviceGamepad (vftable ??_7IInputDeviceGamepad@input@@6B@, hash 3559394325), slot for slot,
// so the game can call a CustomGamepad wherever it holds an InputDeviceGamepadXInput. Slot names are the game's own
// symbols for the InputDeviceGamepadXInput / InputDeviceGamepadSony overrides on 2.5, their mangled names matched
// against cyberpunk2077_addresses.json; sub_28 and sub_58 have no known name. Checked against the 2.5 vftables: 12 slots, 0x00-0x58.
class BaseGamepad {
public:
  virtual ~BaseGamepad() {                                                    // 00

  }
  // void Update(red::DynArray<input::BufferedInputEvent> &, uint64_t)
  virtual void Update(RED4ext::DynArray<Input>& inputs, HWND hwnd) {          // 08

  }

  // void Reset(red::DynArray<input::BufferedInputEvent> &, uint64_t)
  virtual void Reset(RED4ext::DynArray<Input>& inputs, HWND hwnd) {           // 10

  }

  virtual RED4ext::CName GetDeviceName() const {                              // 18
    return RED4ext::CName("xpad");
  }

  virtual EInputDevice GetDeviceType() const {                                // 20
    return EInputDevice::XINPUT_PAD;
  }

  virtual void sub_28(SomeArgs * unk) {                                       // 28 fires on setup? related to axis
    return;
  }

  // void SetLightColor(Color const &); the PlayStation pad sets its light bar
  virtual void SetLightColor(const void * color) {                            // 30
    return;
  }

  virtual void ResetLightColor() {                                            // 38
    return;
  }

  virtual void SetPortHandle(int handle) {                                    // 40
    return;
  }

  virtual uint64_t GetDeviceID() const {                                      // 48
    return this->userIndex;
  }

  virtual bool IsConnected() const {                                          // 50
    return false;
  }

  // Pure in IInputDeviceGamepad; XInput's override returns false (2.5, xor al, al; ret).
  virtual bool sub_58() const {                                               // 58
    return false;
  }

  BaseGamepad(uint32_t & gamepadIndex) { 
    userIndex = gamepadIndex;
  }

protected:
  uint32_t userIndex;
  XINPUT_STATE inputState = {0};
};

RED4EXT_ASSERT_SIZE(BaseGamepad, 0x20);