#ifndef DETECTOR_H
#define DETECTOR_H

#include <string>

#include "Source.h"

class Detector
{
private:
    // Detector properties
    std::string type_;
    bool is_on_;
    int counts_;

    // Validation function for detector type
    static bool isValidType(const std::string& type);

public:
    // Constructors and destructor
    Detector();
    Detector(const std::string& type, bool is_on);
    ~Detector();

    // Getters and setters for detector properties
    std::string getType() const;
    bool getIsOn() const;
    int getCounts() const;

    // Setters include validation for the type
    void setType(const std::string& type);
    void setIsOn(bool is_on);
    void setCounts(int counts);

    // Method to perform a measurement on a Source object and return the number of counts detected
    int measure(const Source& source);
    std::string toString() const;
};

#endif