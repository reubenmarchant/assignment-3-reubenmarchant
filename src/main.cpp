#include <iostream>
#include "Source.h"

int main() {

    // Create a Source object and print its details 
    Date acquisition = {2026, 3, 5};
    Source s1(1, "Na-22", acquisition, 1200.5);
    std::cout << s1.toString() << std::endl;
    return 0;
}