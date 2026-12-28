//
// Created by Erik Jourgensen on 12/28/26.
//

#include "AnimatedRcu.h"

void AnimatedRcu::SetOnUiThread(AnimatedData &newData) {

    auto dataToUse = std::make_unique<AnimatedData>(newData);

    auto expected = lifetime.get();

    while (!uiThreadData.compare_exchange_weak(expected, dataToUse.get()))
        expected = lifetime.get();

    lifetime = std::move(dataToUse);
}


