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
    protected:
        vector<SDL_Texture*> frames;
        int currentFrame = 0;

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

            SDL_RenderTexture(app->render, tx(), NULL, &frect);
        };
};


class UIButton : public Sprite {
    protected:
        bool hovered = false;

    public:
        UIButton(AppState *a, const char *filename, const char *filenameHover)
                : Sprite(a,filename) {

            addFrame(filenameHover);
        }

        virtual void onClick() {
            SDL_Log("clicked button!");
        };

        virtual void enterHover() {
            currentFrame += 1;
        };

        virtual void exitHover() {
            currentFrame -= 1;
        };

        bool inside(v2 position) {
            auto p = position;

            bool inX = pos.x < p.x && p.x < pos.x + tx()->w;
            bool inY = pos.y < p.y && p.y < pos.y + tx()->h;
            return inX && inY;
        };

        void onMouseMove(v2 position) {
            if( inside(position) ) {
                if( !hovered ) {
                    hovered = true;
                    enterHover();
                }
            } else if( hovered ) {
                hovered = false;
                exitHover();
            }
        }
};


class World {
    private:
        AppState *app;

    public:
        World(AppState *app) {
            this->app = app;

        };

        vector<unique_ptr<Sprite>> sprites;

        void render() {
            for( unique_ptr<Sprite> &s : sprites ) {
                s->render();
            }
        };

        void click(v2 position) {
            for( auto &s : sprites ) {
                if( auto *btn = dynamic_cast<UIButton*>(s.get())) {
                    if( btn->inside(position) ) {
                        btn->onClick();
                    }
                }
            }
        };

        void mouseMove(v2 position) {
            for( auto &s : sprites ) {
                if( auto *btn = dynamic_cast<UIButton*>(s.get())) {
                    btn->onMouseMove(position);
                }
            }
        };
};


#endif
