#include "ConfigLoader.h"

#include <iostream>


int main() {

    try {

        // Load the configuration from the file
        SimulationConfig config = loadConfig("config/config.txt");

        std::cout << "Source information:\n";

        // Loop through the sources and print their information
        for (std::size_t i = 0; i < config.sources.size(); i++) {
            std::cout << config.sources[i]->toString() << std::endl;
        }

        std::cout << "\nDetector measurements:\n";

        // Loop through the sources again and simulate measuring them with the detector
        for (std::size_t i = 0; i < config.sources.size(); i++) {

            int counts = config.detector.measure(*config.sources[i]);

            std::cout << "Counts from source ID "
                      << config.sources[i]->getId()
                      << ": "
                      << counts
                      << std::endl;
        }

        std::cout << "\n" << config.detector.toString() << std::endl;
    }
    // Catch any exceptions thrown during the simulation and print an error message
    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}