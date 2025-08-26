#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>

namespace sf {

template <typename T>
class ThreadSafeQueue {
public:
    explicit ThreadSafeQueue(std::size_t capacity = 0)
        : capacity_(capacity) {}

    void push(const T &value) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (capacity_ > 0) {
            not_full_cv_.wait(lock, [&] { return shutdown_ || queue_.size() < capacity_; });
            if (shutdown_) return;
        }
        queue_.push(value);
        lock.unlock();
        not_empty_cv_.notify_one();
    }

    void push(T &&value) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (capacity_ > 0) {
            not_full_cv_.wait(lock, [&] { return shutdown_ || queue_.size() < capacity_; });
            if (shutdown_) return;
        }
        queue_.push(std::move(value));
        lock.unlock();
        not_empty_cv_.notify_one();
    }

    std::optional<T> pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_cv_.wait(lock, [&] { return shutdown_ || !queue_.empty(); });
        if (queue_.empty()) return std::nullopt;
        T value = std::move(queue_.front());
        queue_.pop();
        if (capacity_ > 0) {
            lock.unlock();
            not_full_cv_.notify_one();
        }
        return value;
    }

    void shutdown() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            shutdown_ = true;
        }
        not_empty_cv_.notify_all();
        not_full_cv_.notify_all();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

private:
    std::queue<T> queue_;
    std::size_t capacity_{0};
    mutable std::mutex mutex_;
    std::condition_variable not_empty_cv_;
    std::condition_variable not_full_cv_;
    bool shutdown_{false};
};

} // namespace sf



