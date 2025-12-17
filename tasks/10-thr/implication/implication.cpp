#include "implication.hpp"

#include <cstddef>
#include <thread>

bool GetImpl(bool a, bool b) {
    return !a || b;
}

bool Implication(const std::vector<bool>& input) {
    size_t step = (input.size() + 3) / 4;
    std::vector<std::pair<bool, bool>> thread_results;
    thread_results.reserve(4);
    {
        std::vector<std::jthread> threads;
        for (size_t idx = 0; idx < 4; ++idx) {
            size_t start = std::min(idx * step, input.size());
            size_t end = std::min((idx + 1) * step, input.size());
            if (start < end) {
                thread_results.emplace_back();
                threads.emplace_back(std::jthread(
                    [&thread_results, &input, start, end](size_t idx) {
                        thread_results[idx] = {GetImpl(true, input[start]),
                                               GetImpl(false, input[start])};
                        if (start == 0) {
                            thread_results[idx] = {input[start], input[start]};
                        }
                        for (size_t i = start + 1; i < end; ++i) {
                            thread_results[idx].first =
                                GetImpl(thread_results[idx].first, input[i]);
                            thread_results[idx].second =
                                GetImpl(thread_results[idx].second, input[i]);
                        }
                    },
                    thread_results.size() - 1));
            }
        }
    }
    bool result = thread_results[0].first;
    for (size_t i = 1; i < thread_results.size(); ++i) {
        if (result) {
            result = thread_results[i].first;
        } else {
            result = thread_results[i].second;
        }
    }
    return result;
}
