# Arduino Console Emulator

Small C++ project to run Arduino-style code on desktop (Linux/Windows) using a lightweight PC stub.

## What it includes

- `library_under_test`: static library with your Arduino-oriented source code (`src/`).
- `arduino_pc_stub`: desktop shim for common Arduino APIs (`Serial`, `millis()`, `delay()`, `F()`, etc.).
- `arduino_console_emulator`: console executable that runs `setup()` once and `loop()` continuously.

## Requirements

- CMake 3.20+
- A C++17 compiler
- Ninja (recommended, used by included presets)

## Quick start

From the project root:

```bash
cmake --preset ninja-debug
cmake --build --preset ninja-debug
./build/ninja-debug/arduino_console_emulator
```

Release build:

```bash
cmake --preset ninja-release
cmake --build --preset ninja-release
./build/ninja-release/arduino_console_emulator
```

Stop the emulator with `Ctrl+C`.

## Project layout

- `src/`: code under test (`LibUnderTest.*` and your library sources).
- `pc-arduino-stub/`: Arduino compatibility layer for desktop builds.
- `tests/`: emulator entrypoint and console harness.
- `examples/`: place usage examples.

## Notes

- The emulator target requires `ARDUINO_USE_PC_STUB=ON`.
- Current presets already enable:
  - `ARDUINO_USE_PC_STUB=ON`
  - `ARDUINO_EMU_BUILD_CONSOLE=ON`
