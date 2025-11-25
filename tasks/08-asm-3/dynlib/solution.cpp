#include <dlfcn.h>
#include <functional>
#include <iomanip>
#include <iostream>

int main(int argc, const char* argv[]) {
    if (argc < 2) {
        return 1;
    }
    auto func_name = argv[1];
    const char* lib_name = "libm.so.6";
    auto lib = dlopen(lib_name, 0);
    auto func = reinterpret_cast<double (*)(double)>(dlsym(lib, func_name));
    double x;
    while (std::cin >> x) {
        std::cout << std::setprecision(10) << (*func)(x) << "\n";
    }
    return 0;
}
