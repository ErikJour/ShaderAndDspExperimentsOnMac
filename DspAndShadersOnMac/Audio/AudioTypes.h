//
// Created by Erik Jourgensen on 10/7/26.
//

#pragma once

#include <AudioToolbox/AudioToolbox.h>
#include <atomic>

#include "../DataStructures/SPSCQueue.h"
#include "DSP/generators/AnimatedOscillator.h"
#include "DSP/generators/AnimatedNoise.h"
#include "DSP/effects/AnimatedDelay.h"
#include "DSP/shapers/AnimatedEnvelope.h"
#include "DSP/data/AudioData.h"
#include "DSP/effects/AnimatedGain.h"


struct MyRenderer
{
    AudioUnit           outputUnit{nullptr};
    double              startingFrameCount{0.0};
    double              sampleRate {};
    UInt32              currentSample{};
    Oscillator          osc{};
    NoiseGenerator      noise{};
    AnimatedDelay       delay{};
    AnimatedEnvelope    env{};
    AudioData           data{};
    AnimatedGain        gain{};
    bool                onOff{false};
    SPSCQueue           mQueue{};

    void prepareToPlay(const double newSampleRate, UInt32 /*maxFrames*/)
    {
        sampleRate = newSampleRate;
        startingFrameCount = 0;
        onOff = false;
    }
};
