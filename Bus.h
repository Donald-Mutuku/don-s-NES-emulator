#pragma once
#include <cstdint>
#include "olc6502.h"
#include <array>

class Bus 
{
public:
    Bus();
    ~Bus();

public: // devices connected to the bus
    olc6502 cpu;

    // fake RAM
    std::array<uint8_t, 64 * 1024> ram;

public: // the read and write functions for the bus
    // when writing, it takes a 16-bit address to write to and 8-bit data to write to it
    // void shows that it does not return any value after running
    void write(uint16_t addr, uint8_t data);
    // when reading, it uses the address to locate the data, then outputs an 8-bit integer from it
    uint8_t read(uint16_t addr, bool bReadOnly = false);
};