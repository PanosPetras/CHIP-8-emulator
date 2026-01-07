#pragma once

#include <cstdint>
#include <array>
#include <random>
#include "Stack.h"
#include "FrameBuffer.h"
#include "Memory.h"
#include "Instruction.h"
#include "Input.h"

using Instruction = InstructionSet::Instruction;

class Processor {
public:
    static constexpr uint16_t CYCLES_PER_SECOND = 700;
    static constexpr uint16_t TIMER_TICKS_PER_SECOND = 60;

    static constexpr uint16_t START_ADDRESS = 0x200;
    static constexpr uint8_t REGISTERS_COUNT = 16;
    static constexpr uint8_t CALL_STACK_SIZE = 16;

    Processor(
        Memory& memory,
        Input& input,
        FrameBuffer& frame_buffer
    );

    Instruction fetch();
    void execute(const Instruction& instruction);

    void timer_tick();
    bool should_beep() const;

private:
    std::uniform_int_distribution<int> uniform_int_distribution{0, 255};
    std::mt19937 random_number_generator{std::random_device{}()};

    uint16_t program_counter;
    uint16_t index_register;

    uint8_t delay_timer;
    uint8_t sound_timer;

    Stack<uint16_t, CALL_STACK_SIZE> call_stack;
    std::array<uint8_t, REGISTERS_COUNT> general_purpose_registers;

    FrameBuffer& frame_buffer;
    Memory& memory;
    Input& input;
};
