#include <iostream>

int main() {
    int total_chars = 0;
    int cyrillic_chars = 0;

    int input;
    while ((input = std::cin.get()) != EOF) {
        if ((input & 0b11000000) != (1 << 7)) {
            ++total_chars;
            int size = 0;
            if ((input & 0b11100000) == 0b11000000) {
                input = input & 0b00011111;
                size = 1;
            } else if ((input & 0b11110000) == 0b11100000) {
                input = input & 0b00001111;
                size = 2;
            } else if ((input & 0b11111000) == 0b11110000) {
                input = input & 0b00000111;
                size = 3;
            }
            for (int i = 0; i < size; ++i) {
                input = (input << 6) | (std::cin.get() & 0b00111111);
            }
            if (input >= 0x0400 && input <= 0x04FF) {
                ++cyrillic_chars;
            }
        }
    }

    std::cout << total_chars << ' ' << cyrillic_chars << std::endl;
}
