#include "Source.h"
#include <sstream>
// include the header file for the Source class


// Implementation of the Source class methods
Source::Source(int id, const std::string& type, const Date& date)
    : id_(id), type_(type), acquisitionDate_(date)
{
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

// Utility method to convert the Source object to a string
std::string Source::toString() const {

    std::ostringstream oss;

    oss << "Source{id=" << id_
        << ", type=" << type_
        << ", acquired="
        << acquisitionDate_.year << "-"
        << acquisitionDate_.month << "-"
        << acquisitionDate_.day
        << "}";
        
    return oss.str();
}