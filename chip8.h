#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t memory[4096];    // 4KB RAM
    uint8_t V[16];           // 16 Registers (V0-VF)
    uint16_t I;              // Index register
    uint16_t pc;             // Program Counter
    uint8_t gfx[64 * 32];    // Screen Display
    uint8_t delay_timer;     // Delay Timer
    uint8_t sound_timer;     // Sound Timer
    uint16_t stack[16];      // Stack
    uint16_t sp;             // Stack Pointer
    uint8_t key[16];         // Keypad
} Chip8;

void chip8_init(Chip8 *cpu);
bool chip8_load_rom(Chip8 *cpu, const char *filename);
void chip8_cycle(Chip8 *cpu);

#endif