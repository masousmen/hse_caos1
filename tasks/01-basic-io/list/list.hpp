#pragma once

#include <utility>

class List {
  public:
    // Non-copyable
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List(List&& other) : List() {
        Swap(other);
    }

    List& operator=(List&& other) {
        List tmp{std::move(other)};
        Swap(tmp);
        return *this;
    }

    List() {
        front = nullptr;
        back = nullptr;
        size = 0;
    }

    ~List() {
        Clear();
    }

    void PushBack(int value) {
        Node* new_back = new Node(value);
        if (back == nullptr) {
            back = new_back;
            front = back;
        } else {
            back->next = new_back;
            new_back->prev = back;
            back = new_back;
        }
        ++size;
    }

    void PushFront(int value) {
        Node* new_front = new Node(value);
        if (front == nullptr) {
            front = new_front;
            back = front;
        } else {
            front->prev = new_front;
            new_front->next = front;
            front = new_front;
        }
        ++size;
    }

    void PopBack() {
        Node* tmp = back;
        if (size == 1) {
            back = nullptr;
            front = nullptr;
        } else {
            back = back->prev;
            back->next = nullptr;
        }
        delete tmp;
        --size;
    }

    void PopFront() {
        Node* tmp = front;
        if (size == 1) {
            front = nullptr;
            back = nullptr;
        } else {
            front = front->next;
            front->prev = nullptr;
        }
        delete tmp;
        --size;
    }

    int& Back() {
        return back->value;
    }

    int& Front() {
        return front->value;
    }

    bool IsEmpty() const {
        return size == 0;
    }

    void Swap(List& other) {
        std::swap(front, other.front);
        std::swap(back, other.back);
        std::swap(size, other.size);
    }

    void Clear() {
        while (back != nullptr) {
            Node* tmp = back;
            back = back->prev;
            delete tmp;
        }
        back = front = nullptr;
        size = 0;
    }

    // https://en.cppreference.com/w/cpp/container/list/splice
    // Expected behavior:
    // l1 = {1, 2, 3};
    // l1.Splice({4, 5, 6});
    // l1 == {1, 2, 3, 4, 5, 6};
    void Splice(List& other) {
        if (other.size == 0) {
            return;
        }
        if (size == 0) {
            front = other.front;
            back = other.back;
            size = other.size;
        } else {
            back->next = other.front;
            other.front->prev = back;
            back = other.back;
            size += other.size;
        }
        other.front = nullptr;
        other.back = nullptr;
        other.size = 0;
    }

    template <class F>
    void ForEachElement(F&& f) const {
        Node* cur = front;
        while (cur != nullptr) {
            f(cur->value);
            cur = cur->next;
        }
    }

  private:
    struct Node {
        Node* next;
        Node* prev;
        int value;

        Node(int value_) {
            value = value_;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* front;
    Node* back;
    int size;
};
