#include "Bus.h"

Bus::Bus() {
    // this clears RAM contents
    for (auto &i : ram) i = 0x00;

    // connect CPU to the bus
    cpu.ConnectBus(this);
}

Bus::~Bus() {
}

// write function
void Bus::write(uint16_t addr, uint8_t data) {
    // defines the range of addresses that the RAM can access
    if (addr >= 0x0000 && addr <= 0xFFFF)
        ram[addr] = data;
}

// read function
uint8_t Bus::read(uint16_t addr, bool bReadOnly){
    // defines the range of addresses that the RAM can access
        if (addr >= 0x0000 && addr <= 0xFFFF)
        return ram[addr];

    return 0x00;
}


