#include "Processor.h"

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };

Processor::Processor(
    Memory& memory,
    Input& input,
    FrameBuffer& frame_buffer
): program_counter(START_ADDRESS),
    index_register(0),
    delay_timer(0),
    sound_timer(0),
    call_stack(),
    general_purpose_registers{},
    frame_buffer(frame_buffer),
    memory(memory),
    input(input) {}

Instruction Processor::fetch() {
    uint8_t high_byte = memory.read(program_counter);
    uint8_t low_byte = memory.read(program_counter + 1);

    uint16_t opcode = (high_byte << 8) | low_byte;
    program_counter += 2;

    return InstructionSet::parse(opcode);
}

void Processor::execute(const Instruction& instruction) {
    std::visit(overloaded{
        [this](const InstructionSet::CLS&) {
            frame_buffer.clear();
        },
        [this](const InstructionSet::RET&) {
            program_counter = call_stack.pop();
        },
        [this](const InstructionSet::SYS&) {
            // Ignored instruction
        },
        [this](const InstructionSet::JMP& instr) {
            program_counter = instr.address;
        },
        [this](const InstructionSet::CAL& instr) {
            call_stack.push(program_counter);
            program_counter = instr.address;
        },
        [this](const InstructionSet::SEQ& instr) {
            if(general_purpose_registers[instr.vx] == instr.value) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::SNE& instr) {
            if(general_purpose_registers[instr.vx] != instr.value) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::SEV& instr) {
            if(general_purpose_registers[instr.vx] == general_purpose_registers[instr.vy]) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::LOD& instr) {
            general_purpose_registers[instr.vx] = instr.value;
        },
        [this](const InstructionSet::ADD& instr) {
            general_purpose_registers[instr.vx] += instr.value;
        },
        [this](const InstructionSet::LDV& instr) {
            general_purpose_registers[instr.vx] = general_purpose_registers[instr.vy];
        },
        [this](const InstructionSet::OR& instr) {
            general_purpose_registers[instr.vx] |= general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = 0;
        },
        [this](const InstructionSet::AND& instr) {
            general_purpose_registers[instr.vx] &= general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = 0;
        },
        [this](const InstructionSet::XOR& instr) {
            general_purpose_registers[instr.vx] ^= general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = 0;
        },
        [this](const InstructionSet::ADDV& instr) {
            uint16_t sum = general_purpose_registers[instr.vx] + general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = (sum > 0xFF) ? 1 : 0;
            general_purpose_registers[instr.vx] = sum & 0xFF;
        },
        [this](const InstructionSet::SUBV& instr) {
            uint8_t vx = general_purpose_registers[instr.vx];
            uint8_t vy = general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = (vx >= vy) ? 1 : 0;
            general_purpose_registers[instr.vx] = vx - vy;
        },
        [this](const InstructionSet::SHR& instr) {
            general_purpose_registers[0xF] = general_purpose_registers[instr.vx] & 0x1;
            general_purpose_registers[instr.vx] >>= 1;
        },
        [this](const InstructionSet::SUBN& instr) {
            uint8_t vx = general_purpose_registers[instr.vx];
            uint8_t vy = general_purpose_registers[instr.vy];
            general_purpose_registers[0xF] = (vy >= vx) ? 1 : 0;
            general_purpose_registers[instr.vx] = vy - vx;
        },
        [this](const InstructionSet::SHL& instr) {
            general_purpose_registers[0xF] = (general_purpose_registers[instr.vx] & 0x80) >> 7;
            general_purpose_registers[instr.vx] <<= 1;
        },
        [this](const InstructionSet::SNEV& instr) {
            if(general_purpose_registers[instr.vx] != general_purpose_registers[instr.vy]) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::LDI& instr) {
            index_register = instr.address;
        },
        [this](const InstructionSet::JMPV0& instr) {
            program_counter = instr.address + general_purpose_registers[0];
        },
        [this](const InstructionSet::RND& instr) {
            uint8_t random_byte = static_cast<uint8_t>(uniform_int_distribution(random_number_generator));
            general_purpose_registers[instr.vx] = random_byte & instr.mask;
        },
        [this](const InstructionSet::DRW& instr) {
            uint8_t x = general_purpose_registers[instr.vx] % FrameBuffer::WIDTH;
            uint8_t y = general_purpose_registers[instr.vy] % FrameBuffer::HEIGHT;
            uint8_t height = instr.height;
            general_purpose_registers[0xF] = 0;

            for(uint8_t row = 0; row < height; ++row) {
                uint8_t sprite_byte = memory.read(index_register + row);
                for(uint8_t col = 0; col < 8; ++col) {
                    if((sprite_byte & (0x80 >> col)) != 0) {
                        if(frame_buffer.xor_pixel(x + col, y + row, true)) {
                            general_purpose_registers[0xF] = 1;
                        }
                    }
                }
            }
        },
        [this](const InstructionSet::SKP& instr) {
            if(input.is_key_pressed(general_purpose_registers[instr.vx])) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::SKNP& instr) {
            if(!input.is_key_pressed(general_purpose_registers[instr.vx])) {
                program_counter += 2;
            }
        },
        [this](const InstructionSet::LDDT& instr) {
            general_purpose_registers[instr.vx] = delay_timer;
        },
        [this](const InstructionSet::LDKEY& instr) {
            auto key = input.is_any_key_pressed();
            if(key.has_value()) {
                general_purpose_registers[instr.vx] = static_cast<uint8_t>(key.value());
            } else {
                program_counter -= 2;
            }
        },
        [this](const InstructionSet::SETDT& instr) {
            delay_timer = general_purpose_registers[instr.vx];
        },
        [this](const InstructionSet::SETST& instr) {
            sound_timer = general_purpose_registers[instr.vx];
        },
        [this](const InstructionSet::ADDI& instr) {
            auto previous_index = index_register;
            index_register += general_purpose_registers[instr.vx];

            general_purpose_registers[0xF] = previous_index > index_register ? 1 : 0;
        },
        [this](const InstructionSet::LDFONT& instr) {
            index_register = 0x50 + (general_purpose_registers[instr.vx] * 5);
        },
        [this](const InstructionSet::LDBCD& instr) {
            uint8_t value = general_purpose_registers[instr.vx];
            memory.write(index_register, value / 100);
            memory.write(index_register + 1, (value / 10) % 10);
            memory.write(index_register + 2, value % 10);
        },
        [this](const InstructionSet::STORMEM& instr) {
            for(uint8_t i = 0; i <= instr.vx; ++i) {
                memory.write(index_register + i, general_purpose_registers[i]);
            }
        },
        [this](const InstructionSet::LOADMEM& instr) {
            for(uint8_t i = 0; i <= instr.vx; ++i) {
                general_purpose_registers[i] = memory.read(index_register + i);
            }
        },
        [this](const InstructionSet::UNKNOWN& instr) {
            throw std::runtime_error("Unknown instruction: " + std::to_string(instr.opcode));
        }
    }, instruction);
}

void Processor::timer_tick() {
    if(delay_timer > 0) {
        --delay_timer;
    }

    if(sound_timer > 0) {
        --sound_timer;
    }
}

bool Processor::should_beep() const {
    return sound_timer > 0;
}
