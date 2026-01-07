#pragma once

#include <cstdint>
#include <variant>

namespace InstructionSet {
    // 00E0 - Clear screen
    struct CLS {};

    // 00EE - Return from subroutine
    struct RET {};

    // 0NNN - SYS address (ignored)
    struct SYS {
        uint16_t code;
    };

    // 1NNN - Jump to address NNN
    struct JMP {
        uint16_t address;
    };

    // 2NNN - Call subroutine at NNN
    struct CAL {
        uint16_t address;
    };

    // 3XNN - Skip next instruction if VX == NN
    struct SEQ {
        uint8_t vx;
        uint8_t value;
    };

    // 4XNN - Skip next instruction if VX != NN
    struct SNE {
        uint8_t vx;
        uint8_t value;
    };

    // 5XY0 - Skip next instruction if VX == VY
    struct SEV {
        uint8_t vx;
        uint8_t vy;
    };

    // 6XNN - Load NN into VX
    struct LOD {
        uint8_t vx;
        uint8_t value;
    };

    // 7XNN - Add NN to VX
    struct ADD {
        uint8_t vx;
        uint8_t value;
    };

    // 8XY0 - Load VY into VX
    struct LDV {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY1 - Set VX to VX OR VY
    struct OR {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY2 - Set VX to VX AND VY
    struct AND {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY3 - Set VX to VX XOR VY
    struct XOR {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY4 - Add VY to VX, set VF to 1 if there's a carry
    struct ADDV {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY5 - Subtract VY from VX, set VF to 0 if there's a borrow
    struct SUBV {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XY6 - Shift VX right by 1
    struct SHR {
        uint8_t vx;
    };

    // 8XY7 - Set VX to VY minus VX, set VF to 0 if there's a borrow
    struct SUBN {
        uint8_t vx;
        uint8_t vy;
    };

    // 8XYE - Shift VX left by 1
    struct SHL {
        uint8_t vx;
    };

    // 9XY0 - Skip next instruction if VX != VY
    struct SNEV {
        uint8_t vx;
        uint8_t vy;
    };

    // ANNN - Load address NNN into I
    struct LDI {
        uint16_t address;
    };

    // BNNN - Jump to address NNN + V0
    struct JMPV0 {
        uint16_t address;
    };

    // CXNN - Set VX to random byte AND NN
    struct RND {
        uint8_t vx;
        uint8_t mask;
    };

    // DXYN - Display sprite
    struct DRW {
        uint8_t vx;
        uint8_t vy;
        uint8_t height;
    };

    // EX9E - Skip next instruction if key in VX is pressed
    struct SKP {
        uint8_t vx;
    };

    // EXA1 - Skip next instruction if key in VX is not pressed
    struct SKNP {
        uint8_t vx;
    };

    // FX07 - Load delay timer into VX
    struct LDDT {
        uint8_t vx;
    };

    // FX0A - Wait for a key press, store in VX
    struct LDKEY {
        uint8_t vx;
    };

    // FX15 - Set delay timer to VX
    struct SETDT {
        uint8_t vx;
    };

    // FX18 - Set sound timer to VX
    struct SETST {
        uint8_t vx;
    };

    // FX1E - Add VX to I
    struct ADDI {
        uint8_t vx;
    };

    // FX29 - Set I to location of sprite for digit in VX
    struct LDFONT {
        uint8_t vx;
    };

    // FX33 - Store BCD representation of VX in memory at I, I+1, I+2
    struct LDBCD {
        uint8_t vx; 
    };

    // FX55 - Store V0 to VX in memory starting at I
    struct STORMEM {
        uint8_t vx;
    };

    // FX65 - Load V0 to VX from memory starting at I
    struct LOADMEM {
        uint8_t vx;
    };

    struct UNKNOWN {
        uint16_t opcode;
    };

    using Instruction = std::variant<
        CLS, RET, SYS, JMP, CAL, SEQ, SNE, SEV,
        LOD, ADD, LDV, OR, AND, XOR, ADDV, SUBV,
        SHR, SUBN, SHL, SNEV, LDI, JMPV0, RND, DRW,
        SKP, SKNP, LDDT, LDKEY, SETDT, SETST, ADDI,
        LDFONT, LDBCD, STORMEM, LOADMEM, UNKNOWN>;
    Instruction parse(uint16_t opcode);
}
