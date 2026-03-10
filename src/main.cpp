#include <iostream>
#include <vector>
#include "Source.h"
#include "Detector.h"

int main() {

    // Example usage of the Source class with error handling
    try {

        Date d1 = {2026, 3, 5};
        Date d2 = {2025, 11, 10};
        Date d3 = {2024, 7, 22};

        // Create a vector of source objects
        std::vector<Source> sources;

        // Add some sources to the vector
        sources.push_back(Source(1, "Na-22", d1, 1200.5));
        sources.push_back(Source(2, "Cs-136", d2, 900.0));
        sources.push_back(Source(3, "Co-92", d3, 650.25));

        Detector detector("Geiger", true);

        std::cout << "Source information:\n";

        // Loop through all sources and print their information
        for (std::size_t i = 0; i < sources.size(); i++) {
            std::cout << sources[i].toString() << std::endl;
        }

        std::cout << "\nDetector measurements:\n";

        // Loop through all sources and simulate measuring them with the detector
        for (std::size_t i = 0; i < sources.size(); i++) {

            int counts = detector.measure(sources[i]);

            std::cout << "Counts from source ID "
                      << sources[i].getId()
                      << ": "
                      << counts
                      << std::endl;
        }

        std::cout << "\n" << detector.toString() << std::endl;

    }

    // Catch any exceptions thrown during Source creation or validation
    catch (const std::exception& e) {
        // Print the error message to the console
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}