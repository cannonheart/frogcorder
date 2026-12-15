#ifndef FILE_WORLD_H
#define FILE_WORLD_H

#include <functional>
#include <vector>
using namespace std;

#include <SDL3/SDL.h>
#include "v2.cpp"
#include "appstate.cpp"


class AppState;


class Sprite {
    private:
        SDL_Texture *tx = nullptr;
        AppState *app = nullptr;

    public:
        v2 pos = { 0, 0 };

        Sprite(AppState *app, const char* filename)
        :   app(app)
        {

            string path = string(SDL_GetBasePath()) + filename;

            tx = SDL_LoadTexture(app->render, path.c_str());
            if( tx == nullptr ) {
                throw runtime_error(SDL_GetError());
            }
        };

        ~Sprite() {
            SDL_DestroyTexture(tx);
        }

        void render() {
            SDL_FRect frect { pos.x, pos.y, (float)tx->w, (float)tx->h};
            SDL_RenderTexture(app->render, tx, NULL, &frect);
        };
};


class UIButton : public Sprite {
    public:
        function<void(AppState*)> onClick;

        UIButton(AppState *a, const char *filename, function<void(AppState*)> onClickCB) : Sprite(a,filename) {

            onClick = onClickCB;
        }

        bool inside(v2 position);
};


class World {
    public:
        vector<unique_ptr<Sprite>> sprites;

        void render() {
            for( unique_ptr<Sprite> &s : sprites ) {
                s->render();
            }
        };
        void click(v2 position) {

        };
};


#endif
