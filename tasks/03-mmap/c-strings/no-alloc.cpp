#include "c-strings.hpp"

size_t StrLen(const char* str) {
    size_t idx = 0;
    while (str[idx] != '\0') {
        ++idx;
    }
    return idx;
}

size_t StrNLen(const char* str, size_t limit) {
    size_t idx = 0;
    while (str[idx] != '\0' && idx < limit) {
        ++idx;
    }
    return idx;
}

int StrCmp(const char* lhs, const char* rhs) {
    size_t idx = 0;
    while (lhs[idx] != '\0' && rhs[idx] != '0' && lhs[idx] == rhs[idx]) {
        ++idx;
    }
    if (lhs[idx] == rhs[idx]) {
        return 0;
    }
    if (lhs[idx] == '\0' || lhs[idx] < rhs[idx]) {
        return -1;
    }
    return 1;
}

int StrNCmp(const char* lhs, const char* rhs, size_t limit) {
    if (limit == 0) {
        return 0;
    }
    size_t idx = 0;
    while (lhs[idx] != '\0' && rhs[idx] != '\0' && lhs[idx] == rhs[idx] &&
           idx < limit - 1) {
        ++idx;
    }
    if (lhs[idx] == rhs[idx]) {
        return 0;
    }
    if (lhs[idx] == '\0' || lhs[idx] < rhs[idx]) {
        return -1;
    }
    return 1;
}

char* StrCat(char* s1, const char* s2) {
    char* s1_copy = s1;
    while (*s1_copy) {
        ++s1_copy;
    }
    const char* s2_copy = s2;
    while (*s2_copy) {
        *s1_copy++ = *s2_copy++;
    }
    *s1_copy = '\0';
    return s1;
}

const char* StrStr(const char* haystack, const char* needle) {
    if (*needle == '\0') {
        return haystack;
    }
    const char* current = haystack;
    while (*current) {
        const char* idx = current;
        const char* needle_idx = needle;
        while (*idx && *needle_idx && *idx == *needle_idx) {
            ++idx;
            ++needle_idx;
        }
        if (*needle_idx == '\0') {
            return current;
        }
        ++current;
    }
    return nullptr;
}
