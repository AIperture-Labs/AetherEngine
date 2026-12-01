# Design patterns

Before coding a solution, name the problem it solves. When a pattern below
answers that problem, use it and name it in the PR; otherwise take the
simplest solution. Each pattern links to its problem, solution, example and
limits in [docs/design-patterns.md](../../docs/design-patterns.md).

| Pattern                                                              | Use it when                                                       | Not when                                              |
| -------------------------------------------------------------------- | ----------------------------------------------------------------- | ----------------------------------------------------- |
| [Command](../../docs/design-patterns.md#command)                     | An action must be remapped, queued, undone, replayed or sent      | A direct call with nothing to store does              |
| [Flyweight](../../docs/design-patterns.md#flyweight)                 | Many objects repeat the same heavy data                           | The shared data changes per instance                  |
| [Observer](../../docs/design-patterns.md#observer)                   | A system reacts to events of another it must not know             | The handling must be deferred (Event Queue)           |
| [Prototype](../../docs/design-patterns.md#prototype)                 | Kinds of objects are defined from other ones, in data             | A virtual `clone()` hierarchy would only copy values  |
| [Singleton](../../docs/design-patterns.md#singleton)                 | Never: pass the object, or use a Service Locator                  | —                                                     |
| [State](../../docs/design-patterns.md#state)                         | Behaviour depends on a mode, with flags turning into bugs         | Two or three modes fit in a `switch`                  |
| [Double Buffer](../../docs/design-patterns.md#double-buffer)         | State is read while it is written in the same frame               | Reads and writes never overlap                        |
| [Game Loop](../../docs/design-patterns.md#game-loop)                 | The game time must not depend on the speed of the machine         | The platform owns the loop                            |
| [Update Method](../../docs/design-patterns.md#update-method)         | Independent objects each act every frame                          | Many objects: use components processed in arrays      |
| [Bytecode](../../docs/design-patterns.md#bytecode)                   | Behaviour is authored as data, safely, without a rebuild          | Lua already covers it                                 |
| [Subclass Sandbox](../../docs/design-patterns.md#subclass-sandbox)   | Many subclasses need the same set of engine operations            | Few subclasses, or the base class would do everything |
| [Type Object](../../docs/design-patterns.md#type-object)             | Kinds differ by data and new ones come from content               | Kinds differ by behaviour                             |
| [Component](../../docs/design-patterns.md#component)                 | An entity spans several domains (physics, rendering, AI)          | A small object with one job                           |
| [Event Queue](../../docs/design-patterns.md#event-queue)             | The sender must not wait for, or run, its receivers               | The receiver needs the state of the moment            |
| [Service Locator](../../docs/design-patterns.md#service-locator)     | A service is used across the whole program                        | Passing the service is practical                      |
| [Data Locality](../../docs/design-patterns.md#data-locality)         | Profiling shows cache misses in code that runs a lot              | Code that is not hot                                  |
| [Dirty Flag](../../docs/design-patterns.md#dirty-flag)               | Derived data is costly and its inputs change more than it is read | The computation is cheap                              |
| [Object Pool](../../docs/design-patterns.md#object-pool)             | Objects are created and destroyed many times per frame            | Few or long-lived objects                             |
| [Spatial Partition](../../docs/design-patterns.md#spatial-partition) | Queries by position over many objects                             | Few objects: test them all                            |
