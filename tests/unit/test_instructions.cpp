#include <cstdint>

#include <gtest/gtest.h>

#include "chip8.hpp"
#include <filesystem>

using namespace chip8;

namespace {

class Instructions : public ::testing::Test {
protected:
    void SetUp() override {}

    void TearDown() override {

    }

    Chip8 chip8 = Chip8();
};

// TODO: Test fetching multiple addresses
TEST_F(Instructions, Fetching) {

}

TEST_F(Instructions, Decoding) {
    std::uint16_t instruction = 0x2123;
    chip8.decode(instruction);
}

TEST_F(Instructions, Execution) {

}

}  // namespace
