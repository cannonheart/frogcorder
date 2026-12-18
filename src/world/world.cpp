#ifndef FILE_WORLD_H
#define FILE_WORLD_H

#include <vector>
using namespace std;

#include <SDL3/SDL.h>
#include "../lib/v2.cpp"
#include "../appstate.cpp"

#include "sprite.cpp"
#include "ui_clickable.cpp"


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

        void onMouseDown(v2 position) {
            for( auto &s : sprites ) {
                if( auto *btn = dynamic_cast<UIClickable*>(s.get())) {
                    btn->onMouseDown(position);
                }
            }
        };

        void onMouseUp() {
            for( auto &s : sprites ) {
                if( auto *btn = dynamic_cast<UIClickable*>(s.get())) {
                    btn->onMouseUp();
                }
            }
        }

        void mouseMove(v2 position) {
            for( auto &s : sprites ) {
                if( auto *btn = dynamic_cast<UIClickable*>(s.get())) {
                    btn->onMouseMove(position);
                }
            }
        };
};


#endif
