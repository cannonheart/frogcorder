#ifndef FILE_RECORD
#define FILE_RECORD

#include "SDL3/SDL_audio.h"
#include <stdexcept>
#include <string>
using namespace std;

#include <SDL3/SDL.h>
#include "wav.cpp"
#include "audio.cpp"


void MicCallback(void *appdata, SDL_AudioStream* stream, int add_bytes, int total_bytes) {

    AppState *app = (AppState*)appdata;

    if( app->wav == nullptr ) {
        throw runtime_error("record: wav file handle is nullptr");
    }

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


void startRecording(AppState *app) {
    app->recording = true;

    // get the time to create filename
    SDL_Time nsTime;
    SDL_GetCurrentTime(&nsTime);
    SDL_DateTime d;
    SDL_TimeToDateTime(nsTime, &d, true);


    char filename[32];
    snprintf(filename, 32, "%04d-%02d-%02d %02d_%02d_%02d.wav", d.year, d.month, d.day, d.hour, d.minute, d.second);

    // open wav file
    char* prefPath = SDL_GetPrefPath("cannonheart", "frogcorder");
    string prefPathFile = (string)prefPath + filename;
    SDL_free(prefPath);

    SDL_IOStream *wav = wavStart(prefPathFile);
    app->wav = wav;

    // set up recording stream
    SDL_AudioStream *recordingStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_RECORDING, MicCallback);

    if( recordingStream == nullptr ) {
        throw runtime_error(SDL_GetError());
    }

    app->recordingStream = recordingStream;
}

void finishRecording(AppState *app) {
    SDL_Log("record: finish recording");

    app->recording = false;

    // close recording stream and device
    SDL_DestroyAudioStream(app->recordingStream);
    app->recordingStream = nullptr;

    // close the file
    wavFinish(app->wav);
    app->wav = nullptr;
}

#endif
