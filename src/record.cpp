#ifndef FILE_RECORD
#define FILE_RECORD

#include <string>
using namespace std;

#include <SDL3/SDL.h>
#include "wav.cpp"
#include "audio.cpp"
#include "imath.cpp"


void MicCallback(void *appdata, SDL_AudioStream* stream, int add_bytes, int total_bytes) {

    AppState *app = (AppState*)appdata;

    if( app->wav == nullptr ) {
        SDL_LogError(SDL_LOG_CATEGORY_AUDIO, "record: wav file handle is nullptr");
    }

    const int cLen = 1024;

    Sint16 buf[cLen];

    int bytes = -1;

    long long tot = 0;
    long totCount = 0;

    while( bytes != 0 ) {
        bytes = SDL_GetAudioStreamData(stream, buf, cLen);

        //TODO apply gain

        wavAppend(app->wav, buf, bytes);

        for( int i = 0; i < (bytes / 2); i++ ) {
            tot += buf[i] * buf[i];
            totCount++;
        }
    }

    int avgInt = (tot / totCount);
    float avg = avgInt / (65536.0f/2);

    float compressed = sqrt(avg);

    float level = lerpClamped(0, 1.0, lerp(-0.3, 1.3, compressed));

    float dt = (float)totCount / 44100;

    float levelSlow = lerp(app->level.load(), level, 1 * dt);
    float levelFast = lerp(app->level.load(), level, 3 * dt);

    level = max(levelSlow, levelFast);

    SDL_Log("%f", level);
    app->level.store(level);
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
    SDL_PauseAudioStreamDevice(app->recordingStream);
    SDL_FlushAudioStream(app->recordingStream);
    SDL_DestroyAudioStream(app->recordingStream);
    app->recordingStream = nullptr;

    // close the file
    wavFinish(app->wav);
    app->wav = nullptr;

    app->level.store(0.0f);
}

#endif
