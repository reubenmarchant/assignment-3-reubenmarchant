#include <iostream>
#include "ConfigLoader.h"

int main()
{
    try
    {
        SimulationConfig config = loadConfig("config/config.txt");

        std::cout << "Source information:\n";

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
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}