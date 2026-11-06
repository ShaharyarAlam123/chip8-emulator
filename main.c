#include <stdio.h>
#include <SDL2/SDL.h>
#include <time.h>
#include "chip8.h"

// Map PC Keyboard to CHIP-8 Hex Keypad
void process_keyboard(Chip8 *cpu, SDL_Event *e, bool is_pressed) {
    uint8_t state = is_pressed ? 1 : 0;
    switch (e->key.keysym.sym) {
        case SDLK_1: cpu->key[0x1] = state; break;
        case SDLK_2: cpu->key[0x2] = state; break;
        case SDLK_3: cpu->key[0x3] = state; break;
        case SDLK_4: cpu->key[0xC] = state; break;
        case SDLK_q: cpu->key[0x4] = state; break;
        case SDLK_w: cpu->key[0x5] = state; break;
        case SDLK_e: cpu->key[0x6] = state; break;
        case SDLK_r: cpu->key[0xD] = state; break;
        case SDLK_a: cpu->key[0x7] = state; break;
        case SDLK_s: cpu->key[0x8] = state; break;
        case SDLK_d: cpu->key[0x9] = state; break;
        case SDLK_f: cpu->key[0xE] = state; break;
        case SDLK_z: cpu->key[0xA] = state; break;
        case SDLK_x: cpu->key[0x0] = state; break;
        case SDLK_c: cpu->key[0xB] = state; break;
        case SDLK_v: cpu->key[0xF] = state; break;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: ./chip8 <path_to_rom>\n");
        return 1;
    }

    srand(time(NULL)); // Seed random number generator for games
    Chip8 cpu;
    chip8_init(&cpu);

    if (!chip8_load_rom(&cpu, argv[1])) return 1;

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("CHIP-8 Emulator",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          640, 320, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                             SDL_TEXTUREACCESS_STREAMING, 64, 32);

    uint32_t pixels[64 * 32];
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            else if (event.type == SDL_KEYDOWN) process_keyboard(&cpu, &event, true);
            else if (event.type == SDL_KEYUP) process_keyboard(&cpu, &event, false);
        }

        // Run CPU cycles for this frame
        for (int i = 0; i < 10; i++) {
            chip8_cycle(&cpu);
        }

        // Update Timers at 60Hz
        if (cpu.delay_timer > 0) cpu.delay_timer--;
        if (cpu.sound_timer > 0) cpu.sound_timer--;

        // Draw Screen
        for (int i = 0; i < 64 * 32; i++) {
            pixels[i] = (cpu.gfx[i] == 1) ? 0xFFFFFFFF : 0x000000FF; 
        }
        SDL_UpdateTexture(texture, NULL, pixels, 64 * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 Frames Per Second
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}