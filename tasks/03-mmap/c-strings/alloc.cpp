#include "c-strings.hpp"
#include <cstdlib>

char* StrDup(const char* str) {
    size_t size = StrLen(str);
    char* copy = new char[size + 1];
    for (size_t i = 0; i <= size; ++i) {
        copy[i] = str[i];
    }
    return copy;
}

char* StrNDup(const char* str, size_t limit) {
    size_t size = StrNLen(str, limit);
    char* copy = new char[size + 1];
    for (size_t i = 0; i < size; ++i) {
        copy[i] = str[i];
    }
    copy[size] = '\0';
    return copy;
}

char* AStrCat(const char* s1, const char* s2) {
    size_t s1_size = StrLen(s1);
    size_t s2_size = StrLen(s2);
    char* copy = new char[s1_size + s2_size + 1];
    for (size_t i = 0; i < s1_size; ++i) {
        copy[i] = s1[i];
    }
    for (size_t i = 0; i <= s2_size; ++i) {
        copy[s1_size + i] = s2[i];
    }
    return copy;
}

void Deallocate(char* str) {
    delete[] str;
}
