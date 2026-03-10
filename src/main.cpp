#include <iostream>
#include "Source.h"
#include "Detector.h"

int main() {

    // Example usage of the Source class with error handling
    try {

        Date d1 = {2026, 3, 5};
        Date d2 = {2025, 11, 10};

        Source s1(1, "Na-22", d1, 1200.5);
        Source s2(2, "Cs-136", d2, 900.0);

        Detector detector("Geiger", true);

        std::cout << s1.toString() << std::endl;
        std::cout << s2.toString() << std::endl;
        std::cout << detector.toString() << std::endl;

        // Source s3(1, "Co-92", d1, 500); // This will throw an error due to duplicate ID
    }

    // Catch any exceptions thrown during Source creation or validation
    catch (const std::exception& e) {
        // Print the error message to the console
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}