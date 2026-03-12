#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <memory>
#include <string>
#include <vector>

#include "Source.h"
#include "Detector.h"

// Struct to hold the simulation configuration data loaded from the file
struct SimulationConfig {

    // The detector configuration for the simulation
    Detector detector;
    std::vector<std::unique_ptr<Source>> sources;

    // Constructor to initialize the simulation configuration with a detector
    SimulationConfig(const Detector& detectorValue)
        : detector(detectorValue) {
    }
};

// Function to load the simulation configuration from a file
SimulationConfig loadConfig(const std::string& filename);

#endif