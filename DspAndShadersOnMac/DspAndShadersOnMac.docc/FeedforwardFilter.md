
# Feedforward Filters

The fundamental mathematics behind Feedforward filters. 

## 1. Overview

## Part 1. Delaying a Phasor

    Filters combine delayed versions of signal. 

    e ^ (jw(T - t)) = e^(-jwt) * e^(jwt) //adds the two signals together.

    This rotates the original phasor by the angle -w * t, so **negative frequency** times **delay time**

    Magnitude is unchanged.

    Remember, w is the radians we move through per second. So -w * delayTime is radians we move through during the delay

        EXAMPLE: 440hz oscillator with 1ms delay = w = 440hz * 2 PI * 0.01 = 2.76 rad/s

##Part 2. A Simple Filter

    output = input + constant * delayedInput


    input------------------------summation--output-->
        |                              /\
        |       |------------|         | a1
        |       |   input    |         |
        |------>-----------------------|
        
    Phasor two (delayed phaser) is simply trailing behind the input by a fixed angle (-wt)

