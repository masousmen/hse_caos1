#include "mul8.hpp"
#include <cstdint>

void SatMul8(float* f) {
    uint32_t tmp = *reinterpret_cast<uint32_t*>(f);
    uint32_t sign = tmp >> 31;
    uint32_t exp = (tmp >> 23) & ((1 << 8) - 1);
    uint32_t frac = tmp & ((1 << 23) - 1);
    if (exp == 255) {
        return;
    }
    if (exp == 0) {
        if (frac == 0) {
            return;
        }
        frac <<= 3;
        if (frac >= (1 << 23)) {
            uint32_t k = 31;
            while (((frac >> k) & 1) == 0) {
                --k;
            }
            exp = 1;
            if (k > 23) {
                exp += k - 23;
                frac = (frac >> (k - 23)) & ((1 << 23) - 1);
            } else {
                frac = frac & ((1 << 23) - 1);
            }
        }
        *reinterpret_cast<uint32_t*>(f) = (sign << 31) | (exp << 23) | frac;
        return;
    }
    if (exp + 3 >= 255) {
        exp = 254;
        frac = (1 << 23) - 1;
    } else {
        exp += 3;
    }
    *reinterpret_cast<uint32_t*>(f) = (sign << 31) | (exp << 23) | frac;
}
