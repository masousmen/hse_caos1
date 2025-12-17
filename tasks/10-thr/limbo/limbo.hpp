#pragma once

#include <atomic>
#include <condition_variable>
#include <map>
#include <memory>
#include <mutex>

struct Limbo {
  public:
    void Wait(int h) {
        if (h >= current_h.load()) {
            return;
        }
        std::shared_ptr<Node> wait_node;
        {
            std::lock_guard wait_lock{mtx_};
            auto it = waiters_.find(h);
            if (it != waiters_.end()) {
                wait_node = waiters_[h];
            } else {
                wait_node = std::make_shared<Node>();
                waiters_[h] = wait_node;
            }
        }
        {
            std::unique_lock wait_lock{wait_node->node_mtx};
            wait_node->cv.wait(wait_lock);
        }
    }

    void Raise(int h) {
        if (h <= current_h.load()) {
            return;
        }
        std::lock_guard raise_lock{mtx_};
        current_h = h;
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

    std::atomic<size_t> current_h;
    std::mutex mtx_;
    std::map<size_t, std::shared_ptr<Node>> waiters_;
};
