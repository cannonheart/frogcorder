#ifndef KNOB_GAIN
#define KNOB_GAIN

#include "ui_knob.cpp"
#include "../record.cpp"

class KnobGain : public UIKnob {
    using UIKnob::UIKnob;

    public:
        void press() override {
            UIKnob::press();

            openMic(app);

            app->loopback.store(1);
        }

        void release() override {
            UIKnob::release();

            if( !app->recording.load() ) closeMic(app);

            app->loopback.store(0);
        }

        void onValueChanged() override {
            app->gainKnob.store(value);
        }
};


#endif
