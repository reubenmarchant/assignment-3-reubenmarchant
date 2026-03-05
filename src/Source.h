#ifndef SOURCE_H
#define SOURCE_H
// Header guard to prevent multiple inclusions



#include <string>

// Class representing a radioactive source
// currently only has an ID and a type, but can be expanded in the future
class Source {
// private variables must be accessed through getters and setters to maintain encapsulation
private:
    int id_;
    std::string type_;

// public variables and methods can be accessed from outside the class
public:
    // Minimal constructor for now
    Source(int id, const std::string& type);

    // Getters
    int getId() const;
    std::string getType() const;

    // Utility
    std::string toString() const;
};

#endif