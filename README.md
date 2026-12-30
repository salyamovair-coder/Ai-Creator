# AI Creator — development source v0.2.0

This is a development source package, **not a finished or verified Geode release**.

## Included in this iteration
- Geode C++ project skeleton and editor entry button.
- A local deterministic planning core that recognizes a limited set of themes, difficulty hints and the eight named game modes, then proposes a section sequence.
- A smoke-test source file for the planning core.

## Not implemented yet
- Online/offline AI model connection and natural-language generation.
- Actual editor object placement, playable geometry, decorations, triggers, music sync, transitions, collision checks and save integration.
- Undo/redo, preview, selective generation, AI memory, regenerate, extend, fix, decorate, sync, difficulty analysis, history, checkpoints, RAM monitor, autosave and backup import/export.
- Verified Android builds for GD 2.2081 and 2.2091.

## Compatibility
Metadata declares Android GD 2.2081 as a starting target only. No Geode SDK build or in-game test has been performed. Compatibility with 2.2091 is not assumed.

## Build requirements
A compatible Geode SDK checkout, CMake, Ninja and Android NDK are required. Set `GEODE_SDK` to the SDK directory before configuring.
