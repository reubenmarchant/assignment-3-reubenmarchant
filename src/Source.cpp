#include "Source.h"
#include <sstream>
#include <stdexcept>
// include the header file for the Source class
    
// Definition of the static member variable usedIds
std::unordered_set<int> Source::usedIds;

// Implementation of the Source class methods
Source::Source(int id, const std::string& type, const Date& date, double activity)
    : id_(id), type_(type), acquisitionDate_(date), activity_(activity)
{
    // Validation for activity
    if (activity <= 0) {
    throw std::invalid_argument("Activity must be greater than zero.");
    }

    // Validate the acquisition date using the helper function
    if (!isValidDate(date)) {
        throw std::invalid_argument("Invalid acquisition date.");
    }

    // Check for unique ID
    if (usedIds.count(id) > 0) {
        throw std::invalid_argument("Source ID already exists.");
    }

    usedIds.insert(id);
}

// Helper function to validate the date
bool Source::isValidDate(const Date& date) {

    if (date.month < 1 || date.month > 12)
        return false;

    if (date.day < 1 || date.day > 31)
        return false;

    if (date.year < 1900)
        return false;

    return true;
}

// Getter returning the ID of the source
int Source::getId() const {
    return id_;
}

// Getter returning the type of the source
std::string Source::getType() const {
    return type_;
}

// Getter returning the acquisition date of the source
Date Source::getDate() const {
    return acquisitionDate_;
}

double Source::getActivity() const {
    return activity_;
}

// Utility method to convert the Source object to a string
std::string Source::toString() const {

    std::ostringstream oss;

    oss << "Source{id=" << id_
        << ", type=" << type_
        << ", acquired="
        << acquisitionDate_.year << "-"
        << acquisitionDate_.month << "-"
        << acquisitionDate_.day
        << ", activity=" << activity_ << " Bq/kg"
        << "}";

    return oss.str();
}