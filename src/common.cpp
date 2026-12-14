#include <SDL3/SDL.h>

#ifndef FILE_COMMON
#define FILE_COMMON

const int cWidth = 300;
const int cHeight = 200;

struct AppState {
    SDL_Window *window = nullptr;
    SDL_Renderer *render = nullptr;

    SDL_Texture *tx = nullptr;

    SDL_AudioStream *playbackStream = nullptr;
    SDL_AudioStream *recordingStream = nullptr;

    SDL_IOStream *wav = nullptr;
};

#endif
