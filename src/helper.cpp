#include <SDL3/SDL.h>

#ifndef FILE_HELPER
#define FILE_HELPER

void log_error(void) {
    SDL_Log("Got error: %s", SDL_GetError());
}

#endif
