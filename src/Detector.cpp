#include "Detector.h"

#include <random>
#include <sstream>
#include <stdexcept>

// checks whether the detector type is one of the allowed names
bool Detector::isValidType(const std::string& type)
{
    return type == "Scintillator" ||
           type == "Geiger" ||
           type == "Germanium detector";
}

// Default constructor. Creates a valid default Detector object so the class interface matches the brief.
Detector::Detector()
    : type_("Geiger"), is_on_(false), counts_(0)
{
}

// Parameterised constructor. Uses setters so validation logic is centralised in one place.
Detector::Detector(const std::string& type, bool is_on)
    : type_("Geiger"), is_on_(false), counts_(0)
{
    setType(type);
    setIsOn(is_on);
    setCounts(0);
}

// Destructor. No dynamic memory to clean up, so the default destructor is sufficient.
Detector::~Detector()
{
}

// Getters and setters for detector properties. Setters include validation for the type and counts.
std::string Detector::getType() const
{
    return type_;
}

bool Detector::getIsOn() const
{
    return is_on_;
}

int Detector::getCounts() const
{
    return counts_;
}

void Detector::setType(const std::string& type)
{
    if (!isValidType(type))
    {
        throw std::invalid_argument(
            "Invalid detector type. Allowed values are Scintillator, Geiger, Germanium detector.");
    }

    type_ = type;
}

void Detector::setIsOn(bool is_on)
{
    is_on_ = is_on;
}

void Detector::setCounts(int counts)
{
    if (counts < 0)
    {
        throw std::invalid_argument("Detector counts cannot be negative.");
    }

    counts_ = counts;
}

// Method to perform a measurement on a Source object and return the number of counts detected.
int Detector::measure(const Source& source)
{
    // If the detector is off, it should return 0 counts.
    if (!is_on_)
    {
        counts_ = 0;
        return counts_;
    }

    double activity = source.getActivity();

    // Simulate the measurement by generating a random number of counts based on the activity of the source.
    int minimum_counts = static_cast<int>(activity / 20.0);
    int maximum_counts = static_cast<int>(activity / 5.0);

    if (minimum_counts < 1)
    {
        minimum_counts = 1;
    }

    if (maximum_counts <= minimum_counts)
    {
        maximum_counts = minimum_counts + 10;
    }

    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<int> distribution(minimum_counts, maximum_counts);

    counts_ = distribution(generator);
    return counts_;
}

// Method to return a string representation of the Detector object for easy printing.
std::string Detector::toString() const
{
    std::ostringstream output;

    output << "Detector{type=" << type_
           << ", status=" << (is_on_ ? "on" : "off")
           << ", counts=" << counts_
           << "}";

    return output.str();
}