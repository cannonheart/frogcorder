#ifndef FILE_AUDIO
#define FILE_AUDIO

#include "SDL3/SDL_error.h"
#include <stdexcept>
using namespace std;

#include <SDL3/SDL.h>

#include "appstate.cpp"
#include "helper.cpp"


SDL_AudioStream *OpenAudioStream(AppState *app, SDL_AudioDeviceID devid, SDL_AudioStreamCallback callback) {
    SDL_AudioSpec audioSpec{ SDL_AUDIO_S16LE, 2, 44100 };

    SDL_AudioStream* playbackStream = SDL_OpenAudioDeviceStream(devid, &audioSpec, callback, app);

    if( playbackStream == nullptr ) {
        return nullptr;
    }
    if( !SDL_ResumeAudioStreamDevice(playbackStream) ) {
        return nullptr;
    }

    return playbackStream;
}


void initAudio(AppState *app) {
    SDL_AudioStream *playbackStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

    if( playbackStream == nullptr ) {
        throw runtime_error(SDL_GetError());
    }

    app->playbackStream = playbackStream;
}

#endif
