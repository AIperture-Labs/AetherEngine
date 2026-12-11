# Audio

Audio output, spatialization, synthesis. Ideas, not commitments: see the [index](README.md).

- **2026-11-05** · Audio: miniaudio (output, mixing, decoding, node graph) and Steam Audio (HRTF spatialization, occlusion, reverb). A modular synthesizer lives in the audio engine as graph nodes, edited as nodes in the editor: first basic C++ modules (oscillators, filters, envelopes, noise) for demos, advanced modules later in Pure Data (libpd) and Faust. Real-time DSP is C++ or compiled Faust only; Python assembles graphs and generates sounds offline.
