#include <iostream>
#include "Source.h"

int main() {
    // Create a Source object and print its details
    Source s1(1, "Na-22");
    std::cout << s1.toString() << std::endl;
    return 0;
}