# CHIP-8 Emulator

A CHIP-8 virtual machine built from scratch in C, with SDL2 for graphics rendering.

## What it does
Emulates the CHIP-8 architecture: reads compiled ROM files (.ch8) and executes them exactly as original CHIP-8 hardware would — implementing the CPU's fetch-decode-execute cycle, memory-mapped registers, and a 64x32 pixel display.

## Demo
**IBM Logo ROM running:**
<img width="1361" height="695" alt="ibm-logo" src="https://github.com/user-attachments/assets/12099247-bf4c-4ab5-9f35-cc7e197d0b9e" />

**Tetris ROM running:**
<img width="1361" height="694" alt="tetris" src="https://github.com/user-attachments/assets/30e7d8bf-2664-4e19-ba4c-f3f6caf2a4c2" />



## Features
- Full opcode set implementation (35 CHIP-8 instructions)
- 16 general-purpose registers (V0–VF)
- Stack-based subroutine calls
- Delay and sound timers
- 64x32 monochrome display via SDL2
- Tested with IBM Logo and Tetris ROMs

## How it works
The CPU struct holds memory, registers, stack, and timers (see `chip8.h`). Each cycle:
1. Fetch 2-byte opcode from memory at the program counter
2. Decode which instruction it maps to
3. Execute (update registers/memory/display accordingly)

## Built with
- C
- SDL2 (rendering)

## Run it
```bash
make
./chip8 <path_to_rom>
```

## What I learned
Building this taught me how a CPU actually processes instructions at the binary level — memory addressing, opcode decoding, and how display output maps to raw pixel data in memory.
