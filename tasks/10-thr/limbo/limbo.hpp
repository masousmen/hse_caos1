#pragma once

#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>

struct Limbo {
  public:
    void Wait(int h) {
        std::shared_ptr<Node> wait_node;
        {
            std::unique_lock wait_lock{mtx_};
            if (h <= current_h.load()) {
                return;
            }
            auto it = waiters_.find(h);
            if (it != waiters_.end()) {
                wait_node = waiters_[h];
            } else {
                wait_node = std::make_shared<Node>();
                waiters_[h] = wait_node;
            }
            wait_node->cv.wait(wait_lock, [&]() {
                return h <= current_h.load();
            });
        }
    }

    void Raise(int h) {
        std::lock_guard raise_lock{mtx_};
        if (h <= current_h.load()) {
            current_h.store(h);
            return;
        }
        current_h.store(h);
        auto it = waiters_.begin();
        while (it != waiters_.end()) {
            if (it->first > h) {
                return;
            }
            it->second->cv.notify_all();
            it = waiters_.erase(it);
        }
    }

  private:
    struct Node {
        std::condition_variable cv;
        std::mutex node_mtx;
    };

    std::atomic<int> current_h = 0;
    std::mutex mtx_;
    std::map<int, std::shared_ptr<Node>> waiters_;
};
