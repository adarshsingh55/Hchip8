#include <iostream>
#include "chip8.h"
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip> // For std::hex and std::setw


int main(int argc, char *argv[])
{

    // std::cout << "hello adr chip8" << std::endl;
    // printf("Program name is: %s\n", argv[0]);

    if (argc == 1)
    {
        // printf("No extra command line arguments passed other than program name\n");
        return 1;
    }
    else
    {
        // printf("Number of arguments: %d\n", argc);
        // printf("The arguments are:\n");
        for (int i = 1; i < argc; i++)
        {
            // printf("Argument %d: %s\n", i, argv[i]);
        }
    }

    std::ifstream file(argv[1], std::ios::binary | std::ios::ate);
    std::streamsize size = file.tellg();
    if (!file){
        std::cout << "ROM size: " << size << " bytes\n";
        return 1;
    }

    file.seekg(0, std::ios::beg);

    // Use unsigned char for binary data to avoid sign-extension issues
    std::vector<unsigned char> buffer(size);
    if (file.read(reinterpret_cast<char *>(buffer.data()), size))
    {
        std::cout << "File Content (Hex Dump):";
        printBuffer(buffer);
    }
 
    
    Chip8 chip8;
    
    // copyt to memeory location 
    copyToMemory(buffer,chip8.memory);
//    printMemory(chip8.memory + 0x200, 256);
    //fetch opcode 
    // chip8.fetchOpcode(chip8.memory,chip8.opcode,chip8.pc);
    // chip8.decodeOpcode(chip8.opcode);

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
{
    std::cout << "SDL Init Failed: " << SDL_GetError() << "\n";
    return -1;
}

    MyDisplay myDisplay;
    MyKeybord myKeybord;
     bool running = true;
     SDL_Event event;

     
 bool step = false;

while (running)
{
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE)
        {
            step = true;
        }

        myKeybord.handleInput(event, chip8.keypad, running);
    }

    // if (step)
    // {
        chip8.fetchOpcode(chip8.memory, chip8.opcode, chip8.pc);
        chip8.decodeOpcode(chip8.opcode);

    //     step = false;
    // }

    myDisplay.drawGraphics(chip8.display);

    SDL_Delay(16);
}

    SDL_Quit();
    // myDisplay.drawGraphics(chip8.display);


    return 0;
}

//=================== your foutntions ===============================

//===================================================================




void printBuffer(const std::vector<unsigned char> &buffer)
{
    for (size_t i = 0; i < buffer.size(); ++i)
    {
        // Print 16 bytes per line
        if (i % 16 == 0)
        {
            std::cout << "\n"
                      << std::setfill('0') << std::setw(4) << std::hex << i << ": ";
        }

        // Print the hex value of the byte
        std::cout << std::setfill('0') << std::setw(2) << std::hex
                  << static_cast<int>(buffer[i]) << " ";
    }
    std::cout << std::dec << "\n"; // Reset to decimal for future output
}

void printMemory(const std::uint8_t* memory, size_t size)
{
    for (size_t i = 0; i < size; ++i)
    {
        // New line every 16 bytes
        if (i % 16 == 0)
        {
            std::cout << "\n"
                      << std::setfill('0') << std::setw(4)
                      << std::hex << i << ": ";
        }

        // Print each byte
        std::cout << std::setfill('0') << std::setw(2)
                  << std::hex << static_cast<int>(memory[i]) << " ";
    }

    std::cout << std::dec << "\n"; // reset to decimal
}

void copyToMemory(const std::vector<unsigned char> &buffer, std::uint8_t* memory)
{
    // Bounds check
    if (buffer.size() + 0x200 > 4096)
    {
        std::cout << "ROM too large to fit in memory\n";
        return;
    }

    for (size_t i = 0; i < buffer.size(); ++i)
    {
        memory[0x200 + i] = buffer[i];
    }

    std::cout << "ROM copied to memory successfully\n";
}

