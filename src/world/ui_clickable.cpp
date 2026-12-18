#ifndef UI_CLICKABLE
#define UI_CLICKABLE


#include "sprite.cpp"


class UIClickable : public Sprite {
    protected:
        bool hovered = false;
        bool clicked = false;

    public:
        UIClickable(AppState *a, const char *spr, const char *sprHover, const char *sprClick)
                : Sprite(a, spr) {

            addFrame(sprHover);
            addFrame(sprClick);
        }

        virtual void press() {
            clicked = true;
        };

        virtual void release() {
            clicked = false;
        }

        virtual void updateVisual() {
            if( clicked ) {
                currentFrame = 2;
            } else if( hovered ) {
                currentFrame = 1;
            } else {
                currentFrame = 0;
            }
        };

        bool inside(v2 position) {
            auto p = position;

            bool inX = pos.x < p.x && p.x < pos.x + tx()->w;
            bool inY = pos.y < p.y && p.y < pos.y + tx()->h;
            return inX && inY;
        };

        virtual void onMouseMove(v2 position) {
            if( inside(position) ) {
                if( !hovered ) {
                    hovered = true;
                    updateVisual();
                }
            } else if( hovered ) {
                hovered = false;
                updateVisual();
            }
        }

        virtual void onMouseDown(v2 position) {
            onMouseMove(position);

            if( hovered && !clicked ) {
                clicked = true;
                updateVisual();
                press();
            }
        }

        void onMouseUp() {
            if( clicked ) {
                clicked = false;
                updateVisual();
                release();
            }
        }
};


#endif
