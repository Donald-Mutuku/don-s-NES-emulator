#pragma once

class Bus;

class olc6502
{
public:
    olc6502();
    ~olc6502();

    void ConnectBus(Bus *n) { bus = n; }

public:
    enum FLAGS6502 {
        // these are flags that will act kinda like masks
        // to check if these flags are active, we'll check the one at the specified position
        // which is why we shift it to the left
        C = (1 << 0), // carry bit
        Z = (1 << 1), // zero
        I = (1 << 2), // disable interrupts
        D = (1 << 3), // decimal mode (unused)
        B = (1 << 4), // break
        U = (1 << 5), // unused bit
        V = (1 << 6), // overflow
        N = (1 << 7), // negative
    };

    // registers
    uint8_t a = 0x00; // accumulator register
    uint8_t x = 0x00; // x register
    uint8_t y = 0x00; // y register
    uint8_t stkp = 0x00; // stack pointer (this one points to an address on the bus)
    uint16_t pc = 0x0000; // program counter
    uint8_t status = 0x00; // status register
    

private:
    Bus *bus = nullptr;
    // read and write functions
    uint8_t read(uint16_t a);
    void write(uint16_t a, uint8_t d);

    // accessing the status register
    // sets the bits in the status register depending on the currently active flag
    uint8_t GetFlag(FLAGS6502 f);
    void SetFlag(FLAGS6502 f, bool v);

};

