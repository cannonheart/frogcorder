#ifndef PREFPATH
#define PREFPATH

#include <string>
using namespace std;

#include <SDL3/SDL.h>

string prefPath() {
    char* path = SDL_GetPrefPath("cannonheart", "frogcorder");
    string s = (string)path;
    SDL_free(path);

    return s;
}


#endif
