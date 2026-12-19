#ifndef FILE_RECORD
#define FILE_RECORD

#include <string>
using namespace std;

#include <SDL3/SDL.h>
#include "wav.cpp"
#include "audio.cpp"
#include "imath.cpp"
#include "lib/prefpath.cpp"


void MicCallback(void *appdata, SDL_AudioStream* stream, int add_bytes, int total_bytes) {

    AppState *app = (AppState*)appdata;
    float gain = app->gainKnob;
    bool loopback = app->loopback.load();

    // convert gain to some exponential bullshit
    gain = gain * 2 ; // map to 0->2
    gain = gain * gain; //expo!

    // now we are doing audio!
    const int cLen = 1024;

    Sint16 buf[cLen];

    int bytes = 1;

    long long tot = 0;
    long totCount = 0;


    while( bytes > 0 ) {
        bytes = SDL_GetAudioStreamData(stream, buf, cLen);
        if( bytes == -1 ) {
            log_error();
            return;
        }

        // apply gain
        for( int i = 0; i < (bytes / 2); i++ ) {
            buf[i] = buf[i] * gain;
        }

        // only write to file if it's open
        if( app->wav != nullptr ) {
            wavAppend(app->wav, buf, bytes);
        }

        // do summary for level measurment
        for( int i = 0; i < (bytes / 2); i++ ) {
            tot += buf[i] * buf[i];
            totCount++;
        }

        //loopback to speaker
        if( loopback ) {
            SDL_PutAudioStreamData(app->playbackStream, buf, bytes);
        }
    }

    if( app->recording.load() && totCount > 0 ) {
        int avgInt = (tot / totCount);

        float avg = avgInt / (65536.0f/2);

        float compressed = sqrt(avg);

        float prevLevel = app->level.load();
        float level = lerpClamped(0, 1.0, lerp(-0.3, 1.3, compressed));

        float dt = (float)totCount / 44100;

        float speed = (level > prevLevel) ? 4.0 : 2.0;
        level = lerp(prevLevel, level, speed * dt);

        app->level.store(level);
    }
}


void openMic(AppState *app) {
    SDL_Log("record: open mic");

    if( app->recordingStream != nullptr ) return;

    // set up recording stream
    SDL_AudioStream *recordingStream = OpenAudioStream(app, SDL_AUDIO_DEVICE_DEFAULT_RECORDING, MicCallback);

    if( recordingStream == nullptr ) {
        log_error();
        return;
    }

    app->recordingStream = recordingStream;
}


void closeMic(AppState *app) {
    SDL_Log("record: close mic");

    if( app->recordingStream == nullptr ) return;

    // close recording stream and device
    SDL_PauseAudioStreamDevice(app->recordingStream);
    SDL_FlushAudioStream(app->recordingStream);
    SDL_DestroyAudioStream(app->recordingStream);
    app->recordingStream = nullptr;
}


void startRecording(AppState *app) {
    app->recording.store(true);

    // get the time to create filename
    SDL_Time nsTime;
    SDL_GetCurrentTime(&nsTime);
    SDL_DateTime d;
    SDL_TimeToDateTime(nsTime, &d, true);


    char filename[32];
    snprintf(filename, 32, "%04d-%02d-%02d %02d_%02d_%02d.wav", d.year, d.month, d.day, d.hour, d.minute, d.second);

    // open wav file
    string prefPathFile = (string)prefPath() + filename;

    SDL_IOStream *wav = wavStart(prefPathFile);
    app->wav = wav;

    openMic(app);
}

void finishRecording(AppState *app) {
    SDL_Log("record: finish recording");

    app->recording.store(false);

    closeMic(app);

    // close the file
    wavFinish(app->wav);
    app->wav = nullptr;

    app->level.store(0.0f);
}

#endif
