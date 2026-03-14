// PHYS30762 Assignment 3: Simulation configuration loading.
// Declares the configuration container and the function that loads detector and source data
// from a text configuration file.
// Student ID: 11019133
// Date: 14/03/26

#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <memory>
#include <string>
#include <vector>

#include "Detector.h"
#include "Source.h"

// Stores the detector and all sources read from the configuration file.
struct SimulationConfig
{
  Detector detector;
  std::vector<std::unique_ptr<Source>> sources;

  explicit SimulationConfig(const Detector& detector_value)
    : detector(detector_value)
  {
  }
};

// Loads the full simulation configuration from file.
SimulationConfig load_config(const std::string& filename);

#endif