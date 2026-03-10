#ifndef DETECTOR_H
#define DETECTOR_H

#include <string>
#include "Source.h"

// Class representing a detector
class Detector {

private:

    std::string type_;   // detector type
    bool isOn_;          // true means detector is on, false means off
    int counts_;         // stores the most recent measured count value

public:

    // Constructor to initialize the detector with a type and initial state (on/off)
    Detector(const std::string& type, bool isOn);

    // Getters for the detector's properties
    std::string getType() const;
    bool getIsOn() const;
    int getCounts() const;

    //Setter function for the detector power state
    void setIsOn(bool isOn);

    // Method to simulate measuring a source and updating the counts
    int measure(const Source& source);

    // Returns a formatted string representation of the detector
    std::string toString() const;
};

#endif