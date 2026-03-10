#include "Detector.h"

#include <sstream>
#include <random>

// Implementation of the Detector class methods
Detector::Detector(const std::string& type, bool isOn)
    : type_(type), isOn_(isOn), counts_(0)
{
}

// Getter for the detector type
std::string Detector::getType() const {
    return type_;
}

// Getter for the detector's on/off status
bool Detector::getIsOn() const {
    return isOn_;
}

// Getter for the most recent measured count value
int Detector::getCounts() const {
    return counts_;
}

// Setter for the detector's on/off status
void Detector::setIsOn(bool isOn) {
    isOn_ = isOn;
}

// Method to simulate measuring a source and updating the counts
int Detector::measure(const Source& source) {

    // If the detector is on, simulate measuring the source and update counts
    if (!isOn_) {
        counts_ = 0;
        return counts_;
    }

    // Random number generator setup
    std::random_device rd;
    std::mt19937 gen(rd());

    // Define a distribution for counts
    std::uniform_int_distribution<> dist(50, 500);
    counts_ = dist(gen);

    return counts_;
}


// Method to return a formatted string representation of the detector's state
std::string Detector::toString() const {

    std::ostringstream oss;

    oss << "Detector{type=" << type_
        << ", status=" << (isOn_ ? "on" : "off")
        << ", counts=" << counts_
        << "}";

    return oss.str();
}