#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>

#include <string>


#define log SDL_Log

const int cWidth = 300;
const int cHeight = 200;

SDL_Window *window = nullptr;
SDL_Renderer *render = nullptr;

SDL_Texture *tx = nullptr;


void log_error(void) {
    log("Got error: %s", SDL_GetError());
}

SDL_Texture *load_image(const char* filename) {
    std::string path = std::string(SDL_GetBasePath()) + filename;
    return SDL_LoadTexture(render, path.c_str());
}


SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    if( !SDL_Init(SDL_INIT_VIDEO) ) {
        log_error();
        return SDL_APP_FAILURE;
    }

    if ( !SDL_CreateWindowAndRenderer("frogcorder", cWidth, cHeight, 0, &window, &render)) {
        log_error();
        return SDL_APP_FAILURE;
    }

    tx = load_image("frog.png");
    if (tx == nullptr) {
        log_error();
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if( event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}


void spr(SDL_Texture* texture, float x, float y) {
    SDL_FRect frect { x, y, (float)texture->w, (float)texture->h};
    SDL_RenderTexture(render, tx, NULL, &frect);
}


SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderClear(render);

    spr(tx, 0, 0);

    SDL_RenderPresent(render);

    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result) {

}
