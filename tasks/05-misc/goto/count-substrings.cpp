#include "count-substrings.h"

// image: tasks/05-misc/goto/picture.jpg

SubstringsCount CountSubstrings(const char* s) {
    SubstringsCount result{};
    if (s == nullptr) {
        return result;
    }
state_0:
    switch (*s++) {
    case 'o':
        goto state_o;
    case 'r':
        goto state_r;
    case '\0':
        goto state_f;
    default:
        goto state_0;
    }
state_o:
    switch (*s++) {
    case 'o':
        goto state_o;
    case 'r':
        goto state_r;
    case 's':
        ++result.os_num;
        goto state_0;
    case '\0':
        goto state_f;
    default:
        goto state_0;
    }
state_r:
    switch (*s++) {
    case 'o':
        goto state_ro;
    case 'r':
        goto state_r;
    case '\0':
        goto state_f;
    default:
        goto state_0;
    }
state_ro:
    switch (*s++) {
    case 'r':
        goto state_r;
    case 'o':
        goto state_o;
    case 'p':
        ++result.rop_num;
        goto state_0;
    case 's':
        ++result.os_num;
        goto state_0;
    case '\0':
        goto state_f;
    default:
        goto state_0;
    }
state_f:
    return result;
}
