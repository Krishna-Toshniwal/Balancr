# Balancr

Transparent, reference-based audio mastering — a real-time **VST3 / Standalone** plugin built with C++ and JUCE, designed as the deployment layer for a differentiable-DSP optimization pipeline.

The goal is not another black-box mastering service: every parameter the engine applies is visible, editable, and inspectable in the UI.

## Project status (Stage 1)

This repository contains the completed real-time C++ engine. The offline optimization layer is **not included yet** and is planned for Stage 2. The empirical results discussed in the report refer to the offline research prototype; they are not reproduced by this repository.

| Area | Status |
| --- | --- |
| Real-time mastering engine (EQ, multiband comp, saturator, imager, limiter) | ✅ Implemented |
| Custom JUCE UI (module views, meters, signal map, presets) | ✅ Implemented |
| DSP regression tests (sample-rate sweeps, PDC, true peak, mono safety) | ✅ Implemented |
| PyTorch / Diff-DSP optimizer | ⏳ Stage 2 — not in this repo |
| JSON parameter bridge (optimizer → plugin) | ⏳ Stage 2 |
| CI packaging / signed installers | ⏳ Planned |

## Repository layout

```
plugin/     C++/JUCE source, CMake build, DSP test suite
paper/      LaTeX sources, figures, and compiled paper
docs/       BE report (Markdown/DOCX), figures, generator scripts
```

## Engine overview

Signal path: `Input → EQ → Multiband Compressor → Saturator → Color Bass Resonator → Stereo Imager → Brickwall Limiter → Output`

- **EQ** — 8 flexible bands, TPT state-variable filters, 12/24 dB-per-octave slopes, stereo/mid/side/left/right routing, click-free coefficient smoothing.
- **Multiband compressor** — 3 bands with Linkwitz-Riley 4th-order crossovers, soft knee, peak/RMS detector blend, sidechain HPF, lookahead.
- **Saturator** — tape/tube/soft-clip modes, 4x oversampled, DC blocking, mix and auto-gain.
- **Stereo imager** — width, mono-maker, balance, mono-safety protection.
- **Limiter** — lookahead brickwall with 4x/8x oversampled true-peak detection, fixed 5 ms PDC, monotone-deque gain scheduling.
- **Metering** — peak, true peak, LUFS, gain reduction, stereo correlation, per-stage signal map.

## Build

Requirements: CMake ≥ 3.22, a C++17 compiler, and a JUCE source tree (JUCE 7 or 8).

```powershell
cmake -S plugin -B plugin/build -DJUCE_DIR="D:/vst-dev/JUCE"
cmake --build plugin/build --config Release
```

`JUCE_DIR` defaults to `D:/vst-dev/JUCE`; override it for your machine.

Build outputs (Windows): `plugin/build/MasteringChain_artefacts/Release/VST3/` and `.../Standalone/`.

## Tests

```powershell
ctest --test-dir plugin/build -C Release --output-on-failure
```

Or run the test binary directly: `plugin/build/MasteringChainTests_artefacts/Release/MasteringChainTests.exe`.

The suite covers filter slopes at 44.1/48/96/192 kHz, LR4 crossover flatness, impulse energy conservation, adversarial inter-sample true-peak limiting, saturation DC blocking, mono-maker attenuation, preset isolation, and fixed PDC alignment.

## Report and paper

- `docs/BALANCR_PROJECT_REPORT_DOCUMENTATION.md` — report source.
- `docs/Balancr_Final_BE_Project_Report.docx` — compiled report.
- `docs/report_figures/` — generated figures.
- `paper/` — LaTeX paper sources and compiled PDFs.

## Team

B.E. Electronics & Computer Engineering, Pune Institute of Computer Technology (PICT), 2026–27.

## License

Not finalized. JUCE is dual-licensed (AGPLv3 or commercial); the repository will use a license compatible with the JUCE terms before any public release.
