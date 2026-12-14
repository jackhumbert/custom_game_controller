# Custom Game Controller

[![](https://byob.yarr.is/jackhumbert/custom_game_controller/cp_version)](https://github.com/jackhumbert/custom_game_controller/actions/workflows/build.yaml)

A Cyberpunk 2077 mod that lets joysticks, wheels, pedals, flight sticks and other game controllers drive the game,
configured in redscript. Several devices (two joysticks, a wheel and its pedals) can be used at once.

Every controller Windows reports (through Windows.Gaming.Input) is read by the mod. Each one is set up by a small
redscript class you write for it, which maps its buttons and axes to the game's input keys: the gamepad keys, so it
acts like a controller, or the joystick keys below, which you can bind to actions yourself.

## Requirements

- Cyberpunk 2077 2.51
- [RED4ext](https://www.nexusmods.com/cyberpunk2077/mods/2380) 1.32.0+
- [ArchiveXL](https://www.nexusmods.com/cyberpunk2077/mods/4198) 1.29.0+
- [Redscript](https://www.nexusmods.com/cyberpunk2077/mods/1511) 0.5.32+

The game shows a message at start-up if one of them is missing or too old.

## Installation

Install with Vortex or MO2, or extract the zip into the game's folder. Everything goes in
`red4ext/plugins/custom_game_controller/`; to uninstall, delete that folder.

## Configuring a controller

Write a redscript class for your device and put it in a `.reds` file under `r6/scripts/` (for example
`r6/scripts/my_controller.reds`). The mod picks the class by the controller's USB vendor and product ids, which it
writes to `red4ext/logs/custom_game_controller.log` when the controller connects:

```
0EB7:0020 HID-compliant game controller connected
          id:       1
          buttons:  63
          axes:     12
          switches: 4
          class: CustomGameController
```

It looks for these class names in order, using the first that exists:

1. `CustomGameController_<VID>_<PID>`, e.g. `CustomGameController_0EB7_0020`
2. `CustomGameController_<VID>_XXXX`, for every product of one vendor
3. `CustomGameController`, the mod's own class, which maps nothing

A minimal class, mapping the first button to the gamepad's A and the first axis to the left stick:

```swift
public class CustomGameController_045E_02EA extends ICustomGameController {
  public func OnSetup() -> Void {
    this.SetButton(0, EInputKey.IK_Pad_A_CROSS);
    this.SetAxis(0, EInputKey.IK_Pad_LeftAxisX, false, 0.5, 0.05);
  }

  public func OnUpdate() -> Void {
  }
}
```

The [examples folder](https://github.com/jackhumbert/custom_game_controller/tree/main/examples) has complete classes
for an Xbox One controller, a Fanatec wheel base, Thrustmaster T16000M and VKB Gladiator sticks.

### The ICustomGameController class

```swift
public abstract native class ICustomGameController extends IScriptable {
  public native let calibrated: Bool;  // set to true in OnSetup to keep your centers instead of the first reading
  public native let pid: Uint16;       // USB product id
  public native let vid: Uint16;       // USB vendor id
  public native let id: Int32;         // the order the controller connected in, from 0
  public native let buttons: array<Bool>;
  public native let switches: array<Uint32>; // hat switches: 0 center, 1 up, 2 up-right, ... 8 up-left
  public native let axes: array<Float>;

  public native let buttonKeys: array<EInputKey>;
  public native let axisKeys: array<EInputKey>;
  public native let axisInversions: array<Bool>;
  public native let axisCenters: array<Float>;
  public native let axisDeadzones: array<Float>;

  // Maps a button (from 0) to a key (https://nativedb.red4ext.com/EInputKey)
  public native func SetButton(button: Int32, key: EInputKey);

  // Maps an axis (from 0) to a key.
  //   inverted: flip its direction
  //   center:   the reading at rest, 0.0 to 1.0 (0.5 for a stick, 0.0 or 1.0 for a trigger or pedal)
  //   deadzone: the part of the travel either side of center that reads as 0, 0.0 to 1.0
  public native func SetAxis(axis: Int32, key: EInputKey, inverted: Bool, center: Float, deadzone: Float);

  // Called once when the controller connects, before any value is read: map its buttons and axes here
  public abstract func OnSetup() -> Void;

  // Called each time new values are read, before they are passed to the game
  public abstract func OnUpdate() -> Void;

  // Called with each axis value after center, deadzone and inversion; return the value the game gets
  public abstract func GetAxisValue(index: Uint32, value: Float) -> Float;
}
```

Until `calibrated` is true, the first reading with any axis away from 0 is taken as every axis's center.

### Joystick keys

Besides the game's gamepad, keyboard and mouse keys, the mod makes the game accept these as axes and buttons. Bind
them to actions with an input xml, for example with [Input Loader](https://www.nexusmods.com/cyberpunk2077/mods/4575).

- Axes: `IK_JoyX`, `IK_JoyY`, `IK_JoyZ`, `IK_JoyR`, `IK_JoyU`, `IK_JoyV`, `IK_JoySlider1`, `IK_JoySlider2`
- Buttons: `IK_Joy1` to `IK_Joy16`

They show the mod's own joystick icons in the game's input hints.

## Compatibility

The mod drives the game through the XInput port 3 gamepad, so a fourth XInput controller is replaced by it. An Xbox
controller on another port works as usual.

## Bugs

If something doesn't work, or clashes with another mod,
[search for or open an issue](https://github.com/jackhumbert/custom_game_controller/issues) with
`red4ext/logs/custom_game_controller.log` attached.

## Credits

Thanks to psiberx for [Codeware](https://github.com/psiberx/cp2077-codeware/), RedLib and ArchiveXL, WopsS for
[RED4ext](https://github.com/WopsS/RED4ext), jac3km4 for [redscript](https://github.com/jac3km4/redscript), and
rfuzzo, seberoth and the team for [WolvenKit](https://github.com/WolvenKit/WolvenKit). Licenses of what the plugin is
built with are in `third_party_notices.md`.
