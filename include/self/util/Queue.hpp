// =============================================================
// Copyright (c) 2026 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /include/self/util/Queue.hpp
// Header for queue.


#pragma once

#include <limits>
#include <mutex>
#include <queue>
#include <condition_variable>

template<typename T>
class BlockingQueue
{
public:
    BlockingQueue() = default;
    explicit BlockingQueue(size_t limit_capacity);

    bool Push(T element);
    bool Pop(T& element);

    void NotifyNoMorePushes();

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::condition_variable not_full_cv_;
    std::queue<T> queue_;
    bool no_more_pushes_ = false;

    size_t capacity_ = std::numeric_limits<size_t>::max();
};

template <typename T>
BlockingQueue<T>::BlockingQueue(const size_t limit_capacity)
    : capacity_(limit_capacity)
{}

template <typename T>
bool BlockingQueue<T>::Push(T element)
{
    std::unique_lock lock(mutex_);
    not_full_cv_.wait(lock, [this]
    {
        return no_more_pushes_ || queue_.size() < capacity_;
    });

    if (no_more_pushes_) return false;

    queue_.push(std::move(element));
    lock.unlock();
    cv_.notify_one();
    return true;
}

template <typename T>
bool BlockingQueue<T>::Pop(T& element)
{
    std::unique_lock lock(mutex_);
    cv_.wait(lock, [this]
    {
        return no_more_pushes_ || !queue_.empty();
    });

    if (queue_.empty() && no_more_pushes_) return false;

    element = std::move(queue_.front());
    queue_.pop();
    lock.unlock();
    not_full_cv_.notify_one();

    return true;
}

template <typename T>
void BlockingQueue<T>::NotifyNoMorePushes()
{
    {
        std::lock_guard lock(mutex_);
        no_more_pushes_ = true;
    }
    cv_.notify_all();
    not_full_cv_.notify_all();
}
