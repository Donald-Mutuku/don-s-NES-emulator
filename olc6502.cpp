#include <iostream>
#include <iomanip>
#include <cstdint>
#include "olc6502.h"
#include "Bus.h"


olc6502::olc6502(){
    // the perodic table of opcodes :P
    using a = olc6502;
    lookup = {
        { "BRK", &a::BRK, &a::IMM, 7 },{ "ORA", &a::ORA, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "ORA", &a::ORA, &a::ZP0, 3 },{ "ASL", &a::ASL, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PHP", &a::PHP, &a::IMP, 3 },{ "ORA", &a::ORA, &a::IMM, 2 },{ "ASL", &a::ASL, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ABS, 4 },{ "ASL", &a::ASL, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BPL", &a::BPL, &a::REL, 2 },{ "ORA", &a::ORA, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ZPX, 4 },{ "ASL", &a::ASL, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLC", &a::CLC, &a::IMP, 2 },{ "ORA", &a::ORA, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ABX, 4 },{ "ASL", &a::ASL, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "JSR", &a::JSR, &a::ABS, 6 },{ "AND", &a::AND, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "BIT", &a::BIT, &a::ZP0, 3 },{ "AND", &a::AND, &a::ZP0, 3 },{ "ROL", &a::ROL, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PLP", &a::PLP, &a::IMP, 4 },{ "AND", &a::AND, &a::IMM, 2 },{ "ROL", &a::ROL, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "BIT", &a::BIT, &a::ABS, 4 },{ "AND", &a::AND, &a::ABS, 4 },{ "ROL", &a::ROL, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BMI", &a::BMI, &a::REL, 2 },{ "AND", &a::AND, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "AND", &a::AND, &a::ZPX, 4 },{ "ROL", &a::ROL, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SEC", &a::SEC, &a::IMP, 2 },{ "AND", &a::AND, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "AND", &a::AND, &a::ABX, 4 },{ "ROL", &a::ROL, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "RTI", &a::RTI, &a::IMP, 6 },{ "EOR", &a::EOR, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "EOR", &a::EOR, &a::ZP0, 3 },{ "LSR", &a::LSR, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PHA", &a::PHA, &a::IMP, 3 },{ "EOR", &a::EOR, &a::IMM, 2 },{ "LSR", &a::LSR, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "JMP", &a::JMP, &a::ABS, 3 },{ "EOR", &a::EOR, &a::ABS, 4 },{ "LSR", &a::LSR, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BVC", &a::BVC, &a::REL, 2 },{ "EOR", &a::EOR, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "EOR", &a::EOR, &a::ZPX, 4 },{ "LSR", &a::LSR, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLI", &a::CLI, &a::IMP, 2 },{ "EOR", &a::EOR, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "EOR", &a::EOR, &a::ABX, 4 },{ "LSR", &a::LSR, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "RTS", &a::RTS, &a::IMP, 6 },{ "ADC", &a::ADC, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "ADC", &a::ADC, &a::ZP0, 3 },{ "ROR", &a::ROR, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PLA", &a::PLA, &a::IMP, 4 },{ "ADC", &a::ADC, &a::IMM, 2 },{ "ROR", &a::ROR, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "JMP", &a::JMP, &a::IND, 5 },{ "ADC", &a::ADC, &a::ABS, 4 },{ "ROR", &a::ROR, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BVS", &a::BVS, &a::REL, 2 },{ "ADC", &a::ADC, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "ADC", &a::ADC, &a::ZPX, 4 },{ "ROR", &a::ROR, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SEI", &a::SEI, &a::IMP, 2 },{ "ADC", &a::ADC, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "ADC", &a::ADC, &a::ABX, 4 },{ "ROR", &a::ROR, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "???", &a::NOP, &a::IMP, 2 },{ "STA", &a::STA, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "STY", &a::STY, &a::ZP0, 3 },{ "STA", &a::STA, &a::ZP0, 3 },{ "STX", &a::STX, &a::ZP0, 3 },{ "???", &a::XXX, &a::IMP, 3 },{ "DEY", &a::DEY, &a::IMP, 2 },{ "???", &a::NOP, &a::IMP, 2 },{ "TXA", &a::TXA, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "STY", &a::STY, &a::ABS, 4 },{ "STA", &a::STA, &a::ABS, 4 },{ "STX", &a::STX, &a::ABS, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "BCC", &a::BCC, &a::REL, 2 },{ "STA", &a::STA, &a::IZY, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "STY", &a::STY, &a::ZPX, 4 },{ "STA", &a::STA, &a::ZPX, 4 },{ "STX", &a::STX, &a::ZPY, 4 },{ "???", &a::XXX, &a::IMP, 4 },{ "TYA", &a::TYA, &a::IMP, 2 },{ "STA", &a::STA, &a::ABY, 5 },{ "TXS", &a::TXS, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 5 },{ "???", &a::NOP, &a::IMP, 5 },{ "STA", &a::STA, &a::ABX, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "???", &a::XXX, &a::IMP, 5 },
		{ "LDY", &a::LDY, &a::IMM, 2 },{ "LDA", &a::LDA, &a::IZX, 6 },{ "LDX", &a::LDX, &a::IMM, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "LDY", &a::LDY, &a::ZP0, 3 },{ "LDA", &a::LDA, &a::ZP0, 3 },{ "LDX", &a::LDX, &a::ZP0, 3 },{ "???", &a::XXX, &a::IMP, 3 },{ "TAY", &a::TAY, &a::IMP, 2 },{ "LDA", &a::LDA, &a::IMM, 2 },{ "TAX", &a::TAX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "LDY", &a::LDY, &a::ABS, 4 },{ "LDA", &a::LDA, &a::ABS, 4 },{ "LDX", &a::LDX, &a::ABS, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "BCS", &a::BCS, &a::REL, 2 },{ "LDA", &a::LDA, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 5 },{ "LDY", &a::LDY, &a::ZPX, 4 },{ "LDA", &a::LDA, &a::ZPX, 4 },{ "LDX", &a::LDX, &a::ZPY, 4 },{ "???", &a::XXX, &a::IMP, 4 },{ "CLV", &a::CLV, &a::IMP, 2 },{ "LDA", &a::LDA, &a::ABY, 4 },{ "TSX", &a::TSX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 4 },{ "LDY", &a::LDY, &a::ABX, 4 },{ "LDA", &a::LDA, &a::ABX, 4 },{ "LDX", &a::LDX, &a::ABY, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "CPY", &a::CPY, &a::IMM, 2 },{ "CMP", &a::CMP, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "CPY", &a::CPY, &a::ZP0, 3 },{ "CMP", &a::CMP, &a::ZP0, 3 },{ "DEC", &a::DEC, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "INY", &a::INY, &a::IMP, 2 },{ "CMP", &a::CMP, &a::IMM, 2 },{ "DEX", &a::DEX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "CPY", &a::CPY, &a::ABS, 4 },{ "CMP", &a::CMP, &a::ABS, 4 },{ "DEC", &a::DEC, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BNE", &a::BNE, &a::REL, 2 },{ "CMP", &a::CMP, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "CMP", &a::CMP, &a::ZPX, 4 },{ "DEC", &a::DEC, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLD", &a::CLD, &a::IMP, 2 },{ "CMP", &a::CMP, &a::ABY, 4 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "CMP", &a::CMP, &a::ABX, 4 },{ "DEC", &a::DEC, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "CPX", &a::CPX, &a::IMM, 2 },{ "SBC", &a::SBC, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "CPX", &a::CPX, &a::ZP0, 3 },{ "SBC", &a::SBC, &a::ZP0, 3 },{ "INC", &a::INC, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "INX", &a::INX, &a::IMP, 2 },{ "SBC", &a::SBC, &a::IMM, 2 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::SBC, &a::IMP, 2 },{ "CPX", &a::CPX, &a::ABS, 4 },{ "SBC", &a::SBC, &a::ABS, 4 },{ "INC", &a::INC, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BEQ", &a::BEQ, &a::REL, 2 },{ "SBC", &a::SBC, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "SBC", &a::SBC, &a::ZPX, 4 },{ "INC", &a::INC, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SED", &a::SED, &a::IMP, 2 },{ "SBC", &a::SBC, &a::ABY, 4 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "SBC", &a::SBC, &a::ABX, 4 },{ "INC", &a::INC, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
    };
};

olc6502::~olc6502(){
}

uint8_t olc6502::read(uint16_t a){
    return bus->read(a, false);
}

void olc6502::write(uint16_t a, uint8_t d)
{
    bus->write(a, d);   
}

void olc6502::clock()
{
    if (cycles == 0) {
        // first, get the opcode from the program counter
        // this is basically reading what instruction we need to perform
        opcode = read(pc);
        // then increment the program counter so we get the next instruction and store it there
        pc++;
        // get the number of clock cycles we need to perform
        cycles = lookup[opcode].cycles;
        // in case the opcode needs an extra clock cycle, we add it to our current cycle count
        uint8_t additional_cycle1 = (this->*lookup[opcode].addrmode)();
        uint8_t additional_cycle2 = (this->*lookup[opcode].operate)();
        cycles += (additional_cycle1 & additional_cycle2);
    }
    cycles--;
}


// FLAG FUNCTIONS

// this obtains the value of a specified bit in the status register
uint8_t olc6502::GetFlag(FLAGS6502 f){
        return ((status & f) > 0) ? 1 : 0;
}

// this uses AND and OR to either remove or add a flag, respectively
void olc6502::SetFlag(FLAGS6502 f, bool v){
    if (v)
        status |= f;
    else
        status &= ~f;
}

// defining the address mode functions
// 1. The IMPLIED addressing mode - the instruction already tells the cpu what to operate on without an address
uint8_t olc6502::IMP(){
    fetched = a;
    return 0;
}
// 2. The IMMEDIATE addressing mode - the value is in the next byte after the opcode
uint8_t olc6502::IMM(){
    addr_abs = pc++;
    return 0;
}
// 3. ZERO PAGE - the value is somewhere between $0000 and $00FF aka the locations where the first two bits (the pages) are zero
// since the function should output 8-bit data, we're basically shortening the address to 8 bits instead of 16
// (00FF is 16 bits) so that programs that we can read the address quicker
uint8_t olc6502::ZP0(){
    addr_abs = read(pc);
    pc++;
    addr_abs &= 0X00FF;
    return 0;
}
// 4. ZERO PAGE + X - same as above, but it adds an offset from the X register
// this is useful for, say, moving through memory in intervals
uint8_t olc6502::ZPX(){
    addr_abs = (read(pc) + x);
    pc++;
    addr_abs &= 0X00FF;
    return 0;
}
// 5. ZERO PAGE + Y
uint8_t olc6502::ZPY(){
    addr_abs = (read(pc) + y);
    pc++;
    addr_abs &= 0X00FF;
    return 0;
} 
// 6. ABSOLUTE - you provide the exact address to read from
// the pc stores a 16-bit address in 2 bytes
// so this reads the first one, increments to move to the next byte, then reads the second one
// then combines the two and shifts them 8 bits to the left
uint8_t olc6502::ABS(){
    uint16_t lo = read(pc);
    pc++;
    uint16_t hi = read(pc);
    pc++;

    addr_abs = (hi << 8) | lo;

    return 0;
}
// 7. ABSOLUTE X
// same as ABS but with an offset from the x register
uint8_t olc6502::ABX(){
    uint16_t lo = read(pc);
    pc++;
    uint16_t hi = read(pc);
    pc++;

    addr_abs = (hi << 8) | lo;
    addr_abs += x;

    // in case the operation needs more clock cycles, we return 1
    if ((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    else
        return 0;
}

// 8. ABSOLUTE Y
uint8_t olc6502::ABY(){
    uint16_t lo = read(pc);
    pc++;
    uint16_t hi = read(pc);
    pc++;

    addr_abs = (hi << 8) | lo;
    addr_abs += y;

    // in case the operation needs more clock cycles, we return 1
    if ((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    else
        return 0;
}

// 9. INDIRECT
// this one tells the cpu to go to a pointer, then that pointer tell the cpu where to find the actual data
uint8_t olc6502::IND(){
    // this finds the pointers location
    uint16_t ptr_lo = read(pc);
    pc++;
    uint16_t ptr_hi = read(pc);
    pc++;
    // this stores the pointer location
    uint16_t ptr = (ptr_hi << 8) | ptr_lo;
    // there's a bug in the 6502 hardware that reads from the wrong address when you get to a page boundary
    // idt i wanna explain what that means
    // but this fixes that
    if (ptr_lo == 0X00FF)
    {
        addr_abs = (read(ptr & 0xFF00) << 8) | read(ptr + 0);
    }
    else
    {
    // this combines the two to get the actual data's address
    addr_abs = (read(ptr + 1) << 8) | read(ptr + 0);
    }
    return 0;
}

// 10. INDIRECT WITH X OFFSET
uint8_t olc6502::IZX(){
    uint16_t t = read(pc);
    pc++;

    uint16_t lo = read((uint16_t)(t + (uint16_t)x) & 0x00FF);
    uint16_t hi = read((uint16_t)(t + (uint16_t)x + 1) & 0x00FF);

    addr_abs = (hi << 8) | lo;

    return 0;

}

// 11. INDIRECT WITH Y OFFSET
uint8_t olc6502::IZY(){
    uint16_t t = read(pc);
    pc++;

    uint16_t lo = read(t & 0x00FF);
    uint16_t hi = read((t+1) & 0x00FF);

    addr_abs = (hi << 8) | lo;
    addr_abs += y;

    if ((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    else
        return 0;
    
}

// 12. RELATIVE
// lowk not gonna pretend i know what this does ;-;
uint8_t olc6502::REL()
{
    addr_rel = read(pc);
    pc++;

    if (addr_rel & 0x80)
        addr_rel |= 0xFF00;
    return 0;
}

//////////////////////////////////////////////////////
/////////////// CPU INSTRUCTIONS /////////////////////
/////////////////////////////////////////////////////

//////// DA BASIC INSTRUCTION CODE YEAH YES OKAY MMHMM YEAH ////////

// this resets the values in the registers and accumulator, as well as any other data stored in temporary memory
void olc6502::reset()
{
    a = 0;
    x = 0;
    y = 0;

    stkp = 0xFD;
    status = 0x00 | U;

    addr_abs = 0xFFFC;
    uint16_t lo = read(addr_abs + 0);
    uint16_t hi = read(addr_abs + 1);

    pc = (hi << 8) | lo;

    addr_abs = 0x0000;
    addr_rel = 0x0000;
    fetched = 0x00;

    cycles = 8;
}

// this is to ask the cpu for an interrupt
void olc6502::irq()
{
    if (GetFlag(I) == 0)
    {
        // first, write program counter and status register to the stack
        write(0x0100 + stkp, (pc >> 8) & 0X00FF);
        stkp--;
        write(0x0100 + stkp, pc & 0x00FF);
        stkp--;

        SetFlag(B, 0);
        SetFlag(U, 1);
        SetFlag(I, 1);
        write(0x0100 + stkp, status);
        stkp--;

        // next, we check this specific address to set the new value of the program counter
        addr_abs = 0xFFFE;
        uint16_t lo = read(addr_abs + 0);
        uint16_t hi = read(addr_abs + 1);
        pc = (hi << 8) | lo;

        cycles = 7;
    }
}

// this is a non-maskable interrupt. this one cannot be ignored or postponed.
void olc6502::nmi()
{
    // first, write program counter and status register to the stack
    write(0x0100 + stkp, (pc >> 8) & 0X00FF);
    stkp--;
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;

    SetFlag(B, 0);
    SetFlag(U, 1);
    SetFlag(I, 1);
    write(0x0100 + stkp, status);
    stkp--;

    // next, we check this specific address to set the new value of the program counter
    // notice that only the address is different here as opposed to above
    // this is because this address has preset instructions on what to do
    // in the event of specifically non-maskable interrupts
    // as is the case with the other hardcoded addresses above
    addr_abs = 0xFFFA;
    uint16_t lo = read(addr_abs + 0);
    uint16_t hi = read(addr_abs + 1);
    pc = (hi << 8) | lo;

    cycles = 7;
}

// this restores the cpu the its state before the interrupt occurred
uint8_t olc6502::RTI(){
    // first, restore the status by retrieving it from the stack
    stkp++;
    status = read(0x0100 + stkp);
    status &= ~B;
    status &= ~U;
    // then, restore the program counter by retrieving it from the stack asw
    stkp++;
    pc = (uint16_t)read(0x0100 + stkp);
    stkp++;
    pc |= (uint16_t)read(0x0100 + stkp) << 8;
    return 0;
}

// this reads the data at the given address
// if the addressing mode is Implied, fetch will use the address implied by the instruction
// like if the instruction is INX, it will go straight to the X register
uint8_t olc6502::fetch(){
    if (!(lookup[opcode].addrmode == &olc6502::IMP))
        fetched = read(addr_abs);
    return fetched;
}


//////// BITWISE INSTRUCTIONS ////////

// bitwise AND
uint8_t olc6502::AND(){
    fetch();
    a &= fetched;
    // set Zero flag if a is 0
    SetFlag(Z, a == 0x00);
    // set Negative flag if the 7th bit is 1
    SetFlag(N, a & 0x80);
    // this operation may require an additional clock cycle
    return 1;
}

// bitwise OR. performs OR comparison btn the value in the accumulator and the one in the specified memory address
uint8_t olc6502::ORA(){
    fetch();
    a |= fetched;
    // set Zero flag if a is 0
    SetFlag(Z, a == 0x00);
    // set Negative flag if the 7th bit is 1
    SetFlag(N, a & 0x80);
    // this operation may require an additional clock cycle
    return 1; 
}

// bitwise XOR. performs... ehh u get the drift now
// also why did the 6502 choose EOR and not XOR
// trying so hard to be different
// performative much?
// yk i wonder how much slower this program is because of all the stupid comments i keep leaving
uint8_t olc6502::EOR(){
    fetch();
    a ^= fetched;
    // set Zero flag if a is 0
    SetFlag(Z, a == 0x00);
    // set Negative flag if the 7th bit is 1
    SetFlag(N, a & 0x80);
    // this operation may require an additional clock cycle
    return 1;
}

// bitwise BIT
// this one just compares the accumulator value and memory value
// without changing the value in the accumulator
// used to set the Z, N and V flags

uint8_t olc6502::BIT(){
    fetch();
    SetFlag(Z, (a & fetched) == 0);
    SetFlag(N, fetched & (1 << 7));
    SetFlag(V, fetched & (1 << 6));
    return 0;
}

// you could also write most of these instructions without the temp variable
// i just chose to follow what my tutorial was doing because it might be useful
// when i expand this 6502 emulator into an NES emulator
// and need the temp variable to be readily accessible
// otherwise, another way to write this is



//////// COMPARISONS /////////

// the cmp instruction works by subtracting the two values
// and setting flags depending on the result
uint8_t olc6502::CMP(){
    fetch();
    temp = (uint16_t)a - (uint16_t)fetched;
    // sets a the negative flag if the 7th bit is 1
    SetFlag(N, temp & 0x0080);
    // sets a zero flag the result is 0
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    // sets a carry flag if a >= fetched
    // the logic behind this lies in how subtraction is done in binary, with twos compliment
    // basically, you'll have a carry bit after subtracting this way so you should set the Carry flag
    SetFlag(C, a >= fetched);
    return 1;
}

// CMP, but with the x register instead
uint8_t olc6502::CPX(){
    fetch();
    temp = (uint16_t)x - (uint16_t)fetched;
    // sets a the negative flag if the 7th bit is 1
    SetFlag(N, temp & 0x0080);
    // sets a zero flag the result is 0
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    // sets a carry flag if a >= fetched
    // the logic behind this lies in how subtraction is done in binary, with twos compliment
    // basically, you'll have a carry bit after subtracting this way so you should set the Carry flag
    SetFlag(C, x >= fetched);
    return 0;
}

// CMP with the y register
uint8_t olc6502::CPY(){
    fetch();
    temp = (uint16_t)y - (uint16_t)fetched;
    // sets a the negative flag if the 7th bit is 1
    SetFlag(N, temp & 0x0080);
    // sets a zero flag the result is 0
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    // sets a carry flag if a >= fetched
    // the logic behind this lies in how subtraction is done in binary, with twos compliment
    // basically, you'll have a carry bit after subtracting this way so you should set the Carry flag
    SetFlag(C, y >= fetched);
    return 0;
}

//////// LOADING AND STORAGE INSTRUCTIONS ////////

// load the data into the accumulator
uint8_t olc6502::LDA(){
    fetch();
    a = fetched;
    SetFlag(Z, a == 0x00);
    SetFlag(N, a & 0x80);
    return 1;
}

//  load data into the X register
uint8_t olc6502::LDX(){
    fetch();
    x = fetched;
    SetFlag(Z, x == 0x00);
    SetFlag(N, x & 0x80);
    return 1;
}

// load data into the Y register
uint8_t olc6502::LDY(){
    fetch();
    y = fetched;
    SetFlag(Z, y == 0x00);
    SetFlag(N, y & 0x80);
    return 1;
}

// store the data in the accumulator at the given address
uint8_t olc6502::STA(){
    // write whatever is in a to the given address
    write(addr_abs, a);
    return 0;
}

uint8_t olc6502::STX(){
    write(addr_abs, x);
    return 0;
}

uint8_t olc6502::STY(){
    write(addr_abs, y);
    return 0;
}



//////// INCREMENTING AND DECREMENTING ////////

// increment the value at the given address
uint8_t olc6502::INC(){
    fetch();
    temp = fetched + 1;
    // we're cutting off the extra bits because memory locations on the 6502 can only hold 8 bits at a time
    write(addr_abs, temp & 0x00FF);
    // checking if the value is negative
    SetFlag(N, temp & 0x0080);
    // checking if the value is zero
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    return 0;
}

// increment the value at the X register
uint8_t olc6502::INX(){
    x++;
    // checking if the value is negative
    SetFlag(N, x & 0x80);
    // checking if the value is zero
    SetFlag(Z, x == 0x00);
    return 0;
}

// increment the value at the Y register
uint8_t olc6502::INY(){
    y++;
    // checking if the value is negative
    SetFlag(N, y & 0x80);
    // checking if the value is zero
    SetFlag(Z, y == 0x00);
    return 0;
}

// decrement the value at the given address
uint8_t olc6502::DEC(){
    fetch();
    temp = fetched - 1;
    // we're cutting off the extra bits because memory locations on the 6502 can only hold 8 bits at a time
    write(addr_abs, temp & 0x00FF);
    // checking if the value is negative
    SetFlag(N, temp & 0x0080);
    // checking if the value is zero
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    return 0;
}

// decrement the value at the X register
uint8_t olc6502::DEX(){
    x--;
    // checking if the value is negative
    SetFlag(N, x & 0x80);
    // checking if the value is zero
    SetFlag(Z, x == 0x00);
    return 0;
}

// decrement the value at the Y register
uint8_t olc6502::DEY(){
    y--;
    // checking if the value is negative
    SetFlag(N, y & 0x80);
    // checking if the value is zero
    SetFlag(Z, y == 0x00);
    return 0;
}


/// BRANCHING INSTRUCTIONS
// first, we check if the flag is active
// if so, we need to branch, so we need an extra cycle for that
// if we are crossing a page boundary, we need yet another cycle for that, so a total of 2
// pc + addr_rel tells the cpu where to go if the flag is active
// all branch instructions work the exact same way.

// BRANCH IF CARRY BIT IS SET
uint8_t olc6502::BCS(){
    if (GetFlag(C) == 1)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        // if the high bits do not match (meaning we have crossed into another page)
        // we need an extra cycle to perform the crossover
        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF CARRY BIT IS CLEAR / NOT SET
uint8_t olc6502::BCC(){
    if (GetFlag(C) == 0)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF EQUAL
// to check if two value are equal, CMP subtracts the two values. if the answer is 0, then the values are equal
// hence it triggers the zero flag
uint8_t olc6502::BEQ(){
    if (GetFlag(Z) == 1)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF NOT EQUAL
uint8_t olc6502::BNE(){
    if (GetFlag(Z) == 0)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF NEGATIVE
uint8_t olc6502::BMI(){
    if (GetFlag(N) == 1)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF POSITIVE
uint8_t olc6502::BPL(){
    if (GetFlag(N) == 0)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF OVERFLOWED
uint8_t olc6502::BVS(){
    if (GetFlag(V) == 1)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

// BRANCH IF NOT OVERFLOWED
uint8_t olc6502::BVC(){
    if (GetFlag(V) == 0)
    {
        cycles++;
        addr_abs = pc + addr_rel;

        if ((addr_abs & 0xFF00) != (pc & 0xFF00))
            cycles++;

        pc = addr_abs;
    }
    return 0;
}

//////// FLAG INSTRUCTIONS ////////

// clear the carry bit
uint8_t olc6502::CLC(){
    SetFlag(C, false);
    return 0;
}

// clear the decimal marker
uint8_t olc6502::CLD(){
    SetFlag(D, false);
    return 0;
}

// clear the disable interrupts flag
uint8_t olc6502::CLI(){
    SetFlag(I, false);
    return 0;
}

// clear the overflow flag
uint8_t olc6502::CLV(){
    SetFlag(V, false);
    return 0;
}

// set the carry bit flag
uint8_t olc6502::SEC(){
    SetFlag(C, true);
    return 0;
}

// set the decimal flag
// this also goes unused in this project cuz the 6502 doesn't even support it
uint8_t olc6502::SED(){
    SetFlag(D, true);
    return 0;
}

// set the disable interrupts flag
uint8_t olc6502::SEI(){
    SetFlag(I, true);
    return 0;
}

//////// ARITHMETIC ////////

// addition
uint8_t olc6502::ADC(){
    fetch();
    // add the accumulator value to the fetched data and the carry bit
    temp = (uint16_t)a + (uint16_t)fetched + (uint16_t)GetFlag(C);
    // this sets the carry bit flag when temp overflows the 16-bit threshold
    SetFlag(C, temp > 255);
    // this sets the zero flag if the lower 8 bits are 0
    SetFlag(Z, (temp & 0x00FF) == 0);
    // this sets the negative flag if the MSB is positive (1)
    SetFlag(N, temp & 0x80);
    // this checks if there is overflow
    SetFlag(V, ((uint16_t)a ^ (uint16_t)temp) & ~((uint16_t)a ^ (uint16_t)fetched) & 0x0080);
    // we then store the result in the accumulator
    a = temp & 0x00FF;
    // may require one extra cycle
    return 1;
}

// subtraction
// follows the same ideas as addition, but we first need to 'flip' the number using twos compliment
// remember that subtraction is just addition with twos compliment
uint8_t olc6502::SBC(){
    fetch();
    // invert the bits
    uint16_t value = ((uint16_t)fetched) ^ 0x00FF;
    // add the accumulator value to the inverted data and the carry bit
    temp = (uint16_t)a + value + (uint16_t)GetFlag(C);
    SetFlag(C, temp & 0xFF00);
    SetFlag(Z, ((temp & 0x00FF) == 0));
    SetFlag(V, (temp ^ (uint16_t)a) & (temp ^ value) & 0x0080);
    SetFlag(N, temp & 0x0080);
    a = temp & 0x00FF;
    return 1;

}

//////// STACK INSTRUCTIONS ////////

// push accumulator to stack
// this does what it says it does: it adds the value of the accumulator to a stack
uint8_t olc6502::PHA()
{
    write(0x0100 + stkp, a);
    stkp--;
    return 0;
}

// this one pops the last item from the stack
uint8_t olc6502::PLA()
{
    stkp++;
    a = read(0x0100 + stkp);
    SetFlag(Z, a == 0x00);
    SetFlag(N, a & 0x80);
    return 0;
}

// this one pops the status from the stack and puts it back in the status register
uint8_t olc6502::PLP(){
    stkp++;
    status = read(0x0100 + stkp);
    SetFlag(U, 1);
    return 0;
}

// and this puts the status in the stack
uint8_t olc6502::PHP(){
    write(0x0100 + stkp, status | B | U);
    // removes break and unused flags
    SetFlag(B, 0);
    SetFlag(U, 0);
    stkp--;
    return 0;
}

//////// TRANSFER INSTRUCTIONS ////////

// transfer value in the accumulator to the x register
uint8_t olc6502::TAX(){
    x = a;
    // check if the value in x is zero and/or negative
    SetFlag(Z, x == 0x00);
    SetFlag(N, x & 0x80);
    return 0;
}

// transfer the value in the accumulator to the y register
uint8_t olc6502::TAY(){
    y = a;
    SetFlag(Z, y == 0x00);
    SetFlag(N, y & 0x80);
    return 0;
}

// transfer stack pointer to x register
uint8_t olc6502::TSX(){
    x = stkp;
    SetFlag(Z, x == 0x00);
    SetFlag(N, x & 0x80);
    return 0;
}

// transfer x register value to accumulator
uint8_t olc6502::TXA(){
    a = x;
    SetFlag(Z, a == 0x00);
    SetFlag(N, a & 0x80);
    return 0;
}

// transfer x register value to stack register
uint8_t olc6502::TXS(){
    stkp = x;
    return 0;
}

// transfer y register value to accumulator
uint8_t olc6502::TYA(){
    a = y;
    SetFlag(Z, a == 0x00);
    SetFlag(N, a & 0x80);
    return 0;
}


//////// CAPTURE INVALID OPCODES ////////
uint8_t olc6502::XXX(){
    return 0;
}

//////// DO NOTHING ////////
// yes. this does nothing for a given number of clock cycles
uint8_t olc6502::NOP(){
    return 0;
}


//////// SHIFT AND ROTATE ////////

// SLIDE TO THE LEFT!
uint8_t olc6502::ASL(){
    fetch();
    temp = fetched << 1;
    SetFlag(C, (temp & 0xFF00) > 0);
    SetFlag(Z, (temp & 0x00FF) == 0x00);
    SetFlag(N, temp & 0x80);
    // if the addressing mode is implied, it stores the shifted result in the accumulator
    if (lookup[opcode].addrmode == &olc6502::IMP)
        a = temp & 0x00FF;
    // if the addressing mode is absolute, it stores the shifted result in the specified memory location
    else
        write(addr_abs, temp & 0x00FF);
    return 0;
}

// SLIDE TO THE RIGHT!
uint8_t olc6502::LSR(){
    fetch();
    // checks if a carry bit is present
    SetFlag(C, fetched & 0x0001);
    temp = fetched >> 1;
    SetFlag(Z, (temp & 0x00FF) == 0x00);
    SetFlag(N, temp & 0x80);
    // if the addressing mode is implied, it stores the shifted result in the accumulator
    if (lookup[opcode].addrmode == &olc6502::IMP)
        a = temp & 0x00FF;
    // if the addressing mode is absolute, it stores the shifted result in the specified memory location
    else
        write(addr_abs, temp & 0x00FF);
    return 0;
}

// CRISS-CROSS!
// rotate left. this shifts EVERY bit in the byte to the left
// while also placing the value in the carry bit in the 0 bit
uint8_t olc6502::ROL(){
    fetch();
    temp = (uint16_t)(fetched << 1) | GetFlag(C);
    SetFlag(C, temp & 0xFF00);
    SetFlag(Z, (temp & 0x00FF) == 0x0000);
    SetFlag(N, temp & 0x0080);
    // if the addressing mode is implied, it stores the shifted result in the accumulator
    if (lookup[opcode].addrmode == &olc6502::IMP)
        a = temp & 0x00FF;
    // if the addressing mode is absolute, it stores the shifted result in the specified memory location
    else
        write(addr_abs, temp & 0x00FF);
    return 0;  
}

// CRISS CROSS!
// rotate right. does opposite of rotate left.
uint8_t olc6502::ROR(){
    fetch();
    temp = (uint16_t)(GetFlag(C) << 7) | (fetched >> 1);
    SetFlag(C, fetched & 0x01);
    SetFlag(Z, (temp & 0x00FF) == 0x00);
    SetFlag(N, temp & 0x0080);
    // if the addressing mode is implied, it stores the shifted result in the accumulator
    if (lookup[opcode].addrmode == &olc6502::IMP)
        a = temp & 0x00FF;
    // if the addressing mode is absolute, it stores the shifted result in the specified memory location
    else
        write(addr_abs, temp & 0x00FF);
    return 0;  
}

// chacha real smooth (*ᵕᴗᵕ)⁾⁾ (*ᵕᴗᵕ)⁾⁾ (*ᵕᴗᵕ)⁾⁾ (*ᵕᴗᵕ)⁾⁾ (*ᵕᴗᵕ)⁾⁾

//////// FLOW INSTRUCTIONS AND INTERRUPTS ////////

// tells the program counter to go to a specified location
uint8_t olc6502::JMP(){
    pc = addr_abs;
    return 0;
}

// jump to subroutine
// basically tells the program to temporarily leave the main program and perform the instruction at the given address
uint8_t olc6502::JSR(){
    pc--;

    // stores the last 8 bits
    write(0x0100 + stkp, (pc >> 8) & 0x00FF);
    stkp--;
    // stores the first 8 bits
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;

    pc = addr_abs;

    return 0;
}

// return to subroutine
// goes back to the initial memory location after jumping to a subroutine
uint8_t olc6502::RTS(){
    // read the pc from the stack

    stkp++;
    // reads the last 8 bits
    pc = (uint16_t)read(0x0100 + stkp); 
    stkp++;
    // reads the first 8 bits and combines them with the first 8 bits
    pc |= (uint16_t)read(0x0100 + stkp) << 8;

    pc++;
    return 0;
}

// break
// creates an interrupt and saves the current pc to the stack pointer so that it may address the interrupt
uint8_t olc6502::BRK(){

    // prevents other interrupts (except non-maskable) from bothering the interrupt handler
    SetFlag(I, 1);
    // these next two store the current pc in two bytes in the stack
    write(0x0100 + stkp, (pc >> 8) & 0x00FF);
    stkp--;
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;

    // sets the break flag
    SetFlag(B, 1);
    // pushes that flag to the stack
    write(0x0100 + stkp, status);
    stkp--;
    // removes the flag
    SetFlag(B, 0);

    // goes to the interrupt vector
    pc = (uint16_t)read(0xFFFE) | ((uint16_t)read(0xFFFF) << 8);

    return 0;
}


//////// CUSTOM INSTRUCTIONS ////////
// these are instructions i made myself for this specific emulator

// instead of having to manually set the number of cycles an instruction will use
// this one simply checks the variable cycles in the clock function
// and performs a clock cycle until cycles = 0;
void olc6502::step() {
    do {
        clock();    
    }
    while (cycles != 0);
}

// this one checks and displays the current status of the cpu
void olc6502::current_state(){
    // status flag

    // this array stores all the status flags
    FLAGS6502 flags[] = {C, Z, I, D, B, U, V, N};

    for (auto i : flags) {
        uint8_t state = GetFlag(i);
        std::cout << "Flag: " <<std::hex << i << "returns: " << (int)state << std::endl; 
    };

    // accumulator value
    std::cout << std::hex << "Accumulator value: " << (int)a << std::endl;

    // x register
    std::cout << std::hex << "X register: " << (int)x << std::endl;

    // y register
    std::cout << std::hex << "Y register: " << (int)y << std::endl;

    // program counter
    std::cout << "Program counter: " << pc << std::endl;

    // stack pointer
    std:: cout << std::hex << "Stack pointer: " << (int)stkp << std::endl;

}