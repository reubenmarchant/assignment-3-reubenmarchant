#include "Detector.h"

#include <sstream>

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

// Method to return a formatted string representation of the detector's state
std::string Detector::toString() const {

    std::ostringstream oss;

    oss << "Detector{type=" << type_
        << ", status=" << (isOn_ ? "on" : "off")
        << ", counts=" << counts_
        << "}";

    return oss.str();
}