#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "chip8.hpp"
#include <filesystem>

using namespace chip8;

namespace {

class Instructions : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize a chip8 class
        std::filesystem::path rom_path {"/home/khalidowlwalid/Documents/KhalidOWlWalid-Github-Projects/chip8-emulator/roms/BC_test.ch8"};
        // Chip8 chip8(rom_path);
    }

    void TearDown() override {

    }
};

TEST_F(Instructions, TestSomething) {
};

}  // namespace
