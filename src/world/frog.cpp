#ifndef FILE_FROG
#define FILE_FROG

#include "../imath.cpp"
#include "sprite.cpp"


class Frog : public Sprite {
    public:
        Frog(AppState *app, const char *f, const char *f2)
            : Sprite(app, f) {
            addFrame(f2);
        }

        void render() override {
            const float lowY = 70;
            const float highY = 0;

            const float crossover = 50/70.0f;

            // TODO put something into level.load?
            float level = app->level.load();
            pos.y = lerp(lowY, highY, level);

            if( level > crossover ) {
                currentFrame = 1;
            } else {
                currentFrame = 0;
            }

            Sprite::render();
        }
};

#endif
