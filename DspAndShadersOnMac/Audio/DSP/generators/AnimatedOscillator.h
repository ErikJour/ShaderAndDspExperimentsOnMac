//
// Created by Erik Jourgensen on 10/27/26.
//

#pragma once
#include "AudioToolBox/AudioToolBox.h"
#include "../../AudioTypes.h"
#include <iostream>

//======================================================================================

struct Oscillator {

    double phase       = 0.0;
    double increment   = 0.0;
    double mFrequency  = 200.23;
    double mSampleRate = 44100.0;
    
    void setFrequency(const double frequency) {

        mFrequency = frequency;
        prepareOscillator();

    }
    
    void setSampleRate(double sampleRate) { mSampleRate = sampleRate; }

    void prepareOscillator() { increment  = mFrequency / mSampleRate; }

    float nextValue()
    {
        const auto sine = static_cast<float>(sin(2 * M_PI * phase));
        
        phase += increment;
        
        if  (phase >= 1.0)
            { phase -= 1.0; }
        
        return sine;
    }

};
