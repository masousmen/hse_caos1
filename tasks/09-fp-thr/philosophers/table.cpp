#include "table.hpp"

void Table::StartEating(size_t i) {
    if (LeftFork(i) > RightFork(i)) {
        forks_[RightFork(i)].lock();
        forks_[LeftFork(i)].lock();
        return;
    }
    forks_[LeftFork(i)].lock();
    forks_[RightFork(i)].lock();
}

void Table::StopEating(size_t i) {
    forks_[LeftFork(i)].unlock();
    forks_[RightFork(i)].unlock();
}

size_t Table::RightFork(size_t i) const {
    ++i;
    if (i == forks_.size()) {
        i = 0;
    }
    return i;
}

size_t Table::LeftFork(size_t i) const {
    return i;
}
