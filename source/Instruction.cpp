#include "Instruction.h"

InstructionSet::Instruction InstructionSet::parse(
    uint16_t opcode
) {
    uint8_t first_nibble = (opcode & 0xF000) >> 12;
    uint16_t nnn = opcode & 0x0FFF;
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = opcode & 0x000F;
    uint8_t nn = opcode & 0x00FF;

    switch(first_nibble) {
        case 0x0:
            switch(opcode) {
                case 0x00E0:
                    return CLS{};
                case 0x00EE:
                    return RET{};
                default:
                    return SYS{nnn};
            }
            break;
        case 0x1:
            return JMP{nnn};
        case 0x2:
            return CAL{nnn};
        case 0x3:
            return SEQ{x, nn};
        case 0x4:
            return SNE{x, nn};
        case 0x5:
            return SEV{x, y};
        case 0x6:
            return LOD{x, nn};
        case 0x7:
            return ADD{x, nn};
        case 0x8:
            switch(n) {
                case 0x0:
                    return LDV{x, y};
                case 0x1:
                    return OR{x, y};
                case 0x2:
                    return AND{x, y};
                case 0x3:
                    return XOR{x, y};
                case 0x4:
                    return ADDV{x, y};
                case 0x5:
                    return SUBV{x, y};
                case 0x6:
                    return SHR{x};
                case 0x7:
                    return SUBN{x, y};
                case 0xE:
                    return SHL{x};
            }
            break;
        case 0x9:
            return SNEV{x, y};
        case 0xA:
            return LDI{nnn};
        case 0xB:
            return JMPV0{nnn};
        case 0xC:
            return RND{x, nn};
        case 0xD:
            return DRW{x, y, n};
        case 0xE:
            switch(nn) {
                case 0x9E:
                    return SKP{x};
                case 0xA1:
                    return SKNP{x};
            }
            break;
        case 0xF:
            switch(nn) {
                case 0x07:
                    return LDDT{x};
                case 0x0A:
                    return LDKEY{x};
                case 0x15:
                    return SETDT{x};
                case 0x18:
                    return SETST{x};
                case 0x1E:
                    return ADDI{x};
                case 0x29:
                    return LDFONT{x};
                case 0x33:
                    return LDBCD{x};
                case 0x55:
                    return STORMEM{x};
                case 0x65:
                    return LOADMEM{x};
            }
            break;
    }
    
    return UNKNOWN{opcode};
}
