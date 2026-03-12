#include <iostream>

#include "ConfigLoader.h"

int main()
{
    try
    {
        // Create a default Source and Detector object, modify their properties, and print their information
        Source default_source;
        default_source.setId(10);
        default_source.setType("Na-22");
        default_source.setDate({2024, 12, 1});
        default_source.setActivity(500.0);

        Detector default_detector;
        default_detector.setType("Geiger");
        default_detector.setIsOn(true);
        default_detector.setCounts(0);

        std::cout << "Default-constructed and modified objects:\n";
        std::cout << default_source.toString() << std::endl;
        std::cout << default_detector.toString() << std::endl;

        // Load the configuration from the file, print the loaded source information, perform measurements with the detector, and print the results
        SimulationConfig config = loadConfig("config/config.txt");

        std::cout << "\nSource information:\n";

        for (std::size_t i = 0; i < config.sources.size(); i++)
        {
            std::cout << config.sources[i]->toString() << std::endl;
        }

        std::cout << "\nDetector measurements:\n";

        for (std::size_t i = 0; i < config.sources.size(); i++)
        {
            int counts = config.detector.measure(*config.sources[i]);

            std::cout << "Counts from source ID "
                      << config.sources[i]->getId()
                      << ": "
                      << counts
                      << std::endl;
        }

        std::cout << "\n" << config.detector.toString() << std::endl;
    }
    // Catch and print any exceptions thrown during execution
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}