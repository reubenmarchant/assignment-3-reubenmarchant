#ifndef SOURCE_H
#define SOURCE_H
// Header guard to prevent multiple inclusions


#include <string>

// Simple struct to represent a date
struct Date {

    int year;   // four digit year
    int month;  // month number (1-12)
    int day;    // day of month (1-31)

};


// Class representing a radioactive source
class Source {
// private variables must be accessed through getters and setters to maintain encapsulation
private:
    int id_;
    std::string type_;
    Date acquisitionDate_;
    double activity_;      

// public variables and methods can be accessed from outside the class
public:
    // Minimal constructor for now
    Source(int id, const std::string& type, const Date& date, double activity);

    // Getters
    int getId() const;
    std::string getType() const;
    Date getDate() const;
    double getActivity() const;
    
    // Utility
    std::string toString() const;
};

#endif