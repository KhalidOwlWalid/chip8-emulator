#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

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

int main(int argc, char* argv[]) {

    if (!SDL_Init( SDL_INIT_VIDEO )) {
        SDL_Log("Failed to initialized SDL Video");
        return 1;
    } else {
        g_init = SDL_CreateWindowAndRenderer("Chip8 Emulator Example", 200, 200, 0, &g_window, &g_renderer);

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

        SDL_FRect rectangle {
            .x = 20,
            .y = 20,
            .w = 20,
            .h = 20
        };

        // Draw black screen background
        SDL_SetRenderDrawColor(g_renderer, g_window_color.r, g_window_color.g, g_window_color.b, g_window_color.a);
        SDL_RenderClear(g_renderer);
        SDL_SetRenderDrawColor(g_renderer, 0xFF, 0, 0, 0xFF);
        SDL_RenderRect(g_renderer, &rectangle);
        SDL_RenderPresent(g_renderer);
    }

    return 0;
};
