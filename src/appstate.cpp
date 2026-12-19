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
        atomic<int> recording;

        SDL_IOStream *wav = nullptr;

        World *world = nullptr;

        atomic<float> gainKnob;
        atomic<int> loopback;
        atomic<float> level;

        AppState() {
            gainKnob.store(0.5);
            loopback.store(0);
            level.store(0);
        }

        ~AppState() {
            SDL_DestroyWindow(window);
            //render should be destroyed with above

            //delete world;
            // deleting world isn't possible because it's a forward declare
            // if i'm to actually delete it i'd have to convert
            // everything to use header files so that i can import things
            // more freely, oh well. not this project.
            // But now i do see the use of splitting header and implementation files.
        }

};

#endif
