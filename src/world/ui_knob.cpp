#ifndef UI_KNOB
#define UI_KNOB


#include "ui_clickable.cpp"
#include "../lib/v2.cpp"
#include "../appstate.cpp"


class UIKnob : public UIClickable {
    protected:
        float value;
        v2 oldMouse = v2{0, 0};

    public:
        UIKnob(AppState *app,
            const char *spr, const char *sprHover, const char *sprClick,
            float defaultValue)
            : UIClickable(app, spr, sprHover, sprClick)
        {
            value = defaultValue;
            updateVisual();
        }


        void updateVisual() override {
            UIClickable::updateVisual();

            angle = (value - 0.5) * 300;
        }


        virtual void onValueChanged() {
            SDL_Log("a dials value changed!");
        }


        void onMouseDown(v2 position) override {
            UIClickable::onMouseDown(position);
            oldMouse = position;
        }


        void onMouseMove(v2 position) override {
            UIClickable::onMouseMove(position);

            v2 delta = position - oldMouse;
            oldMouse = position;

            if( clicked ) {
                float d = delta.x - delta.y;
                value += d / 200.0;
                value = min(1.0f, max(0.0f, value));

                onValueChanged();
                updateVisual();
            }
        }
};



#endif
