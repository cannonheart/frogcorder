#ifndef SPRITE
#define SPRITE

#include <SDL3/SDL.h>
#include <vector>
using namespace std;

#include "../appstate.cpp"
#include "../lib/v2.cpp"


class Sprite {
    protected:
        vector<SDL_Texture*> frames;
        int currentFrame = 0;
        float angle = 0;

        AppState *app = nullptr;

    public:
        v2 pos = { 0, 0 };

        SDL_Texture *tx() {
            return frames[currentFrame];
        }

        Sprite(AppState *app, const char* filename)
        : app(app) {
            addFrame(filename);
        };

        virtual ~Sprite() {
            for( auto tx : frames ) {
                SDL_DestroyTexture(tx);
            }
        }

        void addFrame(const char* filename) {
            string path = string(SDL_GetBasePath()) + filename;

            auto tx = SDL_LoadTexture(app->render, path.c_str());

            if( tx == nullptr ) {
                throw runtime_error(SDL_GetError());
            }

            frames.push_back(tx);
        }

        virtual void render() {
            SDL_FRect frect { pos.x, pos.y, (float)tx()->w, (float)tx()->h};

            SDL_RenderTextureRotated(app->render, tx(), NULL, &frect, angle, nullptr, SDL_FLIP_NONE);
        };
};


#endif
