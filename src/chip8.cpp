#include "chip8.h"
#include <iostream>
#include <cstddef>
#include <fstream>
#include <string>
#include <iomanip>

Chip8::Chip8() : memory{}, V{}, I{}, delay_timer{}, sound_timer{}, keypad{}, display{}
{
    std::cout << "Chip8 initialized" << std::endl;
    romfile();
}

bool Chip8::romfile()
{
    std::cout << "Loading ROM file..." << std::endl;

    // Implement ROM loading logic here
    return true; // Return true if ROM loading is successful, false otherwise
}

MyDisplay::MyDisplay()
{
    std::cout << "Initializing Display...\n";

    window = SDL_CreateWindow("CHIP-8",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              640, 320,
                              SDL_WINDOW_SHOWN);

    if (!window)
        std::cout << "Window Error: " << SDL_GetError() << "\n";

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!renderer)
        std::cout << "Renderer Error: " << SDL_GetError() << "\n";
}
void MyDisplay::drawGraphics(std::uint8_t display[64 * 32])
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int y = 0; y < 32; y++)
    {
        for (int x = 0; x < 64; x++)
        {
            if (display[y * 64 + x])
            {
                SDL_Rect rect;
                rect.x = x * SCALE;
                rect.y = y * SCALE;
                rect.w = SCALE;
                rect.h = SCALE;

                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

void Chip8::clearDisplay()
{
    memset(display, 0, sizeof(display));
}

void Chip8::fetchOpcode(std::uint8_t *memory, uint16_t &opcode, uint16_t &pc)
{
    std::cout << "inside the fetch opcode " << std::endl;
    opcode = (uint16_t)memory[pc] << 8 | memory[pc + 1];
    // std::cout<< "\n"
    //                   << std::setfill('0') << std::setw(4)<<std::hex<<opcode<<std::endl;
    // std::cout << std::dec << "\n";
    pc = pc + 2;
}

void Chip8::decodeOpcode(uint16_t &opcode)
{
    std::cout << "inside decodeOpcode" << std::endl;
    std::cout << "\n"
              << std::setfill('0') << std::setw(4) << std::hex << opcode << std::endl;
    std::cout << "\n"
              << std::setfill('0') << std::setw(4) << std::hex << (opcode & 0xF000) << std::endl;
    std::cout << std::dec << "\n";

    uint16_t nnn = opcode & 0x0FFF;
    uint8_t kk = opcode & 0x00FF;
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = opcode & 0x000F;

    switch (opcode & 0xF000)
    {
    case 0x0000:
    {
        switch (opcode)
        {
        case 0x00E0:
            clearDisplay();
            break;

        case 0x00EE:
            if (sp > 0)
            {
                sp--;
                pc = stack.top();
                stack.pop();
                std::cout << "Returned from subroutine" << std::endl;
            }
            break;
        default:
            // 0nnn → ignored
            pc += 2;
            break;
        }
        break;
    }
   case 0x1000:
{
    pc = opcode & 0x0FFF;
    break;
}
    
    case 0x4000:
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    if (V[x] != kk)
        pc += 4;
    else
        pc += 2;

    break;
}
    case 0x6000:
    {
        uint8_t x = (opcode & 0x0F00) >> 8; // → 4
        uint8_t kk = opcode & 0x00FF;       // → 0x01

        V[x] = kk;

        pc += 2;
        break;
    }
case 0x7000:
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t kk = opcode & 0x00FF;

    V[x] += kk;

    pc += 2;
    break;
}

case 0x8000:
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    switch (opcode & 0x000F)
    {
        case 0x0:
            V[x] = V[y];
            break;

        case 0x5: // 🔥 REQUIRED
            V[0xF] = (V[x] > V[y]) ? 1 : 0;
            V[x] -= V[y];
            break;

        case 0xE: // also used later
            V[0xF] = (V[x] & 0x80) >> 7;
            V[x] <<= 1;
            break;
    }

    pc += 2;
    break;
}
    case 0xA000:
{
    uint16_t addr = opcode & 0x0FFF;

    I = addr;

    pc += 2;
    break;
}
  case 0xD000:
{
    uint8_t xPos = V[(opcode & 0x0F00) >> 8];
    uint8_t yPos = V[(opcode & 0x00F0) >> 4];
    uint8_t height = opcode & 0x000F;

    V[0xF] = 0;

    for (int row = 0; row < height; row++)
    {
        uint8_t sprite = memory[I + row];

        for (int col = 0; col < 8; col++)
        {
            if (sprite & (0x80 >> col))
            {
                int px = (xPos + col) % 64;
                int py = (yPos + row) % 32;

                int index = px + py * 64;

                // 🔥 CHECK collision BEFORE XOR
                if (display[index] == 1)
                    V[0xF] = 1;

                display[index] ^= 1;
            }
        }
    }

    pc += 2;
    break;
}
    default:
        break;
    }
}

void MyKeybord::handleInput(SDL_Event &event, uint8_t keypad[16], bool &running)
{
    bool pressed = (event.type == SDL_KEYDOWN);

    if (pressed) // only print on press, not release
    {
        std::cout << "KEY DOWN detected\n";
        switch (event.key.keysym.sym)
        {
        case SDLK_1:
            keypad[0x1] = 1;
            std::cout << "Key 1 pressed\n";
            break;

        case SDLK_2:
            keypad[0x2] = 1;
            std::cout << "Key 2 pressed\n";
            break;

        case SDLK_3:
            keypad[0x3] = 1;
            std::cout << "Key 3 pressed\n";
            break;

        case SDLK_4:
            keypad[0xC] = 1;
            std::cout << "Key 4 pressed (C)\n";
            break;

        case SDLK_q:
            keypad[0x4] = 1;
            std::cout << "Key Q pressed\n";
            break;

        case SDLK_w:
            keypad[0x5] = 1;
            std::cout << "Key W pressed\n";
            break;

        case SDLK_e:
            keypad[0x6] = 1;
            std::cout << "Key E pressed\n";
            break;

        case SDLK_r:
            keypad[0xD] = 1;
            std::cout << "Key R pressed (D)\n";
            break;

        case SDLK_a:
            keypad[0x7] = 1;
            std::cout << "Key A pressed\n";
            break;

        case SDLK_s:
            keypad[0x8] = 1;
            std::cout << "Key S pressed\n";
            break;

        case SDLK_d:
            keypad[0x9] = 1;
            std::cout << "Key D pressed\n";
            break;

        case SDLK_f:
            keypad[0xE] = 1;
            std::cout << "Key F pressed (E)\n";
            break;

        case SDLK_z:
            keypad[0xA] = 1;
            std::cout << "Key Z pressed\n";
            break;

        case SDLK_x:
            keypad[0x0] = 1;
            std::cout << "Key X pressed (0)\n";
            break;

        case SDLK_c:
            keypad[0xB] = 1;
            std::cout << "Key C pressed\n";
            break;

        case SDLK_v:
            keypad[0xF] = 1;
            std::cout << "Key V pressed (F)\n";
            break;

        case SDLK_ESCAPE:
            running = false;
            std::cout << "Escape pressed\n";
            break;
        }
    }
    else
    {
        // key released → reset keypad
        switch (event.key.keysym.sym)
        {
        case SDLK_1:
            keypad[0x1] = 0;
            break;
        case SDLK_2:
            keypad[0x2] = 0;
            break;
        case SDLK_3:
            keypad[0x3] = 0;
            break;
        case SDLK_4:
            keypad[0xC] = 0;
            break;

        case SDLK_q:
            keypad[0x4] = 0;
            break;
        case SDLK_w:
            keypad[0x5] = 0;
            break;
        case SDLK_e:
            keypad[0x6] = 0;
            break;
        case SDLK_r:
            keypad[0xD] = 0;
            break;

        case SDLK_a:
            keypad[0x7] = 0;
            break;
        case SDLK_s:
            keypad[0x8] = 0;
            break;
        case SDLK_d:
            keypad[0x9] = 0;
            break;
        case SDLK_f:
            keypad[0xE] = 0;
            break;

        case SDLK_z:
            keypad[0xA] = 0;
            break;
        case SDLK_x:
            keypad[0x0] = 0;
            break;
        case SDLK_c:
            keypad[0xB] = 0;
            break;
        case SDLK_v:
            keypad[0xF] = 0;
            break;
        }
    }
}

void MySpeaker::playSound(void audioCallback(void *userdata, Uint8 *stream, int len))
{
    // static int phase = 0;

    //     for (int i = 0; i < len; i++)
    //     {
    //         stream[i] = (phase++ % 100 < 50) ? 255 : 0;
    //     }
}