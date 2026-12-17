#ifndef FILE_COMMON
#define FILE_COMMON

#include <SDL3/SDL.h>
#include <atomic>
using namespace std;


const int cWidth = 300;
const int cHeight = 200;


class World;


class AppState {
    public:
        SDL_Window *window = nullptr;
        SDL_Renderer *render = nullptr;

        SDL_AudioStream *playbackStream = nullptr;

        SDL_AudioStream *recordingStream = nullptr;
        bool recording;

        SDL_IOStream *wav = nullptr;

        World *world = nullptr;

        atomic<float> gainKnob;
        atomic<float> level;
};

#endif
