# Design

Where the conception of AetherEngine is written down: what the engine should
be, the choices taken and why. It is the direction the
[roadmap](../../ROADMAP.md) builds toward, one step at a time. Nothing here
is frozen: a choice that changes is corrected in place, with its date.

| Document | Content |
| --- | --- |
| [decisions.md](decisions.md) | The log of choices, grouped by subject |
| [architecture.md](architecture.md) | The target split into modules, hosts and content, and how they are linked |
| [open-questions.md](open-questions.md) | Questions not settled yet, and the comparisons to run before choosing |

## How it works

- A choice comes out of a discussion or of a step of the roadmap. It is
  recorded in `decisions.md` as one dated entry under its subject.
- When a choice changes, the entry is rewritten with the new date; the old
  one moves to *Superseded* only if its reason is worth keeping.
- A subject that needs more than a paragraph (the module model, the render
  graph, the audio graph…) gets its own file in this folder, linked from the
  table above, written when the roadmap reaches it.
- A design that is not implemented yet is still valid here. The code and its
  documentation in `docs/` describe what exists; this folder describes what
  is intended.
