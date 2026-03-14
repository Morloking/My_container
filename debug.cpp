#include <iostream>

#include "my_vector.h"

int main() {
    my_containers::Vector<int> pepe;
    pepe.resize(3);
    pepe[0] = 1;
    pepe[1] = 3;
    pepe[2] = 44;
    for (size_t i = 0; i < pepe.size(); ++i) {
        std::cout << pepe[i] << "\n";
    }
}