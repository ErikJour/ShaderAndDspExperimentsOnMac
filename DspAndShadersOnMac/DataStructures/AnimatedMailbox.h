//
// Created by Erik Jourgensen on 12/31/26.
//Adapted from the Jatin Chowdhury Wait-free blog post:
//https://jatinchowdhury18.medium.com/wait-free-programming-from-scratch-5ac6a65c23c4

#ifndef DSPANDSHADERS_ANIMATEDMAILBOX_H
#define DSPANDSHADERS_ANIMATEDMAILBOX_H
#include <array>
#include <atomic>
#include <cstdint>

//====================================
//Data structure for the array
//====================================
struct AnimatedData {
    static constexpr uint32_t size = 512;
    std::array<float, size> audioBuffer {};
};

//====================================
//Node struct for lifetime management
//====================================
struct AnimatedNode {
    AnimatedData data;
    AnimatedNode* next = nullptr;
};

//====================================
//Objects
//====================================
std::atomic<AnimatedNode*> ui_thread_node;
AnimatedNode*              audio_thread_node;
std::atomic<AnimatedNode*> zombie_tail_node;
AnimatedNode*              zombie_head_node;

//====================================
//Functions
//====================================
void SetOnUiThread(AnimatedData newData)
{
    //Create a new node with newData
    const auto dataToUse = new AnimatedNode(newData, nullptr);
    //Store that new node in ui_thread_node
    const auto oldData = ui_thread_node.exchange(dataToUse);
    //Delete the old data
    delete oldData;
}

void SetOnAudioThread()
{
    //Get the ui_thread_node data
    const auto dataToUse = ui_thread_node.exchange(nullptr);

    //Set the old audio data as a zombie
    auto zombie = audio_thread_node;

    audio_thread_node = dataToUse;

    //Use the audioThread_node->data

    const auto zombie_tail = zombie_tail_node.load(std::memory_order_relaxed);

    zombie_tail->next = zombie;

    zombie_tail_node.store(zombie, std::memory_order_relaxed);

}


#endif //DSPANDSHADERS_ANIMATEDMAILBOX_H