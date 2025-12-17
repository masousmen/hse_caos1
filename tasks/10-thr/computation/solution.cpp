#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <ostream>
#include <queue>
#include <sys/types.h>
#include <thread>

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

struct Query {
    uint32_t a;
    uint32_t n;
    uint32_t m;
    uint32_t id;
};

uint32_t AnsQuery(uint32_t a, uint32_t n, uint32_t m) {
    uint64_t result = a % m;
    for (uint32_t i = 0; i < n; ++i) {
        result = (result * result) % m;
    }
    return result;
}

int main() {
    Queue<Query> queries;
    Queue<std::pair<size_t, uint32_t>> answers;
    Query input;
    size_t idx = 0;
    while (std::cin >> input.a) {
        std::cin >> input.n >> input.m;
        input.id = ++idx;
        queries.Push(input);
    }
    queries.Close();
    {
        std::vector<std::jthread> threads;
        for (size_t i = 0; i < 4; ++i) {
            threads.emplace_back([&queries, &answers]() {
                std::optional<Query> current = queries.Pop();
                while (current.has_value()) {
                    auto result = AnsQuery(current->a, current->n, current->m);
                    answers.Push({current->id, result});
                    current = queries.Pop();
                }
            });
        }
    }
    answers.Close();
    std::optional<std::pair<size_t, uint32_t>> current = answers.Pop();
    while (current.has_value()) {
        std::cout << "<" << current->first << "> " << current->second << "\n";
        current = answers.Pop();
    }
    return 0;
}
