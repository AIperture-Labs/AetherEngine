# Architecture

The engine as it is built, drawn step by step: this page follows the code
and changes with each step of the [roadmap](../ROADMAP.md). The split the
engine may grow into is an idea kept in
[ideas/target-architecture.md](ideas/target-architecture.md).

```mermaid
flowchart TD
  core["core<br/>types, logger, assertions, errors"]
  core -.-> spdlog["spdlog"]
  core -.-> std["C++23 standard library"]
```

| Module | Depends on | Content |
| --- | --- | --- |
| `core` | the C++23 standard library, spdlog | Base types, logger, assertions, errors with `std::expected` |
