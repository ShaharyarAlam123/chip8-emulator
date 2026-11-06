#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chip8.h"

// CHIP-8 Standard Fontset
uint8_t fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void chip8_init(Chip8 *cpu) {
    memset(cpu, 0, sizeof(Chip8));
    cpu->pc = 0x200; 
    for (int i = 0; i < 80; i++) {
        cpu->memory[0x50 + i] = fontset[i];
    }
}

bool chip8_load_rom(Chip8 *cpu, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) return false;
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    if (file_size > (4096 - 0x200)) { fclose(file); return false; }
    fread(&cpu->memory[0x200], 1, file_size, file);
    fclose(file);
    return true;
}

void chip8_cycle(Chip8 *cpu) {
    uint16_t opcode = (cpu->memory[cpu->pc] << 8) | cpu->memory[cpu->pc + 1];
    cpu->pc += 2;

    uint8_t op_type = (opcode & 0xF000) >> 12;
    uint8_t X       = (opcode & 0x0F00) >> 8;
    uint8_t Y       = (opcode & 0x00F0) >> 4;
    uint8_t N       =  opcode & 0x000F;
    uint8_t NN      =  opcode & 0x00FF;
    uint16_t NNN    =  opcode & 0x0FFF;

    switch (op_type) {
        case 0x0:
            if (opcode == 0x00E0) memset(cpu->gfx, 0, sizeof(cpu->gfx));
            else if (opcode == 0x00EE) cpu->pc = cpu->stack[--cpu->sp];
            break;
        case 0x1: cpu->pc = NNN; break;
        case 0x2: cpu->stack[cpu->sp++] = cpu->pc; cpu->pc = NNN; break;
        case 0x3: if (cpu->V[X] == NN) cpu->pc += 2; break;
        case 0x4: if (cpu->V[X] != NN) cpu->pc += 2; break;
        case 0x5: if (cpu->V[X] == cpu->V[Y]) cpu->pc += 2; break;
        case 0x6: cpu->V[X] = NN; break;
        case 0x7: cpu->V[X] += NN; break;
        case 0x8:
            switch(N) {
                case 0x0: cpu->V[X] = cpu->V[Y]; break;
                case 0x1: cpu->V[X] |= cpu->V[Y]; break;
                case 0x2: cpu->V[X] &= cpu->V[Y]; break;
                case 0x3: cpu->V[X] ^= cpu->V[Y]; break;
                case 0x4: {
                    uint16_t sum = cpu->V[X] + cpu->V[Y];
                    cpu->V[0xF] = (sum > 255) ? 1 : 0;
                    cpu->V[X] = sum & 0xFF;
                } break;
                case 0x5: {
                    cpu->V[0xF] = (cpu->V[X] > cpu->V[Y]) ? 1 : 0;
                    cpu->V[X] -= cpu->V[Y];
                } break;
                case 0x6: cpu->V[0xF] = (cpu->V[X] & 0x1); cpu->V[X] >>= 1; break;
                case 0x7: {
                    cpu->V[0xF] = (cpu->V[Y] > cpu->V[X]) ? 1 : 0;
                    cpu->V[X] = cpu->V[Y] - cpu->V[X];
                } break;
                case 0xE: cpu->V[0xF] = (cpu->V[X] & 0x80) >> 7; cpu->V[X] <<= 1; break;
            }
            break;
        case 0x9: if (cpu->V[X] != cpu->V[Y]) cpu->pc += 2; break;
        case 0xA: cpu->I = NNN; break;
        case 0xB: cpu->pc = NNN + cpu->V[0]; break;
        case 0xC: cpu->V[X] = (rand() % 256) & NN; break;
        case 0xD:
            {
                uint8_t x_pos = cpu->V[X] % 64;
                uint8_t y_pos = cpu->V[Y] % 32;
                cpu->V[0xF] = 0;
                for (int row = 0; row < N; row++) {
                    uint8_t sprite_byte = cpu->memory[cpu->I + row];
                    for (int col = 0; col < 8; col++) {
                        if ((sprite_byte & (0x80 >> col)) != 0) {
                            int target = (x_pos + col) + ((y_pos + row) * 64);
                            if (target < 64*32) {
                                if (cpu->gfx[target] == 1) cpu->V[0xF] = 1;
                                cpu->gfx[target] ^= 1;
                            }
                        }
                    }
                }
            } break;
        case 0xE:
            if (NN == 0x9E) { if (cpu->key[cpu->V[X]]) cpu->pc += 2; }
            else if (NN == 0xA1) { if (!cpu->key[cpu->V[X]]) cpu->pc += 2; }
            break;
        case 0xF:
            switch(NN) {
                case 0x07: cpu->V[X] = cpu->delay_timer; break;
                case 0x0A: // WAIT FOR KEY PRESS (Ye missing tha!)
                    {
                        bool key_pressed = false;
                        for (int i = 0; i < 16; i++) {
                            if (cpu->key[i] != 0) {
                                cpu->V[X] = i;
                                key_pressed = true;
                                break;
                            }
                        }
                        if (!key_pressed) {
                            cpu->pc -= 2; // Keep looping until key is pressed
                        }
                    }
                    break;
                case 0x15: cpu->delay_timer = cpu->V[X]; break;
                case 0x18: cpu->sound_timer = cpu->V[X]; break;
                case 0x1E: cpu->I += cpu->V[X]; break;
                case 0x29: cpu->I = 0x50 + (cpu->V[X] * 5); break;
                case 0x33:
                    cpu->memory[cpu->I]     = cpu->V[X] / 100;
                    cpu->memory[cpu->I + 1] = (cpu->V[X] / 10) % 10;
                    cpu->memory[cpu->I + 2] = (cpu->V[X] % 10);
                    break;
                case 0x55: for (int i = 0; i <= X; i++) cpu->memory[cpu->I + i] = cpu->V[i]; break;
                case 0x65: for (int i = 0; i <= X; i++) cpu->V[i] = cpu->memory[cpu->I + i]; break;
            }
            break;
    }
}