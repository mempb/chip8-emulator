# CHIP-8 Emulator

A CHIP-8 emulator written in C, wrapped in Qt. Built as a learning project to gain low-level C experience and emulation.

CHIP-8 is an interpreted programming language from the 1970s, originally designed to make game development easier on early microcomputers. It's not a real hardware system, but a virtual machine that runs on top of whatever hardware you have.

---

## Specs

- **Memory:** 4 KB RAM
  - `0x000–0x1FF` — reserved (interpreter, font data lives here)
  - `0x200` — ROM loads here; PC starts here
  - `0xFFF` — top of RAM
- **Display:** 64×32 pixels, monochrome
- **Font:** 16 characters (0–F), each 5 bytes tall, stored at `0x050–0x09F`
- **PC:** points to the current instruction in memory
- **Index register I:** 16-bit, points at locations in memory
- **Stack:** holds 16-bit addresses for subroutine calls/returns
- **Delay timer:** 8-bit, decremented at 60 Hz
- **Sound timer:** 8-bit, same as delay timer; emits a beep while non-zero
- **Registers:** 16 × 8-bit general-purpose (V0–VF); VF doubles as a flag register

### Implemented Opcodes

| Opcode | Description |
|--------|-------------|
| `00E0` | Clears screen |
| `00EE` | Returns from subroutine |
| `1NNN` | Jumps to address NNN |
| `2NNN` | Calls subroutine at NNN |
| `3XNN` | Skips if reg VX == NN |
| `4XNN` | Skips if reg VX != NN |
| `5XY0` | skips if reg VX == VY |
| `6XNN` | Set reg VX = NN |
| `7XNN` | Adds NN to register VX |
| `8XYN` | ALU - Arithmetic and Bitwise operations |
| `9XY0` | Skips if VX != VY |
| `ANNN` | Sets index register I = NNN |
| `BNNN` | Jumps to NNN + V0 |
| `CXNN` | VX = random byte AND NN |
| `DXYN` | Draws sprite at (VX, VY), N bytes tall; clips at screen edges |
| `EX9E` | Skips if key VX is pressed |
| `EXA1` | Skips if key VX is not pressed |
| `FX07` | VX = delay timer |
| `FX0A` | Waits for a key press, stores it in VX |
| `FX15` | Delay timer = VX |
| `FX18` | Sound timer = VX |
| `FX1E` | I += VX |
| `FX29` | I = font sprite address for digit VX |
| `FX33` | Stores BCD of VX at I, I+1, I+2 |
| `FX55` | Stores V0–VX in memory starting at I |
| `FX65` | Loads V0–VX from memory starting at I |

---

**IBM Logo ROM**

![Pong demo](docs/pong.gif)

## Usage

- **File → Open ROM...** loads a `.ch8` / `.c8` file (the dialog starts in `roms/`). ROMs over 3584 bytes are rejected.
- **File → Pause / Resume** (`P`), **Reset** (`F5`) reloads the current ROM, **Exit**.
- Emulation runs at about 600 instructions/second, with timers ticking at 60 Hz.

**Keypad mapping** (QWERTY → CHIP-8 hex pad):

```
1 2 3 4        1 2 3 C
Q W E R   →    4 5 6 D
A S D F        7 8 9 E
Z X C V        A 0 B F
```

---

## Project Structure

```
src/        emulator core (chip8.c/.h) and Qt frontend (chip8screen, mainwindow, main)
roms/       test and sample ROMs
docs/       screenshots
build-*.sh  Linux and Windows build scripts
```

## TODO

- Sound (beep while the sound timer is non-zero)
- `FX0A` wait for key release
- Stack bounds checking
- Resizable window
- Hardware keypad (Raspberry Pi Pico, separate companion project)

---

## Dependencies

**Linux:**

```sh
# Debian Based
sudo apt update
sudo apt install build-essential cmake qt6-base-dev

# Arch-based
sudo pacman -S base-devel cmake qt6-base
```

**Windows:**

```sh
# in MSYS UCRT64 terminal
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-qt6-base
```

- Add ``` C:\msys64\ucrt64\bin ``` to Windows System PATH

---

## Build & Run

**Linux:**

```sh
chmod +x build-linux.sh
./build-linux.sh          # Linux build script
./build/CHIP-8            # Run the binary
```

**Windows:**

```sh
# in MSYS UCRT64 terminal
cd /c/.../chip8-emulator
./build-windows.sh        # Windows build script
./build/CHIP-8.exe        # Run the binary
```

---

## References

- https://tobiasvl.github.io/blog/write-a-chip-8-emulator/
- http://devernay.free.fr/hacks/chip8/C8TECH10.HTM#0.1
- https://doc.qt.io/qt-6/
- https://www.raspberrypi.com/documentation/pico-sdk/
- https://github.com/hathach/tinyusb