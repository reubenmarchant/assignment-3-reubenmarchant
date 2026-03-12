#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <memory>
#include <string>
#include <vector>

#include "Source.h"
#include "Detector.h"

// Struct to hold the simulation configuration, including the detector and a vector of unique pointers to Source objects.
struct SimulationConfig
{
    Detector detector;
    std::vector<std::unique_ptr<Source>> sources;

    SimulationConfig(const Detector& detector_value)
        : detector(detector_value)
    {
    }
};

SimulationConfig loadConfig(const std::string& filename);

#endif