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

void Chip8::fetchOpcode(std::uint8_t* memory,uint16_t &opcode,uint16_t &pc){
    std::cout<<"inside the fetch opcode "<<std::endl;
    opcode=(uint16_t)memory[pc]<<8 | memory[pc+1];
    std::cout<< "\n"
                      << std::setfill('0') << std::setw(4)<<std::hex<<opcode<<std::endl;
    std::cout << std::dec << "\n"; 
    pc =pc+2;
}
