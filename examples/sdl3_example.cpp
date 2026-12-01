#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <tuple>

SDL_Window* g_window {nullptr};
SDL_Renderer* g_renderer {nullptr};

bool g_init {false};
bool g_app_running {true};

struct Color {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
    std::uint8_t a;
};

Color g_window_color {};

struct Size {
    size_t x;
    size_t y;
};

Size g_window_size = Size{
    .x = 1620,
    .y = 780
};

constexpr Size chip8_display = {
    .x = 64,
    .y = 32
};

Size pixel_size = {
    .x = 20,
    .y = 20,
};

int main(int argc, char* argv[]) {

    if (!SDL_Init( SDL_INIT_VIDEO )) {
        SDL_Log("Failed to initialized SDL Video");
        return 1;
    } else {
        g_init = SDL_CreateWindowAndRenderer("Chip8 Emulator Example", g_window_size.x, g_window_size.y, 0, &g_window, &g_renderer);

        if (!g_init) {
            SDL_Log("Failed to create window and renderer instance! SDL Error %s \n", SDL_GetError());
            return 1;
        }

        g_init = true;
    }

    SDL_Event e;
    SDL_zero(e);

    while (g_app_running) {

        while ( SDL_PollEvent(&e) == true ) {

            switch (e.type) {
                case SDL_EVENT_QUIT:
                    g_app_running = false;
                    SDL_Log("Application terminated");
                    break;

                case SDL_EVENT_WINDOW_MOUSE_ENTER:
                    {
                        Color new_color = Color {
                            .r = 0xFF,
                            .g = 0xFF,
                            .b = 0xFF,
                            .a = 0xFF
                        };
                        g_window_color = new_color;
                    }
                    break;

                case SDL_EVENT_WINDOW_MOUSE_LEAVE:
                    {
                        Color new_color = Color {
                            .r = 0,
                            .g = 0,
                            .b = 0,
                            .a = 0
                        };
                        g_window_color = new_color;
                    }
            }
            if ( e.type == SDL_EVENT_QUIT ) {
                g_app_running = false;
                SDL_Log("Application terminated");
            }
        }

        // Draw black screen background
        SDL_SetRenderDrawColor(g_renderer, g_window_color.r, g_window_color.g, g_window_color.b, g_window_color.a);
        SDL_RenderClear(g_renderer);

        // Draw chip8's pixel display
        SDL_SetRenderDrawColor(g_renderer, 0xFF, 0, 0, 0xFF);

        float x = 0;
        float y = 0;
        for (size_t i = 0; i < chip8_display.y; i++) {
            for (size_t j = 0; j < chip8_display.x; j++) {
                SDL_FRect rectangle {
                    .x = x + j * pixel_size.x,
                    .y = y + i * pixel_size.y,
                    .w = 20,
                    .h = 20
                };
                SDL_RenderRect(g_renderer, &rectangle);
            }
        }
        SDL_RenderPresent(g_renderer);
    }

    return 0;
};
