#include "SDL3/SDL_audio.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_stdinc.h"
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>

#include <string>


#define log SDL_Log

const int cWidth = 300;
const int cHeight = 200;

struct AppState {
    SDL_Window *window = nullptr;
    SDL_Renderer *render = nullptr;

    SDL_Texture *tx = nullptr;

    SDL_AudioStream *playbackStream = nullptr;
    SDL_AudioStream *recordingStream = nullptr;
};

void log_error(void) {
    log("Got error: %s", SDL_GetError());
}

SDL_Texture *load_image(AppState *app, const char* filename) {
    std::string path = std::string(SDL_GetBasePath()) + filename;
    return SDL_LoadTexture(app->render, path.c_str());
}


void NoiseCallback(void *appdata, SDL_AudioStream *stream, int add_bytes, int total) {
    AppState* app = (AppState*)appdata;

    for( int i = 0; i < add_bytes; i += 4) {
        Sint16 r0 = std::sin(i / 200.0)*1000;
        Sint16 samples[2]{ r0, r0};
        SDL_PutAudioStreamData(stream, samples, 4);
    }
}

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


SDL_AppResult SDL_AppInit(void **appPointer, int argc, char *argv[]) {
    AppState* app = new AppState();
    *appPointer = app;

    if( !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    if ( !SDL_CreateWindowAndRenderer("frogcorder", cWidth, cHeight, 0,
            &(app->window), &(app->render) )) {

        log_error();
        return SDL_APP_FAILURE;
    }

    app->tx = load_image(app, "frog.png");
    if (app->tx == nullptr) {
        log_error();
        return SDL_APP_FAILURE;
    }

    // audio stuff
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


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if( event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}


void spr(void* appstate, SDL_Texture* texture, float x, float y) {
    AppState* app = (AppState*)appstate;

    SDL_FRect frect { x, y, (float)texture->w, (float)texture->h};
    SDL_RenderTexture(app->render, texture, NULL, &frect);
}


SDL_AppResult SDL_AppIterate(void *appstate) {
    AppState* app = (AppState*)appstate;

    SDL_SetRenderDrawColor(app->render, 255, 255, 255, 255);
    SDL_RenderClear(app->render);

    spr(app, app->tx, 0, 0);

    SDL_RenderPresent(app->render);

    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result) {

}
