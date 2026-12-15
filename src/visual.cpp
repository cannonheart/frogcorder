#ifndef FILE_VISUAL
#define FILE_VISUAL

#include <SDL3/SDL.h>
#include "helper.cpp"
#include "appstate.cpp"

#include <stdexcept>
using namespace std;


void initVisual(AppState *app) {
    if ( !SDL_CreateWindowAndRenderer("frogcorder", cWidth, cHeight, 0,
            &(app->window), &(app->render) )) {

        throw runtime_error(SDL_GetError());
    }
}


#endif
