#include <cstdint>
#include "chip8.hpp"

#include <gtest/gtest.h>

using namespace chip8;

class VariousCpuState: public ::testing::TestWithParam<chip8::CpuState> {};

TEST_P(VariousCpuState, TestCpuState) {
    Chip8 chip8 = Chip8();
    // All start from a known state
    const CpuState& cpu_state_test = GetParam();
    chip8.load_cpu_state(cpu_state_test);
    EXPECT_EQ(cpu_state_test, chip8.get_cpu_state());
}

INSTANTIATE_TEST_SUITE_P(
    CpuStateSnapshot,
    VariousCpuState,
    ::testing::Values(
        CpuState {
            .pc = 0x200,
            .opcode = 0x1234,
            .I = 0,
            .reg = {0},
            .stack = {0}
        }
    ),
);
