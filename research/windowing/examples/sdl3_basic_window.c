#include <SDL3/SDL.h>

#include <stdlib.h>
#include <string.h>

static unsigned parse_seconds_arg(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (strcmp(argv[i], "--seconds") == 0) {
            int seconds = atoi(argv[i + 1]);
            return seconds > 0 ? (unsigned)seconds : 0;
        }
    }

    return 0;
}

int main(int argc, char** argv) {
    const unsigned seconds = parse_seconds_arg(argc, argv);

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "TAFW SDL3 research window",
        800,
        480,
        SDL_WINDOW_RESIZABLE
    );

    if (window == NULL) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Event event;
    int running = 1;
    Uint64 close_at = seconds > 0 ? SDL_GetTicks() + ((Uint64)seconds * 1000) : 0;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
        }

        if (close_at != 0 && SDL_GetTicks() >= close_at) {
            running = 0;
        }

        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
