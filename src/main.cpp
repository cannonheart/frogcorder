#include "SDL3/SDL_events.h"
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>

#include "appstate.cpp"
#include "helper.cpp"
#include "audio.cpp"
#include "visual.cpp"
#include "world.cpp"


SDL_AppResult SDL_AppInit(void **appPointer, int argc, char *argv[]) {

    try {
        SDL_Log("SDL_AppInit");

        AppState* app = new AppState();
        *appPointer = app;

        app->world = new World();

        if( !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) ) {
            log_error();
            return SDL_APP_FAILURE;
        }

        initVisual(app);

        initAudio(app);

        unique_ptr<Sprite> frog = make_unique<Sprite>(app, "frog.png");
        app->world->sprites.push_back(std::move(frog));

    } catch (const exception &e) {
        SDL_Log("%s", e.what());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    try {
        AppState *app = (AppState*)appstate;

        if( event->type == SDL_EVENT_QUIT) {
            return SDL_APP_SUCCESS;
        }

    } catch (const exception &e) {
        SDL_Log("%s", e.what());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void *appstate) {
    try {
        AppState* app = (AppState*)appstate;

        SDL_SetRenderDrawColor(app->render, 255, 255, 255, 255);
        SDL_RenderClear(app->render);

        app->world->render();

        SDL_RenderPresent(app->render);

    } catch (const exception &e) {
        SDL_Log("%s", e.what());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    try {
        SDL_Log("SDL_AppQuit");

        AppState* app = (AppState*)appstate;
        delete app;

    } catch (const exception &e) {
        SDL_Log("%s", e.what());
    }
}
