#include "implication.hpp"

#include <thread>

bool GetImpl(bool a, bool b) {
    return !a || b;
}

bool Implication(const std::vector<bool>& input) {
    size_t step = (input.size() + 3) / 4;
    std::vector<int> thread_results;
    {
        std::vector<std::jthread> threads;
        for (size_t idx = 0; idx < 4; ++idx) {
            size_t start = std::min(idx * step, input.size());
            size_t end = std::min((idx + 1) * step, input.size());
            if (start < end) {
                thread_results.emplace_back();
                threads.emplace_back(
                    std::jthread([&thread_results, &input, idx, start, end]() {
                        thread_results[idx] = input[start];
                        for (size_t i = start + 1; i < end; ++i) {
                            thread_results[idx] =
                                GetImpl(thread_results[idx], input[i]);
                        }
                    }));
            }
        }
    }
    size_t result = thread_results[0];
    for (size_t i = 1; i < 4; ++i) {
        result = GetImpl(result, thread_results[i]);
    }
    return result;
}
