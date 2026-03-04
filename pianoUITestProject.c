#include <stdio.h>
#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

//cd /c/Users/nanna/GitRepos/SoundTestProject/SoundTestProject
//gcc pianoUITestProject.c -o pianoUITestProject -lSDL3 -lm
//./pianoUITestProject

int main(int argc, char *argv[]) {

    int running = 1;
    SDL_Event event;
    SDL_FRect square = {270, 190, 100, 100};
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    
    // 1. Initialize SDL (video subsystem)
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL could not initialize! %s\n", SDL_GetError());
        return 1;
    }

    // 2. Create a window
    window = SDL_CreateWindow(
        "SDL3 Window",
        800, 600,
        SDL_WINDOW_RESIZABLE
    );

    if (!window) {
        printf("Window could not be created! %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // 3. Create a renderer
    renderer = SDL_CreateRenderer(window, NULL);

    if (!renderer) {
        printf("Renderer could not be created! %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }


    // 4. Main loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &square);

        SDL_RenderPresent(renderer);
    }

    // 5. Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}