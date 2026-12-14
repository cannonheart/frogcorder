#include <SDL3/SDL.h>
#include "SDL3/SDL_init.h"
#include "helper.cpp"
#include "common.cpp"

#include <string>


SDL_Texture *load_image(AppState *app, const char* filename) {
    std::string path = std::string(SDL_GetBasePath()) + filename;
    return SDL_LoadTexture(app->render, path.c_str());
}


void spr(void* appstate, SDL_Texture* texture, float x, float y) {
    AppState* app = (AppState*)appstate;

    SDL_FRect frect { x, y, (float)texture->w, (float)texture->h};
    SDL_RenderTexture(app->render, texture, NULL, &frect);
}


SDL_AppResult initVisual(AppState *app) {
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

    return SDL_APP_CONTINUE;
}
