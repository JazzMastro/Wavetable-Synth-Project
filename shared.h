#ifndef SHARED_H
#define SHARED_H

#include <SDL3/SDL_mutex.h>

extern int keysheld[13];
extern SDL_Mutex *keysheld_mutex;

extern int octave;
extern SDL_Mutex *octave_mutex;

extern int selWave;

void run();

#endif