# Platform, input and UI

Window, input, editor and in-game UI, localization, cinematics. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · Window and input: SDL3.
- **2026-11-05** · UI: Dear ImGui (docking branch) and its extensions for the editor; RmlUi for in-game UI. Editor panels may be described from Python, Blender-style.
- **2026-11-05** · Input: action-based mapping (Enhanced Input-like) over SDL3, with contexts and rebinding. Actions bind to scancodes so layouts (QWERTY, AZERTY…) work unchanged; key names are shown in the player's layout; letter shortcuts in the editor use keycodes.
- **2026-11-05** · Localization: text keys, never hard-coded strings, translated with Fluent; text rendering with FreeType and HarfBuzz.
- **2026-11-05** · Editor basics: undo/redo through a command system, selection, gizmos with ImGuizmo; node editing with imgui-node-editor for every node graph.
- **2026-11-05** · Cinematics: an in-house sequencer timeline, displayed with ImSequencer.
- **2026-12-08** · Editor look: a very light interface made of bars and panels in a terminal style (TUI aesthetic). Inspiration: the interface of [Axel Labs](https://axel-labs.com/research/deepseek-v4-1-flash-on-one-rtx-4090).
