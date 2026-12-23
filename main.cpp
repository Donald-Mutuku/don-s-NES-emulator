#include "Bus.h"
#include <iostream>

int main() { 
    Bus nes;
    int i;

    // these are all the instructions + operands run in this program
    uint8_t instructions[] = {
        0xA9, 0x05, 0x18, 0x69,
        0x03, 0x8D, 0x00, 0x02
    };

    // this writes each program to the corresponding bit, starting from $8000
    // and incrementing from there
    for (i = 0; i < 8; i++){
        nes.write(0x8000 + i, instructions[i]);
    }
    
    nes.write(0xFFFC, 0x00);
    nes.write(0xFFFD, 0x80);

    nes.cpu.reset();

    for (i = 0; i < 18; i++){
        nes.cpu.clock();
    }

    std::cout << "Accumulator: " << (int)nes.cpu.a << std::endl;
    std::cout << "RAM at $0200: " << (int)nes.read(0x0200) << std::endl;

    return 0;
}