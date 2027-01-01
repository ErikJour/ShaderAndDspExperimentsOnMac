//
// Created by Erik Jourgensen on 1/1/27.
//

#include "AnimatedMailbox.h"

void AnimatedMailbox::KillZombies()
{
    const auto tail = zombie_tail_node.load(std::memory_order_relaxed);

    while (zombie_head_node != tail) {

        const auto toKill = zombie_head_node;

        zombie_head_node = zombie_head_node->next;

        delete toKill;
    }
}

void AnimatedMailbox::SetData(const AnimatedData &newData)
{
    KillZombies();
    //Create a new node with newData
    const auto dataToUse = new AnimatedNode(newData, nullptr);
    //Store that new node in ui_thread_node
    const auto oldData = ui_thread_node.exchange(dataToUse);
    //Delete the old data
    delete oldData;
}

void AnimatedMailbox::GetData()
{
    //Get the ui_thread_node data
    const auto dataToUse = ui_thread_node.exchange(nullptr);

    //Set the old audio data as a zombie
    const auto zombie = audio_thread_node;

    audio_thread_node = dataToUse;

    //Use the audioThread_node->data

    const auto zombie_tail = zombie_tail_node.load(std::memory_order_relaxed);

    zombie_tail->next = zombie;

    zombie_tail_node.store(zombie, std::memory_order_relaxed);

}