#ifndef SOURCE_H
#define SOURCE_H
// Header guard to prevent multiple inclusions

#include <string>
#include <unordered_set>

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

    // Static member to track used IDs for uniqueness
    // static means this variable is shared across all instances of the Source class
    static std::unordered_set<int> usedIds;
    static bool isValidDate(const Date& date);

// public variables and methods can be accessed from outside the class
public:
    // Minimal constructor for now
    Source(int id, const std::string& type, const Date& date, double activity);

    // Disable copying of source objects to maintain unique IDs
    Source(const Source&) = delete;
    Source& operator=(const Source&) = delete;

    // Getters
    int getId() const;
    std::string getType() const;
    Date getDate() const;
    double getActivity() const;
    
    // Utility
    std::string toString() const;
};

#endif