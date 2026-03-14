// PHYS30762 Assignment 3: Radioactive source and detector simulation.
// Loads the simulation configuration, prints source information, measures each source
// with the configured detector, and displays the final detector state.
// Student ID: 11019133
// Date: 14/03/26

#include <iostream>

#include "ConfigLoader.h"

int main()
{
  try
  {
    // Loads the simulation configuration from file, including validation and error handling
    SimulationConfig config = load_config("config/config.txt");

    // Prints the loaded source information and the results of measuring each source with the detector.
    std::cout << "Source information:\n";

    for(std::size_t i = 0; i < config.sources.size(); i++)
    {
      std::cout << config.sources[i]->to_string() << "\n";
    }

    std::cout << "\nDetector measurements:\n";

    for(std::size_t i = 0; i < config.sources.size(); i++)
    {
      int measured_counts = config.detector.measure(*config.sources[i]);

      std::cout << "Counts from source ID "
                << config.sources[i]->get_id()
                << ": "
                << measured_counts
                << "\n";
    }

    std::cout << "\n" << config.detector.to_string() << "\n";
  }
  catch(const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  return 0;
}