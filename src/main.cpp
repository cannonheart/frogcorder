#include "SDL3/SDL_events.h"
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>

#include "common.cpp"
#include "helper.cpp"
#include "audio.cpp"
#include "visual.cpp"
#include "record.cpp"


SDL_AppResult SDL_AppInit(void **appPointer, int argc, char *argv[]) {
    SDL_Log("SDL_AppInit");

    AppState* app = new AppState();
    *appPointer = app;

    if( !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    SDL_AppResult visualRes = initVisual(app);
    if( visualRes != SDL_APP_CONTINUE ) {
         return visualRes;
    }

    initAudio(app);

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    AppState *app = (AppState*)appstate;

    if( event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;

    } else if( event->type == SDL_EVENT_MOUSE_BUTTON_DOWN ) {
        startRecording(app);
    } else if( event->type == SDL_EVENT_MOUSE_BUTTON_UP ) {
        finishRecording(app);
    }

    return SDL_APP_CONTINUE;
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
    SDL_Log("SDL_AppQuit");
}
