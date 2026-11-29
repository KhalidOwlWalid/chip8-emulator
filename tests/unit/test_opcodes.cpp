// Parameterized opcode tests: how each instruction changes the CPU state.
//
// Every row is:   { name, starting CpuState, opcode, what changes }
// The test:       load start -> execute(parse(opcode)) -> compare with expected
// Expected state: a copy of the start state with ONLY the row's changes applied,
//                 so any field that changes but shouldn't is caught too.
//
// Expected values come from the CHIP-8 spec, not from the implementation:
//   - Tobias V. I. Langhoff, "Guide to making a CHIP-8 emulator"
//     https://tobiasvl.github.io/blog/write-a-chip-8-emulator/
//   - Wikipedia, "CHIP-8", section "Opcode table"
//     https://en.wikipedia.org/wiki/CHIP-8
//
// Conventions:
//   - PC: execute() runs AFTER fetch() has already added 2, so a row's starting
//     `pc` is the address of the NEXT instruction. A skip adds 2 more.
//   - Quirks: where interpreters disagree (8XY6/8XYE shift source, VF reset on
//     8XY1/2/3), the rows use inputs that give the same result under every
//     interpretation, so these tests don't pick a quirk for you.
//   - Only opcodes that execute() currently handles have rows. Add rows for
//     00EE, BNNN, CXNN, DXYN when those are implemented.
//   - Stack: the stack pointer is not part of CpuState yet, so 2NNN rows can
//     only check stack[0] on a fresh machine. Nested calls need SP in CpuState.

#include <cstdint>
#include <functional>
#include <ostream>
#include <string>

#include <gtest/gtest.h>

#include "chip8.hpp"

namespace {

using chip8::CpuState;

// One test case. `change` edits a copy of `start` into the expected state.
struct OpcodeCase {
    const char* name;                           // test name suffix: letters/digits/_ only
    CpuState start;                             // state loaded before execute()
    std::uint16_t opcode;                       // instruction to execute
    std::function<void(CpuState&)> change;      // only what this opcode should change
};

// Prints a row (not the CPU state) so --gtest_list_tests shows something
// readable instead of a raw byte dump of the struct.
void PrintTo(const OpcodeCase& c, std::ostream* os) {
    *os << c.name << " (opcode 0x" << std::hex << std::uppercase << c.opcode << ")";
}

// Reset-like starting point: pc = 0x200 (default member initializer),
// everything else zero (empty braces zero-initialize the remaining members).
CpuState base() {
    return CpuState{};
}

// Starting state with some registers set: base().with V[x] = value pairs.
CpuState with_regs(std::initializer_list<std::pair<int, std::uint8_t>> regs) {
    CpuState s = base();
    for (auto [index, value] : regs) {
        s.reg[index] = value;
    }
    return s;
}

class Opcode : public ::testing::TestWithParam<OpcodeCase> {};

TEST_P(Opcode, ChangesOnlyWhatItShould) {
    const OpcodeCase& c = GetParam();

    // Expected = start + this row's changes
    CpuState expected = c.start;
    c.change(expected);

    // Arrange, act
    chip8::Chip8 machine;
    machine.load_cpu_state(c.start);
    machine.execute(chip8::parse(c.opcode));
    const CpuState actual = machine.get_cpu_state();

    // Assert field by field, so a failure names the exact field that differs.
    // Unary + promotes uint8_t to int, so values print as numbers, not characters.
    EXPECT_EQ(actual.pc, expected.pc) << "PC";
    EXPECT_EQ(actual.I, expected.I) << "I";
    EXPECT_EQ(actual.opcode, expected.opcode) << "opcode field";
    for (std::size_t i = 0; i < expected.reg.size(); ++i) {
        EXPECT_EQ(+actual.reg[i], +expected.reg[i]) << "V" << std::hex << std::uppercase << i;
    }
    for (std::size_t i = 0; i < expected.stack.size(); ++i) {
        EXPECT_EQ(actual.stack[i], expected.stack[i]) << "stack[" << i << "]";
    }
}

INSTANTIATE_TEST_SUITE_P(
    Spec,
    Opcode,
    ::testing::Values(
        // ---- 1NNN: jump to NNN --------------------------------------------------
        OpcodeCase{"Jump1NNN", base(), 0x1ABC,
            [](CpuState& s) { s.pc = 0xABC; }},

        // ---- 5XY0: skip if VX == VY ---------------------------------------------
        OpcodeCase{"Skip5XY0WhenEqual", with_regs({{0x1, 7}, {0x2, 7}}), 0x5120,
            [](CpuState& s) { s.pc += 2; }},

        // ---- 6XNN: VX = NN ------------------------------------------------------
        OpcodeCase{"Set6XNN", base(), 0x6A2B,
            [](CpuState& s) { s.reg[0xA] = 0x2B; }}
    ),
    // Test name = the row's name, e.g. Spec/Opcode.ChangesOnlyWhatItShould/Add8XY4Carry
    [](const ::testing::TestParamInfo<OpcodeCase>& info) {
        return std::string(info.param.name);
    });

}  // namespace
