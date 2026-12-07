# Speed Popup UI Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Deliver a polished, responsive, native Geode 6.1.0 speed control popup with typed UI settings and centralized text/theme values.

**Architecture:** Keep `SpeedControl` and current hooks as the behavior layer. Add small `ui` modules for theme, strings, typed settings, and controls, then compose them in `SpeedPopup`.

**Tech Stack:** C++20, Geode SDK 6.1.0, Cocos2d-x bindings, CMake.

**Spec:** `docs/superpowers/specs/2026-12-06-speed-popup-ui-design.md`

## Global Constraints

- Preserve the `batorisanciyt.mite` identity and existing speed/hotkey behavior.
- Keep the speed range 0.10x–5.00x and step 0.05x.
- Use only APIs confirmed in the local Geode 6.1.0 headers.
- UI scale stays within 0.75x–1.25x; no per-frame allocation or update loop.
- Use built-in GD assets and no added dependencies or art.

## Review Focus

- Minimum/maximum speed: slider, buttons, and presets must clamp consistently (manual boundary checklist).
- UI scale at 0.75x and 1.25x: popup and controls must remain within the window (manual layout checklist).
- Level exit: scheduler must return to 1x after `onQuit` (manual gameplay checklist).
- Saved speed/enabled setting: must load without applying outside a level (manual persistence checklist).
- Missing localization key: must return the key text and only log in debug builds (compile and code review).

---

### Task 1: Shared theme, strings, and settings

**Files:** Create `src/ui/Theme.hpp`, `src/ui/Strings.hpp`, `src/ui/Strings.cpp`, `src/ui/Settings.hpp`, and `src/ui/Settings.cpp`; modify `mod.json`.

**Interfaces:** `Strings::get(std::string_view) -> std::string_view`; `Settings::uiScale() -> float`; `Settings::reducedMotion() -> bool`.

- [ ] Add theme constants for popup sizing, spacing, fonts, and minimum button size.
- [ ] Add English keyed labels and debug-only missing-key warnings with key fallback.
- [ ] Add `ui-scale` FloatSettingV3 (0.75–1.25, default 1, step 0.05) and `reduced-motion` BoolSettingV3 (default true); wrap reads and clamp scale.
- [ ] Confirm declarations and setting keys match local headers and manifest schema.

### Task 2: Reusable native UI components

**Files:** Create `src/ui/components/Button.hpp/.cpp`, `Panel.hpp/.cpp`, `ListRow.hpp/.cpp`, and `InfoButton.hpp/.cpp`.

**Interfaces:** Button and panel factories return nullable Cocos/Geode nodes; ListRow accepts a label key and owned control child; InfoButton opens the keyed music note.

- [ ] Implement factory creation with null checks and namespaced IDs.
- [ ] Use `ButtonSprite`, `CCMenuItemSpriteExtra`, and `NineSlice` from the installed SDK headers.
- [ ] Keep components limited to controls used by the speed popup.

### Task 3: Responsive speed popup

**Files:** Modify `src/SpeedPopup.hpp/.cpp`; update `src/SpeedControl.hpp/.cpp` only if a slider setter is needed.

**Interfaces:** Popup composes shared components, refreshes the label after each interaction, and snaps the speed slider at 0.05x.

- [ ] Size and position the popup from current window bounds and `Settings::uiScale()`.
- [ ] Compose speed readout, slider, step buttons, presets, reset, enabled toggle, and info button.
- [ ] Keep every control bound to `SpeedControl`; no duplicate state.
- [ ] Ensure all user-facing popup text comes from `Strings`.

### Task 4: Hooks, documentation, and verification

**Files:** Modify `src/Hooks.cpp` only for idempotent node IDs if needed; update `README.md`; create `CHANGELOG.md`.

- [ ] Preserve verified hook signatures and add no unrelated hooks.
- [ ] Document build steps, UI settings, controls, audio limitation, and manual in-game checklist.
- [ ] Build Windows with the local Geode 6.1.0 SDK and verify the `.geode` output; report other platforms as unverified.
