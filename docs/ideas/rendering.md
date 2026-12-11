# Rendering

Vulkan, shaders, render graph, advanced rendering, VFX. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · Vulkan: the C API with volk and VMA, wrapped in thin C++ RAII types with a deferred deletion queue. Minimum version 1.4.
- **2026-11-05** · Shaders: Slang, compiled to SPIR-V at build time.
- **2026-11-05** · Rendering architecture: a render graph from the start (passes declare what they read and write; the engine derives order, barriers and transient memory) with bindless resources.
- **2026-11-05** · Advanced rendering, after ray tracing and in this order, each as a demo: path tracing (reference renderer), real-time global illumination, GPU particles, fluids (compute), virtualized geometry with meshlets and mesh shaders (meshoptimizer).
- **2026-11-05** · Visual effects: a node-based VFX system (Niagara-like) with GPU particles; volumetric fire and smoke as grid fluid simulation in compute shaders, with volumetric rendering also used for fog and clouds; a water system (ocean waves, rivers, lakes, reflections, refraction, caustics) and particle-based liquid simulation. Part of the fluids work.
