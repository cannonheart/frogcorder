#include <string>
using namespace std;

#include <SDL3/SDL.h>

#include "common.cpp"
#include "helper.cpp"
#include "wav.cpp"


void MicCallback(void *appdata, SDL_AudioStream* stream, int add_bytes, int total_bytes) {
    AppState *app = (AppState*)appdata;

    const int cLen = 1024;

    Sint16 buf[cLen];

    int bytes = -1;

    while( bytes != 0 ) {
        bytes = SDL_GetAudioStreamData(stream, buf, cLen);
        wavAppend(app->wav, buf, bytes);
    }

    //loopback to speaker
    //SDL_PutAudioStreamData(app->playbackStream, buf, read);
}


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


SDL_AppResult initAudio(AppState *app) {
    SDL_AudioStream *playbackStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

    if( playbackStream == nullptr ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    app->playbackStream = playbackStream;

    // init wav file
    char* prefPath = SDL_GetPrefPath("cannonheart", "frogcorder");
    string prefPathFile = (string)prefPath + "testfile.wav";
    SDL_free(prefPath);

    SDL_IOStream *wav = wavStart(prefPathFile);
    app->wav = wav;

    // set up recording stream
    SDL_AudioStream *recordingStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_RECORDING, MicCallback);

    if( recordingStream == nullptr ) {
           log_error();
           return SDL_APP_FAILURE;
    }

    app->recordingStream = recordingStream;

    return SDL_APP_CONTINUE;
}
