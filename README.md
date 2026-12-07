# MITE

Geode 6.1.0 mod for Geometry Dash by BatoriSanciYT. The current implemented feature is a native speed control popup on the main menu and pause menu, with saved speed, an enable toggle, and configurable gameplay keybinds.

## Build and install (Windows)

Install Geometry Dash through Steam, Geode, the Geode CLI, CMake, and the Visual Studio C++ build tools. Configure your Geometry Dash executable once with `geode config setup`, then install the Geode SDK for this project. The project is set up for Geode 6.1.0.

Open a **new PowerShell window** after installing the CLI/SDK so it sees the updated PATH and `GEODE_SDK`. In PowerShell, run:

```powershell
cd "C:\path\to\Mite -- GEometry Dash Geode Mod"
geode build
geode package install .\build\batorisanciyt.mite.geode
```

`geode build` compiles and packages the mod. `geode package install` installs that package into the current Geometry Dash profile configured by the CLI. If the build reports `No Geode profiles found`, run `geode config setup` first, then run `geode package install` with the package path above. If CMake cannot be found, install CMake and reopen PowerShell; confirm with `cmake --version`. If `geode` is not recognized, invoke the CLI directly, for example:

```powershell
& "$env:LOCALAPPDATA\Programs\GeodeCLI\geode.exe" build
& "$env:LOCALAPPDATA\Programs\GeodeCLI\geode.exe" package install .\build\batorisanciyt.mite.geode
```

The verified build target here is Windows only. macOS, Android, and iOS builds have not been verified.

## Controls and settings

- Click **Speed** at the bottom right of the main menu or top right of the pause menu.
- Drag the slider or use **− / +** to change speed from 0.10x to 5.00x in 0.05x steps.
- Choose 0.5x, 1x, 2x, or 3x, or press **Reset** to return to 1x.
- The switch enables or disables applying the chosen speed during a level. The saved speed and switch state persist; the main menu and editor remain at 1x.
- Set **Control panel size** from 0.75x to 1.25x and configure the three keybinds in the mod's Geode settings. Defaults are F6 to increase, F7 to decrease, and F8 to reset.
- Changing game time scale does not speed up music, so audio can desync at speeds other than 1x. The popup repeats this note below its controls.

## Manual in-game checklist

1. Open the main menu and confirm the Speed button appears once at the bottom right; open and close the popup.
2. Open a level, pause it, and confirm the Speed button appears once at the top right.
3. Check that the slider, − / +, all four presets, Reset, and the enable switch work and update the readout.
4. Try 0.75x and 1.25x panel size and check that all controls remain inside the popup. Small windows automatically reduce the popup's effective scale to fit.
5. Test the configured keybinds during gameplay. Check that changing speed while out of a level does not speed up menus or the editor.
6. Quit the level and confirm time returns to 1x. Reopen the mod and confirm the selected speed and toggle state were saved.
7. Check the Geode log for missing localization keys while using a debug build; unknown keys fall back to their key text.

## Editing UI text and theme

Popup strings are keyed in `src/ui/Strings.cpp`; add translations there while retaining the English fallback. UI sizing and shared style constants are in `src/ui/Theme.hpp`. Geode's settings screen labels and descriptions are declared in `mod.json` so the loader can render its native settings controls.

Reduced motion disables the switch's short knob slide. The UI otherwise stays still.

## API verification (local Geode 6.1.0 SDK)

These APIs were checked against the installed 6.1.0 headers/source and used by this project. No unresolved signatures remain in the current code.

| API | Verified in 6.1.0 docs/headers | Not verified |
| --- | --- | --- |
| `$modify(MenuLayer)::init`, `$modify(PauseLayer)::customSetup`, `$modify(PlayLayer)::init/onQuit` | Yes, generated 6.1.0 GD bindings | — |
| `geode::Popup::init`, popup display | Yes, `Geode/ui/Popup.hpp` and current project build | — |
| `geode::SliderNode::create`, `setMin/Max`, `setSnapStep`, `setValue`, `setContentSize`, `getGroove/getBar/getThumb` | Yes, `Geode/ui/SliderNode.hpp` and current project build | — |
| `geode::NineSlice::create`, `setContentSize`, `setColor` | Yes, `Geode/ui/NineSlice.hpp` and current project build | — |
| `ButtonSprite::create`, `CCMenuItemSpriteExtra::create`, `CCMenu::create`, `CCNode::setPosition` | Yes, Geode 6.1.0 GD bindings and current project build | — |
| `CCLayerColor::create`, `CCDrawNode::create/drawDot`, `CCMoveTo::create` | Yes, Geode 6.1.0 Cocos headers and current project build | — |
| `Mod::get()->getSettingValue`, `getSavedValue`, `setSavedValue` | Yes, `Geode/loader/Mod.hpp` | — |
| `KeybindSettingPressedEventV3` | Yes, `Geode/loader/SettingV3.hpp` | — |
| `CCDirector::sharedDirector`, `getWinSize`, `getScheduler`, `CCScheduler::setTimeScale` | Yes, local Geode 6.1.0 Cocos/GD headers | — |

## Troubleshooting

1. **`geode` is not recognized:** open a new PowerShell window or use the full CLI path shown above. Confirm with `& "$env:LOCALAPPDATA\Programs\GeodeCLI\geode.exe" --version`.
2. **`Failed to run cmake` / CMake not found:** install CMake, reopen PowerShell, then check `cmake --version`.
3. **No Geode profiles found:** configure the installed Geometry Dash executable using `geode config setup`; choose `win` and enter the actual `GeometryDash.exe` path.
4. **SDK or CMake configure error:** from the project directory, rerun `geode sdk install`, reopen PowerShell so `GEODE_SDK` is loaded, then run `geode build` again.
5. **`geode install` chooses the wrong game:** run `geode config setup` and select the profile whose executable is your installed Geometry Dash copy.
