//
// Created by Erik Jourgensen on 10/7/26.
//

#pragma once
#include "AudioToolBox/AudioToolBox.h"
#include "../AudioUtilities.h"
#include "../AudioTypes.h"
#include <iostream>
#include <stdatomic.h>
#include <cmath>


inline void renderVoice(MyRenderer *renderer, const AudioBufferList *ioData, const UInt32 inNumberFrames) {

    auto *leftChannel  = static_cast<float*>(ioData->mBuffers[0].mData);
    auto *rightChannel = static_cast<float*>(ioData->mBuffers[1].mData);

    if (inNumberFrames == 0) return;
    
        for (UInt32 frame = 0; frame < inNumberFrames; ++frame) {
            constexpr float silence = 0.0f;

            const float oscSample       = renderer->osc.nextValue();
            const float noiseSample     = renderer->noise.nextValue() * silence;
            const float sample          = (oscSample + noiseSample) * renderer->gain.applyGain(0.5f);

            (leftChannel)[frame]  = (rightChannel)[frame] = (sample) /** release*/;

            renderer->currentSample++;
        }

        //Push data to spsc queue
        renderer->mQueue.push(  leftChannel,
                                inNumberFrames );
    }


