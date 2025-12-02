#pragma once

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <memory>
#include <mutex>
#include <optional>
#include <utility>

template <typename T>
struct BaseContract {
    std::optional<T> value;
    std::atomic<size_t> counter = 2;
    std::mutex mtx;
    std::condition_variable condition_state_;
};

template <class T>
struct Future;

template <class T>
struct Promise {
    template <class U>
    friend std::pair<Future<U>, Promise<U>> CreateContract();

    Promise() = default;

    Promise(const Promise&) = delete;
    Promise& operator=(const Promise&) = delete;

    Promise(Promise&&) = default;
    Promise& operator=(Promise&&) = default;

    void Set(T value) && {
        std::lock_guard<std::mutex> lock_set(ptr_->mtx);
        ptr_->value = value;
        ptr_->condition_state_.notify_all();
    }

    ~Promise() {
        ptr_->counter.fetch_sub(1);
        if (ptr_->counter.load() == 0) {
            delete ptr_;
        }
    }

  private:
    BaseContract<T>* ptr_;
};

template <class T>
struct Future {
    template <class U>
    friend std::pair<Future<U>, Promise<U>> CreateContract();
    Future() = default;

    Future(const Future&) = delete;
    Future& operator=(const Future&) = delete;

    Future(Future&&) = default;
    Future& operator=(Future&&) = default;

    T Get() && {
        std::unique_lock<std::mutex> lock_get(ptr_->mtx);
        ptr_->condition_state_.wait(lock_get, [&]() -> bool {
            return ptr_->value.has_value();
        });
        return ptr_->value.value();
    }

    ~Future() {
        ptr_->counter.fetch_sub(1);
        if (ptr_->counter.load() == 0) {
            delete ptr_;
        }
    }

  private:
    BaseContract<T>* ptr_;
};

template <class T>
std::pair<Future<T>, Promise<T>> CreateContract() {
    std::pair<Future<T>, Promise<T>> result;
    result.first.ptr_ = new BaseContract<T>();
    result.second.ptr_ = result.first.ptr_;
    return result;
}
