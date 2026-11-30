#include "logger.hpp"

#include <filesystem>
#include "chip8.hpp"
#include <SDL/SDL.h>

using namespace chip8;

int main(int argc, char* argv[]){
    logger::init(spdlog::level::debug);
    LOG_INFO("chip8 emulator starting");

    std::filesystem::path rom_path {argv[1]};

    Chip8 chip8 = Chip8();

    chip8.initialize(rom_path);

    if (chip8.has_rom_loaded()) {
        LOG_DEBUG("Chip8 ROM has been loaded");
    } else {
        LOG_ERROR("ROM failed to be loaded");
        return 0;
    }

    for (int i = 0; i < 50; i++) {
        chip8.fetch(chip8.get_pc());
        chip8.decode(chip8.get_current_opcode());
        chip8.execute(chip8.get_decoded_opcode());
    }

}
