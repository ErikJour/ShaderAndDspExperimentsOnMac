//
// Created by Erik Jourgensen on 1/1/27.
//

#ifndef DSPANDSHADERS_ANIMATEDSHARED_H
#define DSPANDSHADERS_ANIMATEDSHARED_H

//====================================
//Data structure for the array
//====================================
struct AnimatedData {
    static constexpr uint32_t capacity = 4096;   // compile-time maximum
    uint32_t size = 0;                           // valid samples right now
    std::array<float, capacity> audioBuffer {};
};

//====================================
//Node struct for lifetime management
//====================================
struct AnimatedNode {
    AnimatedData data;
    AnimatedNode* next = nullptr;
};

#endif //DSPANDSHADERS_ANIMATEDSHARED_H