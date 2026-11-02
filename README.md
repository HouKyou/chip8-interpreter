# CHIP-8 Interpreter

A CHIP-8 interpreter written in C++20 using SDL3.

The project emulates the CHIP-8 virtual machine and includes instruction decoding and execution, graphics rendering, input handling, an interactive debugger, and an opcode disassembler.

---

## Features

- Complete CHIP-8 CPU implementation
- Opcode fetch, decode, and execution logic
- Opcode dispatch table architecture
- SDL3-based graphics rendering
- CHIP-8 keypad input support
- Interactive debugger
- Runtime state inspection
- Instruction disassembler
- ROM loading from file

---

## Architecture

### CPU

The CPU is responsible for:

- Opcode fetching
- Opcode decoding
- Opcode execution
- Register management
- Stack operations
- Memory access
- Delay and sound timer updates

### Memory Layout

| Region | Address |
|----------|----------|
| Font Table | 0x050 |
| Program Start | 0x200 |
| Total Memory | 4096 bytes |

### Display

The display is implemented as a monochrome framebuffer rendered through SDL3.

Resolution:

```text
64 x 32
```

Sprites are drawn using XOR rendering with collision detection through register VF.

### Input

Keyboard mapping:

```text
 CHIP-8        Keyboard

 1 2 3 C       1 2 3 4
 4 5 6 D       Q W E R
 7 8 9 E       A S D F
 A 0 B F       Z X C V
```

### Debugger

The debugger provides runtime inspection tools.

Controls:

```text
F5   Resume execution
F6   Pause execution
F10  Execute one instruction
```

Available information:

- Program Counter (PC)
- Current Opcode
- Index Register (I)
- Stack Pointer (SP)
- Stack contents
- Register state dump
- Nearby instruction disassembly

### Disassembler

The disassembler converts raw CHIP-8 opcodes into human-readable instructions.

Examples:

```text
6AFF  -> LD VA, 0xFF
7A01  -> ADD VA, 0x01
DAB5  -> DRW VA, VB, 0x5
```

---

## Project Structure

```text
include/
├── Chip8.hpp
├── Debugger.hpp
├── Disassembler.hpp
└── SDLApp.hpp

src/
├── Chip8.cpp
├── Debugger.cpp
├── Disassembler.cpp
├── SDLApp.cpp
└── main.cpp
```

---

## Building

### Requirements

- C++20 compiler
- CMake 3.20+
- SDL3

SDL3 will be downloaded automatically if it is not already installed on the system.

### Build

```bash
cmake -B build
cmake --build build
```

### Run

```bash
./build/chip8 <rom_file>
```

Example:

```bash
./build/chip8 roms/PONG.ch8
```

---

This project was developed for educational purposes and to explore:
