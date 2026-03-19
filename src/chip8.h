#ifndef CHIP8_H
#define CHIP8_H

#include <cstddef>
#include <stack>
#include <cstdint>
#include <vector>

void printBuffer(const std::vector<unsigned char> &buffer);
void copyToMemory(const std::vector<unsigned char> &buffer,std::uint8_t* memory);
void printMemory(const std::uint8_t* memory, size_t size);

class Chip8
{
public:
    Chip8();

    std::uint8_t memory[4096];
    std::uint8_t V[16];
    std::uint16_t I;
    std::uint8_t delay_timer;
    std::uint8_t sound_timer;
    std::uint8_t keypad[16];
    std::uint8_t     display[64 * 32];   

    const uint16_t startLocation =0x200;
    
    uint16_t pc=startLocation;
    uint16_t opcode;

    std::stack<uint16_t> stack;
    std::uint8_t sp=0;

    bool romfile();

    void fetchOpcode(std::uint8_t* memory,uint16_t &opcode,uint16_t &pc);


};

#endif