#ifndef FILE_BUTTONS
#define FILE_BUTTONS

#include "../record.cpp"
#include "ui_clickable.cpp"

class ButtonRec : public UIClickable {
    public:
        ButtonRec(AppState *app,
                const char *f, const char *fHover,
                const char *fRec, const char *fRecHover)
                : UIClickable(app, f, fHover, fHover) {
            addFrame(fRec);
            addFrame(fRecHover);
        }

        void updateVisual() override {
            if( app->recording.load() ) {
                currentFrame = 3;
            } else {
                currentFrame = 0;
            }
            if( hovered ) {
                currentFrame += 1;
            }
        }

        void press() override {
            if( !app->recording.load() ) {
                startRecording(app);
            } else {
                finishRecording(app);
            }
        }
};


#endif
