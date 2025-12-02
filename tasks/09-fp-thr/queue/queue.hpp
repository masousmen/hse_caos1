#pragma once

#include <condition_variable>
#include <mutex>
#include <optional>

#include <queue>

template <class T>
struct Queue {
    void Push(T value) {
        mtx_.lock();
        data_.push(value);
        current_cond_.notify_all();
        mtx_.unlock();
    }

    std::optional<T> Pop() {
        std::unique_lock<std::mutex> pop_lock(mtx_);
        current_cond_.wait(pop_lock, [&]() -> bool {
            return is_closed_ || !data_.empty();
        });
        if (data_.empty()) {
            return std::nullopt;
        }
        T result = data_.front();
        data_.pop();
        return result;
    }

    void Close() {
        mtx_.lock();
        is_closed_ = true;
        current_cond_.notify_all();
        mtx_.unlock();
    }

  private:
    std::queue<T> data_;
    std::mutex mtx_;
    std::condition_variable current_cond_;
    bool is_closed_ = false;
};
