//
// Created by Erik Jourgensen on 12/22/26.
//
#include "SPSCQueue.h"
#include <unistd.h>


void SPSCQueue::init()
{
    writePosition.store(0);
    readPosition.store(0);
}

size_t SPSCQueue::push(const float* source, size_t sourceNum)
{
    //Load both atomic variables
    const size_t write = writePosition.load(std::memory_order::relaxed);
    const size_t read = readPosition.load(std::memory_order_acquire);

    //Set max number of elements to push to either source num, or the max that can be held
    sourceNum = std::min(sourceNum, kQueueSize - (write - read));

    //Write to the buffer, bitmask handles the wrapping.
    //This allows us to wrap without using modulo.
    for (size_t i = 0; i < sourceNum; i++) {
        buffer[write + i & bitMask] = source[i];
    }

    //Store the new write position (ever-increasing)
    writePosition.store(write + sourceNum);

    //Return our number of items pushed.
    //We can compare with how many we wanted to push wherever we use this.
    return sourceNum;
}

size_t SPSCQueue::pop(float* destination, size_t maxNum)
{
    const size_t r = readPosition.load(std::memory_order::relaxed);
    const size_t w = writePosition.load(std::memory_order_acquire);
    maxNum = std::min(maxNum, (w - r));

    for (size_t i = 0; i < maxNum; i++) {
        destination[i] = buffer[r + i & bitMask];
    }
    readPosition.store(r + maxNum, std::memory_order::release);
    return maxNum;
}