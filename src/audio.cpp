#include <SDL3/SDL.h>

#include "common.cpp"
#include "helper.cpp"


void MicCallback(void *appdata, SDL_AudioStream* stream, int add_bytes, int total_bytes) {
    AppState *app = (AppState*)appdata;

    const int cLen = 8192;

    Sint16 buf[cLen];

    int read = SDL_GetAudioStreamData(stream, buf, 8192);

    SDL_PutAudioStreamData(app->playbackStream, buf, read);
}


SDL_AudioStream *OpenAudioStream(AppState *app, SDL_AudioDeviceID devid, SDL_AudioStreamCallback callback) {
    SDL_AudioSpec audioSpec{ SDL_AUDIO_S16LE, 2, 48000 };

    SDL_AudioStream* playbackStream = SDL_OpenAudioDeviceStream(devid, &audioSpec, callback, app);

    if( playbackStream == nullptr ) {
        return nullptr;
    }
    if( !SDL_ResumeAudioStreamDevice(playbackStream) ) {
        return nullptr;
    }
    return playbackStream;
}


SDL_AppResult initAudio(AppState *app) {
    if( !SDL_Init(SDL_INIT_AUDIO) ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    SDL_AudioStream *playbackStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

    if( playbackStream == nullptr ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    app->playbackStream = playbackStream;

    SDL_AudioStream *recordingStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_RECORDING, MicCallback);

    if( recordingStream == nullptr ) {
           log_error();
           return SDL_APP_FAILURE;
    }

    app->recordingStream = recordingStream;

    return SDL_APP_CONTINUE;
}
