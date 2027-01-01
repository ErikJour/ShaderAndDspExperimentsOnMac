//
// Created by Erik Jourgensen on 12/31/26.
//Adapted from the Jatin Chowdhury Wait-free blog post:
//https://jatinchowdhury18.medium.com/wait-free-programming-from-scratch-5ac6a65c23c4

#ifndef DSPANDSHADERS_ANIMATEDMAILBOX_H
#define DSPANDSHADERS_ANIMATEDMAILBOX_H
#include <array>
#include <atomic>
#include "AnimatedShared.h"



class AnimatedMailbox {
public:
    void KillZombies();
    void SetData(const AnimatedData &newData);
    void GetData();
private:
    std::atomic<AnimatedNode*> zombie_tail_node  {};
    AnimatedNode*              zombie_head_node  {};
    std::atomic<AnimatedNode*> ui_thread_node    {};
    AnimatedNode*              audio_thread_node {};

};



#endif //DSPANDSHADERS_ANIMATEDMAILBOX_H