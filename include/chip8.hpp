#pragma once

#include "logger.hpp"
#include <filesystem>
#include <fstream>

/* Chip8 Specifications
 *
 * Memory: 4kB RAM
 * Display size: 64 x 32 pixels
 * One 16-bit register called "I" -> Used to point at locations in memory
 * 16 8-bit (one byte) general purpose variable registers, V0 to VF
 * - VF typically used as carry flag
 *
 * Copied from https://tobiasvl.github.io/blog/write-a-chip-8-emulator/
*/

namespace chip8 {

    struct DecodedInstruction {
        std::uint16_t raw_instruction; // 16 bit
        std::uint8_t first_nibble; // 4 bit
        std::uint8_t VX; // 4 bit
        std::uint8_t VY; // 4 bit
        std::uint8_t N; // 4 bit
        std::uint8_t NN; // 8 bit
        std::uint16_t NNN; // 12 bit
    };

    constexpr DecodedInstruction parse(const std::uint16_t word) {
        return DecodedInstruction{
            .raw_instruction = static_cast<std::uint16_t>(word),
            .first_nibble = static_cast<std::uint8_t>((word & 0xF000) >> 12),
            .VX = static_cast<std::uint8_t>((word & 0x0F00) >> 8),
            .VY = static_cast<std::uint8_t>((word & 0x00F0) >> 4),
            .N = static_cast<std::uint8_t>((word & 0x000F)),
            .NN = static_cast<std::uint8_t>((word & 0x00FF)),
            .NNN = static_cast<std::uint16_t>((word & 0x0FFF))
        };
    }

    // All CPU state for chip8
    // 29th Nov, created structs to help simplify unit testing with snapshots of cpu states
    struct CpuState {
        std::uint16_t pc = 0x200;
        std::uint16_t opcode;
        std::uint16_t I;
        std::array<std::uint8_t, 16> reg;
        std::array<std::uint16_t, 24> stack;

        bool operator==(const CpuState&) const = default;

    };

    struct MachineState {
        CpuState cpu;
        std::array<std::uint8_t, 4096> memory {};
        std::array<bool, 64 * 32> screen {};
        std::uint8_t sound_timer = 0;
    };

    class Chip8 {

    public:
        Chip8();
        ~Chip8() = default;

        // ROM helper function
        bool initialize(const std::filesystem::path& p);
        bool has_rom_loaded();
        void disassemble();
        void reset();

        // Instruction specific implementation
        void fetch(const std::uint16_t pc);
        void decode(const std::uint16_t ins);
        void execute(const DecodedInstruction &dec_ins);

        // Helper
        template<typename T>
        void print_bytes(const T& bytes);
        // Get a snapshot of the current CPU state (useful for deugging and unit testing)
        CpuState get_cpu_state() const;
        MachineState get_machine_state() const;
        void load_machine_state(const MachineState& machine_state);
        void load_cpu_state(const CpuState& cpu_state);

        // Getters
        std::uint16_t get_pc() const;
        std::uint16_t get_current_opcode() const;
        DecodedInstruction get_decoded_opcode() const;

    private:
        std::filesystem::path _rom_file_path;
        bool _rom_loaded = false;
        std::uint8_t _stack_count = 0;
        std::size_t _rom_start_address = 0x200;
        DecodedInstruction _decoded_opcode;

        MachineState _state {};

        bool load_rom();
        void increment_pc(std::uint8_t count);
    };
}
