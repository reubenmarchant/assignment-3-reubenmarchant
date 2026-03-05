#include "Source.h"
#include <sstream>
// include the header file for the Source class


// Implementation of the Source class methods
// member variables and initialised in the constructor initializer list for efficiency
Source::Source(int id, const std::string& type)
    : id_(id), type_(type) {}

// Getter returning the ID of the source
int Source::getId() const {
    return id_;
}

// Getter returning the type of the source
std::string Source::getType() const {
    return type_;
}

// Utility method to convert the Source object to a string
std::string Source::toString() const {
    std::ostringstream oss;
    oss << "Source{id=" << id_ << ", type=" << type_ << "}";
    return oss.str();
}