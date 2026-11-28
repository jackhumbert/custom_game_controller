# Custom Game Controller

Cyberpunk 2077 mod: reads every controller Windows.Gaming.Input reports (joysticks, wheels, pedals) and feeds it to
the game as the gamepad on XInput port 3, each device mapped by a redscript class the player writes. RED4ext C++ plugin
+ a small redscript API + an ArchiveXL archive of joystick icons, all shipped under
`red4ext/plugins/custom_game_controller/`.

Sibling repos with the same build and release shape: `../mod_settings`, `../let_there_be_flight`,
`../in_world_navigation`, `../input_loader`. This file has only what is particular to Custom Game Controller.

## Layout

- `src/red4ext/` - plugin. `Main.cpp` = entry and the ArchiveXL check. `Hooks/` = one hooked game function per file,
  by RED4ext address hash, named `<Class>_<Method>` after the game function:
  - `CreateUniquePtrXInputGamepad.cpp` puts `CustomGamepad` (`Red/CustomGamepad.hpp`) on XInput port 3.
  - `IsAxis.cpp` / `IsPadKey.cpp` make the game accept the joystick keys (`JoystickKeys.hpp`) as axes and pad keys,
    so the game's own `UserMapping::AddMapping` binds them.
  - `LoadSupportedInputDevices.cpp` / `LoadTextureDictionaryJSON.cpp` give the joystick keys icons (the STADIA
    device slot, `Red/InputKeyIconManager.hpp`).
- `src/red4ext/Red/` - engine layouts the plugin builds or fills: `BaseGamepad` (the `IInputDeviceGamepad` vtable),
  `Input` (`input::BufferedInputEvent`).
- `src/red4ext/ICustomGameController.*` - the native class behind the redscript API; `AxisMath.hpp` its axis maths.
- `src/redscript/custom_game_controller/` - the API players extend (`ICustomGameController`) and the fallback class.
- `src/wolvenkit/` - WolvenKit project of the icon atlas; packed at build (`tools/packaging/pack_archive.py`).
- `examples/` - controller classes for players to copy.
- `tests/` - offline unit tests (axis maths, key ranges).
- `deps/` - submodules: `red4ext.sdk` (jackhumbert fork, branch `new-types`), `cyberpunk_cmake`, `red_lib` (fork,
  branch `jack`), `archive_xl` (headers only), `spdlog`, `detours`.

## Build

```
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCYBERPUNK_2077_GAME_DIR=<game folder>
cmake --build build                  # plugin, scripts, archive, custom_game_controller_tests
ctest --test-dir build               # unit tests
```

Configure with `-DCGC_WOLVENKIT_CLI=<WolvenKit.CLI.exe>` (or `WOLVENKIT_CLI` set) to pack the
archive; CI packs with a downloaded CLI (`CGC_PACK_ARCHIVE`). Pass the game folder with forward slashes:
backslashes break the generated install script.

## Code traps

- `CustomGamepad::controllers` is grown by WinRT's controller-added callback on its own thread while the game's input
  thread polls it; both hold `controllerListLock`, and the SDK's `DynArray` moves elements when it grows.
- `Input` must match `input::BufferedInputEvent` exactly: the game's array strides by its size (0x48 on 2.5).
- `BaseGamepad` must have every `IInputDeviceGamepad` slot, or the engine calls past the end of our vtable.

## Updating for a game patch

1. Check every address hash the source uses against the game's `bin/x64/cyberpunk2077_addresses.json`.
2. Bump `deps/red4ext.sdk` and `deps/cyberpunk_cmake` to the commits the other mods pin.
3. Recheck the layouts named above (`Input`, `BaseGamepad`'s slot count, `InputKeyIconManager_inputDevices`'s offset)
   against the new executable; each comment says which game function shows it.
4. Build, run in the game with a controller connected, check the log shows every hook attached, then tag.

## Releases

Tags `vX.Y.Z` run `.github/workflows/release.yaml`: build, notes from `docs/releases/vX.Y.Z.md` (else the
`feat`/`fix`/`perf` commits), the GitHub release, and the upload to Nexus mod 4886, file chain 2608516 (repo secret
`NEXUSMODS_API_KEY`).
