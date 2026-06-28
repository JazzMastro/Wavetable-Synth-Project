#include <stdio.h>
#include <string.h>
#include "shared.h"
#include <SDL3/SDL_mutex.h>
#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
//#include <SDL3_image/SDL_image.h>


SDL_Mutex *keysheld_mutex = NULL;
SDL_Mutex *octave_mutex = NULL;

//this is the variable that is passed to the other file to know what notes to generate
//C = 0, cs = 1 etc
int keysheld[13] = {0};
int octave = 4;
int selWave = 1;

//variables for altering the key and button colors when pressed
//tracks tick when button is pressed
Uint64 dButtonPressTime = 0;
Uint64 uButtonPressTime = 0;
// For white keys
Uint64 wButtonPressTime = 0;
int wKeyColorChangeTrack = -1;
int bKeyColorChangeTrack = -1;

int black[] = {1, 3, 6, 8, 10}; //sharp keys
int white[] = {0, 2, 4, 5, 7, 9, 11, 12};

//cd /c/Users/nanna/GitRepos/SoundTestProject/SoundTestProject
//gcc pianoUITestProject.c testwave.c -o piano -lSDL3 -lportaudio -lm
//./piano

int audioThread(void *data) {
    run();
    return 0;
}

int main(int argc, char *argv[]) {

    SDL_Thread * thread = SDL_CreateThread(audioThread, "audio", NULL);

    keysheld_mutex = SDL_CreateMutex();
    octave_mutex = SDL_CreateMutex();

    int keyCheck = 0;
    int running = 1;
    SDL_Event event;

    //octave buttons
    SDL_FRect dOct = { 175, 40, 50, 50};
    SDL_FRect uOct = { 230, 40, 50, 50};

    //waveform buttons
    SDL_FRect sin = {175, 320, 50, 50};
    SDL_FRect saw = {230, 320, 50, 50};
    SDL_FRect sqr = {285, 320, 50, 50};
    SDL_FRect tri = {340, 320, 50, 50};

    //declaring keys and there size and pos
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

    /*
    SDL_Texture *testButton = IMG_LoadTexture(renderer, "testbutton.png");
    if (!testButton) {
        printf("Failed to load image: %s\n", SDL_GetError());
    } */

    //this is for the key structures themselves to make click event detection easier
    SDL_FRect keys[13] = {KeyC, KeyCs, KeyD, KeyDs, KeyE, KeyF, KeyFs, KeyG, KeyGs, KeyA, KeyAs, KeyB, KeyC2};

    
    //ticks for color change in buttons
    Uint64 start = SDL_GetTicks();
    // 4. Main input loop
    while (running) {
        while (SDL_PollEvent(&event)) {

            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            SDL_FPoint click = {event.button.x, event.button.y};
                
            int hit = -1;
            
            // octave button click event
            if (SDL_PointInRectFloat(&click, &dOct)) {
                octave--;
                dButtonPressTime = SDL_GetTicks();
            }
            if (SDL_PointInRectFloat(&click, &uOct)) {
                octave++;
                uButtonPressTime = SDL_GetTicks();
            }

            // waveform button click event
            if (SDL_PointInRectFloat(&click, &sin)) {
                selWave = 1;
            }
            if (SDL_PointInRectFloat(&click, &saw)) {
                selWave = 2;
            }
            if (SDL_PointInRectFloat(&click, &sqr)) {
                selWave = 3;
            }
            if (SDL_PointInRectFloat(&click, &tri)) {
                selWave = 4;
            }
            
            //black keys
            for (int i = 0; i < 5; i++) {
                if (SDL_PointInRectFloat(&click, &keys[black[i]])) {
                    hit = black[i];
                    bKeyColorChangeTrack = i;
                    break;
                }
            }

            //white keys
            if (hit == -1) {
                for (int i = 0; i < 8; i++) {
                    if (SDL_PointInRectFloat(&click, &keys[white[i]])) {
                        hit = white[i];
                        //wButtonPressTime = SDL_GetTicks();
                        wKeyColorChangeTrack = i;
                        break;
                    }
                }
            }

            //marks held keys
            SDL_LockMutex(keysheld_mutex);
            if (hit != -1) keysheld[hit] = 1;
            SDL_UnlockMutex(keysheld_mutex);
            }

            
            if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                SDL_LockMutex(keysheld_mutex);
                memset(keysheld, 0, sizeof(keysheld));
                SDL_UnlockMutex(keysheld_mutex);
            }
            
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // background color
        SDL_RenderClear(renderer);

        // Draw Octave buttons 
        // Controls color change when pressed
        if (SDL_GetTicks() - dButtonPressTime < 100) { //checks if button was pressed
            SDL_SetRenderDrawColor(renderer, 255, 25, 200, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 0, 25, 200, 255);
        }
        SDL_RenderFillRect(renderer, &dOct);


        if (SDL_GetTicks() - uButtonPressTime < 100) { //checks if button was pressed
            SDL_SetRenderDrawColor(renderer, 255, 25, 200, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 0, 25, 200, 255);
        }
        SDL_RenderFillRect(renderer, &uOct);
        // ^^^ ocatave buttons ^^^

        // Draw white keys
        for (int i = 0; i < 8; i++) {
            if (wKeyColorChangeTrack == i) {
                if (keysheld[white[i]] == 1) {
                    SDL_SetRenderDrawColor(renderer, 255, 51, 255, 255); // color when held
                } else {
                    SDL_SetRenderDrawColor(renderer, 201, 238, 255, 1); // passive color
                }
            } else {
                SDL_SetRenderDrawColor(renderer, 201, 238, 255, 1); // passive color
            }


            SDL_RenderFillRect(renderer, &keys[white[i]]);
        }

        // Draw white key outlines
        SDL_SetRenderDrawColor(renderer, 100, 0, 0, 255);
        for (int i = 0; i < 8; i++) {
            SDL_RenderRect(renderer, &keys[white[i]]);
        }

        // Draw black keys on top
        SDL_SetRenderDrawColor(renderer, 100, 0, 0, 255);
        for (int i = 0; i < 5; i++) {

            if (bKeyColorChangeTrack == i) {
                if (keysheld[black[i]] == 1) {
                    SDL_SetRenderDrawColor(renderer, 0, 10, 150, 1); // color when held
                } else {
                    SDL_SetRenderDrawColor(renderer, 0, 4, 53, 1); // passive color
                }
            } else {
                SDL_SetRenderDrawColor(renderer, 0, 4, 53, 1); // passive color
            }

            SDL_RenderFillRect(renderer, &keys[black[i]]);
        }

        // Render Button Image
        /*
        SDL_FRect testButtonDest = {300, 300, 100, 100};
        SDL_RenderTexture(renderer, testButton, NULL, &testButtonDest);
        */

        // Draws waveform buttons
        if (selWave == 1) {  //sin
            SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200);
        }
        SDL_RenderFillRect(renderer, &sin);


        if (selWave == 2) {  //saw
            SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200);
        }
        SDL_RenderFillRect(renderer, &saw);

        if (selWave == 3) {  //sqr
            SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200);
        }
        SDL_RenderFillRect(renderer, &sqr);

        if (selWave == 4) {  //tri
            SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200);
        }
        SDL_RenderFillRect(renderer, &tri);
        // ^^^ waveform buttons ^^^

        //sin text
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, 180, 325, "sin");
        //saw text
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, 235, 325, "saw");
        //sqr text
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, 290, 325, "sqr");
        //tri
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, 345, 325, "tri");

        SDL_RenderPresent(renderer);
    }    

    // 5. Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    //SDL_DestroyTexture(testButton);
    SDL_Quit();

    return 0;
}