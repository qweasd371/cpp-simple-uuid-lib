#include "include/uuidlib.hpp"
#include <iostream>

int main() {
    uuid_lib::uuid_generator test;
    for (unsigned _ = 0; _ < 10000; _++) {
        std::cout << test.generate_v4() << std::endl;
    }
}