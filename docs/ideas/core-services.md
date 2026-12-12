# Core services

Logging, errors, memory, validation, profiling, math. Ideas, not commitments: see the [index](README.md).

- **2026-12-11** · Logging: spdlog, behind the engine's own header and `AETHER_LOG_*` macros (severities, per-module categories, console and file). spdlog stays private to `core`, so the backend can change without touching the callers. Synchronous for now; spdlog's asynchronous mode replaces it when a frame needs it. Replaces the in-house logger of 2026-11, to have less code to maintain.
- **2026-11-09** · Errors: engine code avoids exceptions, so a failure never stops the program: `Result<T>` / `Status` over `std::expected`, the standard APIs that do not throw, out-of-memory is fatal. Building without exceptions is decided after measurements ([legacy-2 #32](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/32)).
- **2026-11-09** · Memory: the allocator strategy (mimalloc or rpmalloc as global allocator, `std::pmr` frame arenas and pools, no separate container library by default) is chosen from Tracy measurements ([legacy-2 #31](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/31), [legacy-2 #34](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/34)).
- **2026-11-10** · Validation, like Vulkan's: build profiles (`Debug`, `Development`, `Shipping`) compile checks and logs in or out, with macros in `core` (assertions, log macros that drop their arguments below the minimum severity); the native validation of external libraries is routed to the logger; module APIs get in-house validation layers, enabled at launch without rebuilding and absent from Shipping, designed with the plugin model ([legacy-2 #7](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/7), [legacy-2 #36](https://github.com/AIperture-Labs/AetherEngine-legacy-2/issues/36)). Vulkan itself uses `VK_LAYER_KHRONOS_validation` outside Shipping, its messages routed to the logger.
- **2026-11-05** · Profiling: Tracy (CPU/GPU timings, memory, locks). GPU debugging: RenderDoc, with its in-app capture API later.
- **2026-11-05** · Crash reporting with Sentry Native (minidumps). Memory: allocation tracking per subsystem through our allocators and Tracy, leak detection at shutdown, dumps on crash.
- **2026-11-05** · Math: glm via vcpkg. `core` defines the engine nomenclature as aliases (`u32`, `f32`, `Vec3`, `Mat4`, `Quat`…); real wrapper classes only where a need appears.

## Superseded

- **2026-11-05** · Logging: in-house logger with severities, per-module categories, console and file sinks. The interface is async-ready; a synchronous version first, then a background thread that flushes on fatal errors.
