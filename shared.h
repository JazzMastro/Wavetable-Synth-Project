#ifndef SHARED_H
#define SHARED_H

#include <SDL3/SDL_mutex.h>

extern int keysheld[13];
extern SDL_Mutex *keysheld_mutex;

void run();

#endif