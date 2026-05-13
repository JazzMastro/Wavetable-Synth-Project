#include <stdio.h>
#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

//cd /c/Users/nanna/GitRepos/SoundTestProject/SoundTestProject
//gcc pianoUITestProject.c -o pianoUITestProject -lSDL3 -lm
//./pianoUITestProject

int main(int argc, char *argv[]) {

    int keyCheck = 0;
    int running = 1;
    SDL_Event event;
    SDL_FRect KeyC = {141, 100, 60, 200};
    SDL_FRect KeyCs = {182, 100, 30, 150};
    SDL_FRect KeyD = {203, 100, 60, 200};
    SDL_FRect KeyDs = {253, 100, 30, 150};
    SDL_FRect KeyE = {265, 100, 60, 200};
    SDL_FRect KeyF = {327, 100, 60, 200};
    SDL_FRect KeyFs = {375, 100, 30, 150};
    SDL_FRect KeyG = {389, 100, 60, 200};
    SDL_FRect KeyGs = {436, 100, 30, 150};
    SDL_FRect KeyA = {451, 100, 60, 200};
    SDL_FRect KeyAs = {500, 100, 30, 150};
    SDL_FRect KeyB = {513, 100, 60, 200};
    SDL_FRect KeyC2= {575, 100, 60, 200};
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
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            SDL_FPoint click = {event.button.x, event.button.y};
        
                //Minor keys
                if (SDL_PointInRectFloat(&click, &KeyCs)) {
                    printf("Cs pressed\n");
                    keyCheck++;
                }
                if (SDL_PointInRectFloat(&click, &KeyDs)) {
                    printf("Ds pressed\n");
                    keyCheck++;
                }
                if (SDL_PointInRectFloat(&click, &KeyFs)) {
                    printf("Fs pressed\n");
                    keyCheck++;
                }
                if (SDL_PointInRectFloat(&click, &KeyGs)) {
                    printf("Gs pressed\n");
                    keyCheck++;
                }
                if (SDL_PointInRectFloat(&click, &KeyAs)) {
                    printf("As pressed\n");
                    keyCheck++;
                }

                //Major keys
                if (keyCheck > 0) {
                    keyCheck = 0;
                    continue;
                } else {
                    if (SDL_PointInRectFloat(&click, &KeyC)) {
                        printf("C pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyD)) {
                        printf("D pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyE)) {
                        printf("E pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyF)) {
                        printf("F pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyG)) {
                        printf("G pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyA)) {
                        printf("A pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyB)) {
                        printf("B pressed\n");
                    }
                    if (SDL_PointInRectFloat(&click, &KeyC2)) {
                        printf("C pressed\n");
                    }
                }
            
            }
        }
        

        //Major keys:

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyC);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyD);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyE);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyF);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyG);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyA);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyB);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &KeyC2);

        //

        //Sharp keys:

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &KeyCs);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &KeyDs);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &KeyFs);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &KeyGs);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &KeyAs);
        //

        SDL_RenderPresent(renderer);
        
    }

    // 5. Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}