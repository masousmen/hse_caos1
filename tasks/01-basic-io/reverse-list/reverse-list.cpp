#include "reverse-list.hpp"

ListNode* Reverse(ListNode* node) {
    ListNode* prev = nullptr;
    while (node != nullptr) {
        ListNode* next = node->next;
        node->next = prev;
        prev = node;
        node = next;
    }
    return prev;
}
