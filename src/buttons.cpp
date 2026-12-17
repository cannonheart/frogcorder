#ifndef FILE_BUTTONS
#define FILE_BUTTONS

#include "world.cpp"
#include "record.cpp"


class ButtonRec : public UIButton {
    public:
        ButtonRec(AppState *app,
                const char *f, const char *fHover,
                const char *fRec, const char *fRecHover)
                : UIButton(app, f, fHover) {
            addFrame(fRec);
            addFrame(fRecHover);
        }

        void onClick() override {
            if( !app->recording ) {
                startRecording(app);
                currentFrame = 2;

                if( hovered ) currentFrame += 1;

            } else {
                finishRecording(app);
                currentFrame = 0;

                if( hovered ) currentFrame += 1;
            }
        }
};


#endif
