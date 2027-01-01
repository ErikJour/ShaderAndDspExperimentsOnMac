//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_ANIMATEDRCU_H
#define DSPANDSHADERS_ANIMATEDRCU_H
#include <atomic>
#include <memory>

struct AnimatedData {
    double x;
    double y;
    double z;
};

//To use on the audio thread, create a pointer to ui_thread_data.exchange(nullptr);
//use the pointer, then set ui_thread_pointer to toUse.

class AnimatedRcu {
public:
    void SetOnUiThread(AnimatedData &newData);
private:
    std::atomic<AnimatedData*> uiThreadData{nullptr};
    std::unique_ptr<AnimatedData> lifetime;
};


#endif //DSPANDSHADERS_ANIMATEDRCU_H