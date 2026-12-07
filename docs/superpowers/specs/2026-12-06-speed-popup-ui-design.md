# MITE UI Design

## Intent

Polish the existing MITE popup for mouse and touch use while preserving its gameplay behavior, Geode 6.1.0 hooks, saved speed, and configured speed hotkeys.

## Goals

- Keep a Geometry Dash-native look with built-in fonts, buttons, and scale-nine panels.
- Keep the panel centered and within the current window bounds; respect a user UI scale from 0.75x to 1.25x.
- Keep speed controls at 0.10x–5.00x in 0.05x steps, with presets, reset, enabled toggle, and hotkeys.
- Centralize UI text, theme values, and UI setting reads.
- Keep reduced motion enabled by default; the panel uses no custom motion unless a future change adds it.
- Show an in-game explanation that game time scaling does not speed up music.

## Non-goals

- Replacing existing hooks or speed persistence.
- Adding ImGui, new art, network access, or unrelated debug screens.
- Adding generic list/tooltip frameworks that the speed panel does not need; use a simple reusable row and an info popup instead.

## Constraints and defaults

- Geode SDK 6.1.0; use APIs confirmed in the installed headers.
- Project identity is `MITE` / `batorisanciyt.mite`.
- English strings are centralized with key lookup and a key-name fallback.
- UI settings are stored as Geode settings; speed and enabled state remain saved values in `SpeedControl`.
- Built-in `geode::Popup`, `geode::SliderNode`, `geode::NineSlice`, `ButtonSprite`, and Cocos menu items only.
- Do not add per-frame update work or custom animation; reduced-motion therefore has no motion path to disable.

## Approaches considered

1. **Polish the current native popup (selected):** add shared theme, strings, typed settings, and reusable controls used by this screen. This keeps changes reviewable and avoids replacing working hooks.
2. **Build a generic UI component framework:** implement unrelated list rows, hover/long-press tooltips, and debug views. Rejected because this mod has one compact control panel and those abstractions would not be used.
3. **Use an ImGui overlay:** rejected because it conflicts with the native Geometry Dash UI brief and is unnecessary for player-facing controls.

## Design and behavior

- Main-menu and pause-menu buttons keep their existing hook points and receive unique namespaced node IDs.
- The centered popup contains a large speed readout, a speed slider, 44-unit minimum button targets at 1x, the existing `-` and `+` step controls, four presets, reset, an enabled toggle, and an info button.
- The speed slider snaps to 0.05x, clamps at the existing minimum and maximum, and updates the same saved value as every other control.
- UI scale and reduced-motion are exposed in Geode settings and read only through a typed `Settings` wrapper.
- Popup dimensions are based on window size and user scale, with a safe margin so the frame stays visible on small windows.
- The info popup states the music desynchronization limitation.

## Verification

- Build the Windows target with the installed 6.1.0 SDK and inspect the generated `.geode` package.
- Use the manual in-game checklist in README for menu placement, popup controls, scale extremes, saved values, and level-exit reset.
- Other target platforms remain unverified unless built separately.
