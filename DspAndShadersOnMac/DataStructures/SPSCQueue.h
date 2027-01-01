//
// Created by Erik Jourgensen on 12/22/26.
//

#ifndef APPLEAUDIO_SPSCQUEUE_H
#define APPLEAUDIO_SPSCQUEUE_H
#include <atomic>
#include <algorithm>


class SPSCQueue {
public:
    SPSCQueue() = default;
    ~SPSCQueue() = default;
    void init();
    size_t push(const float* source, size_t sourceNum);
    size_t pop(float* destination, size_t maxNum);

private:
    alignas(64) std::atomic<size_t> writePosition {0};

    alignas(64) std::atomic<size_t> readPosition {0};

    static_assert(std::atomic<size_t>::is_always_lock_free,
                    "This type is note lock-free");

    static constexpr size_t kQueueSize = 16384;

    static constexpr size_t bitMask = kQueueSize - 1;

    static_assert((kQueueSize & (bitMask)) == 0,
                    "kQueueSize must be a power of two");

    float buffer[kQueueSize] {0.0f};
};

#endif //APPLEAUDIO_SPSCQUEUE_H