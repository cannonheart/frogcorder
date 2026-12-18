#ifndef BUTTON_FOLDER
#define BUTTON_FOLDER

#include "ui_clickable.cpp"
#include "../lib/prefpath.cpp"

class ButtonFolder : public UIClickable {
    using UIClickable::UIClickable;

    public:
        void press() override {
            string url = "file://" + prefPath();
            SDL_Log("%s", url.c_str());

            SDL_OpenURL(url.c_str());
        }
};


#endif
