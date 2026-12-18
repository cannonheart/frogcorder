#include "SDL3/SDL_events.h"
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>

#include "appstate.cpp"
#include "helper.cpp"
#include "audio.cpp"
#include "visual.cpp"

#include "world/frog.cpp"
#include "world/world.cpp"
#include "world/sprite.cpp"
#include "world/button_rec.cpp"
#include "world/knob_gain.cpp"
#include "world/button_folder.cpp"


SDL_AppResult SDL_AppInit(void **appPointer, int argc, char *argv[]) {

    try {
        SDL_Log("SDL_AppInit");

        AppState* app = new AppState();
        *appPointer = app;

        app->world = new World(app);

        if( !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) ) {
            log_error();
            return SDL_APP_FAILURE;
        }

        initVisual(app);

        initAudio(app);

        // bg
        auto bg = make_unique<Sprite>(app, "bg.png");
        app->world->sprites.push_back(std::move(bg));

        // frog
        auto frog = make_unique<Frog>(app, "frog.png", "frog2.png");
        app->world->sprites.push_back(std::move(frog));

        // stand
        auto stand = make_unique<Sprite>(app, "stand.png");
        app->world->sprites.push_back(std::move(stand));

        // record button
        auto btnRec = make_unique<ButtonRec>(
            app, "button_rec.png", "button_rec_hover.png",
            "button_rec_recording.png", "button_rec_recording_hover.png");

        btnRec->pos.x = 120.0f;
        btnRec->pos.y = 120.0f;

        app->world->sprites.push_back(std::move(btnRec));

        // gain dial
        auto gain = make_unique<KnobGain>(
            app, "knob.png", "knob_hover.png", "knob_press.png", 0.5f);

        gain->pos.x = 14.0f;
        gain->pos.y = 137.0f;

        app->world->sprites.push_back(std::move(gain));

        // folder button
        auto folder = make_unique<ButtonFolder>(
            app, "button_folder.png", "button_folder_hover.png", "button_folder_hover.png"
        );

        folder->pos.x = 244.0f;
        folder->pos.y = 147.0f;

        app->world->sprites.push_back(std::move(folder));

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

        } else if( event->type == SDL_EVENT_MOUSE_BUTTON_UP ) {
            app->world->onMouseUp();

        } else if( event->type == SDL_EVENT_MOUSE_BUTTON_DOWN ) {
            v2 pos = { event->button.x, event->button.y };
            app->world->onMouseDown(pos);

        } else if( event->type == SDL_EVENT_MOUSE_MOTION ) {
            v2 pos = { event->button.x, event->button.y };
            app->world->mouseMove(pos);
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
        AppState* app = (AppState*)appstate;
        SDL_Log("SDL_AppQuit");

        if( app->recording.load() ) finishRecording(app);

        delete app;

    } catch (const exception &e) {
        SDL_Log("%s", e.what());
    }
}
