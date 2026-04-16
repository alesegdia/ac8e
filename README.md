# AC8E /*a.θei̯.te*/

**A**nother **C**hip **8** **E**mulator, written in C++23, using SDL2 for rendering and input, built with CMake and Conan.

## Building

**Prerequisites:** CMake ≥ 3.16, Conan 2, Visual Studio 2022 (or any C++23-capable toolchain), SDL2 (provided via Conan).

```bash
# Install dependencies
conan install . --output-folder=build --build=missing

# Configure & build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Debug
```

The executable is placed in `build/Debug/chip8emu.exe`.

## Usage

```
chip8emu <path/to/rom>
```

| Key | CHIP-8 key |
|-----|-----------|
| `1` `2` `3` `4` | `1` `2` `3` `C` |
| `Q` `W` `E` `R` | `4` `5` `6` `D` |
| `A` `S` `D` `F` | `7` `8` `9` `E` |
| `Z` `X` `C` `V` | `A` `0` `B` `F` |
| `Escape` | Quit |

## Code Structure

All source lives under `src/`. Each translation unit maps to a single CHIP-8 subsystem.

| File | Description |
|------|-------------|
| `constants.h` | `constexpr` hardware limits in namespace `C8` (RAM size, screen dimensions, clock speed, etc.) |
| `Memory.h/.cpp` | 4 KB RAM array; loads the built-in hex font and reads ROM files into memory |
| `Display.h/.cpp` | 64×32 pixel framebuffer; handles XOR sprite drawing with collision detection and a dirty flag |
| `Keyboard.h/.cpp` | 16-key hex keypad state; tracks which keys are held and the last key pressed (used by the wait-for-key opcode) |
| `CPU.h/.cpp` | Fetch–decode–execute loop; implements all 35 standard CHIP-8 opcodes and the delay/sound timers |
| `Chip8.h/.cpp` | Facade that owns and wires Memory, Display, Keyboard, and CPU together under a single public interface |
| `Platform.h/.cpp` | SDL2 wrapper: window, renderer, streaming texture, and a 440 Hz square-wave audio buzzer |
| `main.cpp` | Fixed-timestep loop (~11 CPU cycles per 60 Hz frame); dispatches events, triggers rendering, and controls the buzzer |

## References

### CHIP-8

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM) — the canonical opcode reference
- [Tobias V. Langhoff's Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) — step-by-step walkthrough with emphasis on quirks
- [CHIP-8 ROMs by dmatlack & kripod](https://github.com/kripod/chip8-roms/) — a collection of public domain CHIP-8 ROMs

