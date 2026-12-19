#ifndef FILE_WAV
#define FILE_WAV

#include "SDL3/SDL_iostream.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_stdinc.h"
#include <string>
using namespace std;

#include <SDL3/SDL.h>

// wav file format
// https://www.aspose.info/audio/wav/

const int cWavHeaderBytes = 44;
const int cWavFilesizeByte = 4;
const int cWavDataSizeByte = 40;

const bool verbose = false;

/**
 * size: the number of bytes. NOT ELEMENTS, BYTES.
 */
void wavAppend(SDL_IOStream *stream, Sint16 *data, Uint32 size) {
    if(verbose) SDL_Log("wav: start wavAppend");

    // write data
    Sint64 finalByte = SDL_SeekIO(stream, 0, SDL_IO_SEEK_END);

    SDL_WriteIO(stream, data, size);
    finalByte += size;

    // patch sizes
    if(verbose) SDL_Log("wav: new length %lli", finalByte);
    SDL_SeekIO(stream, cWavFilesizeByte, SDL_IO_SEEK_SET);

    Sint32 filesize = finalByte - 8;
    SDL_WriteIO(stream, &filesize, 4);

    SDL_SeekIO(stream, cWavDataSizeByte, SDL_IO_SEEK_SET);
    Sint64 datasize = finalByte - cWavHeaderBytes;
    SDL_WriteIO(stream, &datasize, 4);

    if(verbose) SDL_Log("wav: finished wavAppend");
}


SDL_IOStream *wavStart(string path) {
    SDL_Log("wav: start writing wav at %s", path.c_str());

    SDL_IOStream *stream = SDL_IOFromFile(path.c_str(), "w");
    if( stream == nullptr ) {
        SDL_LogError(SDL_LOG_CATEGORY_AUDIO, "couldn't open file: %s", SDL_GetError());
    }

    // write the damn header
    //TODO do some abstraction so that we error handle the writes

    //4 byte - this is a riff file
    SDL_WriteIO(stream, "RIFF", 4);

    //4 bytes - this is the fize of the file - 8 bytes
    Uint32 size = 0; // total filesize - 8 or "the size of everything after this"
    SDL_WriteIO(stream, &size, 4);

    //4 bytes - WAVE header
    SDL_WriteIO(stream, "WAVE", 4);

    //4b - we are entering the format chunk
    SDL_WriteIO(stream, "fmt ", 4); //this counts as size for the fmt chunk btw

    //4b - the size of the format chunk - 8
    Uint32 fmtChunkSize = 16;
    SDL_WriteIO(stream, &fmtChunkSize, 4); //or you can see size as "stuff below this"

    //2b - audio format (1 = PCM integer)
    Uint16 audioFormat = 1;
    SDL_WriteIO(stream, &audioFormat, 2);

    //2b - channel count
    Uint16 channelCount = 2;
    SDL_WriteIO(stream, &channelCount, 2);

    //4b - frequency
    Uint32 freq = 44100;
    SDL_WriteIO(stream, &freq, 4);

    //a bunch of byte info
    Uint16 bitsPerSample = 16;
    Uint16 bytePerBloc = channelCount * bitsPerSample / 8;
    Uint32 bytePerSec = freq * bytePerBloc;

    SDL_WriteIO(stream, &bytePerSec, 4);
    SDL_WriteIO(stream, &bytePerBloc, 2);
    SDL_WriteIO(stream, &bitsPerSample, 2);

    //4b - data chunk header
    SDL_WriteIO(stream, "data", 4);

    //4b - data section size
    Uint32 dataSize = 0;
    SDL_WriteIO(stream, &dataSize, 4);

    // let wav append set the right sizes
    Sint16 data = 0; // dummy data
    wavAppend(stream, &data, 0);

    // flush so that we don't do any funny threaded business
    SDL_FlushIO(stream);

    return stream;
}


void wavFinish(SDL_IOStream *stream) {
    SDL_Log("wav: finished stream");

    SDL_CloseIO(stream);
}


#endif
