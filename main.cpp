#include "Bus.h"
#include "olc6502.h"
#include <iostream>
#include <cstdint>

// instead of manually counting clock cycles, this function checks how many cycles the process needs
// and assigns as many clock cycles for each function automatically

int main() { 
    Bus nes;
    int i;

    // these are all the instructions + operands run in this program
    uint8_t instructions[] = {
        0xA9, 0x05, 0x18, 0x69,
        0x03, 0x8D, 0x00, 0x02
    };

    for (i = 0; i < 8; i++){
        nes.write(0x8000 + i, instructions[i]);
    }
    
    // configuring the reset vector
    nes.write(0xFFFC, 0x00);
    nes.write(0xFFFD, 0x80);

    nes.cpu.reset();

    // performs 8 reset cycles
    nes.cpu.step();

    for (i = 0; i < 4; i++){
        nes.cpu.step();
        std::cout << "Accumulator: " << (int)nes.cpu.a << std::endl;
        std::cout << std::hex << "Program counter: " << (int)nes.cpu.pc << std::endl;
        nes.cpu.current_state();
    }
    return 0;
}
